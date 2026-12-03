// soemdsp-native-module: ladder_filter
// soemdsp-native-label: Ladder Filter
// soemdsp-native-target: ladderFilter
// soemdsp-native-kind: filter
// soemdsp-native-lib:
// https://github.com/RobinSchmidt/RS-MET/blob/work/Libraries/RobsJuceModules/rapt/Filters/Musical/LadderFilter.h

#pragma once
#include <soemdsp/soemdsp.hpp>

namespace soundemote::flower_child::dsp
{
namespace ladder_detail
{

using namespace soemdsp_maths;

static const int kMaxInstances = 384;

static const char kMetadataJson[] =
    "{"
    "\"module\":\"ladder_filter\","
    "\"label\":\"Ladder Filter\","
    "\"targetType\":\"ladderFilter\","
    "\"kind\":\"filter\","
    "\"inputs\":[\"In\"],"
    "\"outputs\":[\"Out\"],"
    "\"parameters\":["
    "{"
    "\"key\":\"mode\","
    "\"label\":\"Mode\","
    "\"defaultValue\":1,"
    "\"min\":0,"
    "\"mid\":1,"
    "\"max\":3,"
    "\"step\":1,"
    "\"choices\":[\"Flat\",\"Lowpass\",\"Highpass\",\"Bandpass\"],"
    "\"tooltip\":\"Selects the ladder output tap and filter response.\""
    "},"
    "{"
    "\"key\":\"frequency\","
    "\"label\":\"Frequency\","
    "\"kind\":\"frequency\","
    "\"defaultValue\":1000,"
    "\"min\":0,"
    "\"mid\":1000,"
    "\"max\":20000,"
    "\"step\":\"any\","
    "\"unit\":\"Hz\","
    "\"tooltip\":\"Sets the ladder cutoff frequency.\""
    "},"
    "{"
    "\"key\":\"resonance\","
    "\"label\":\"Resonance\","
    "\"defaultValue\":0.2,"
    "\"min\":0,"
    "\"mid\":0.2,"
    "\"max\":1,"
    "\"step\":\"any\","
    "\"tooltip\":\"Sets the feedback amount near the cutoff frequency.\""
    "},"
    "{"
    "\"key\":\"stages\","
    "\"label\":\"Stages\","
    "\"defaultValue\":4,"
    "\"min\":1,"
    "\"mid\":4,"
    "\"max\":4,"
    "\"step\":1,"
    "\"tooltip\":\"Chooses how many ladder stages are used.\""
    "}"
    "]"
    "}";

static const int kMaxBlockFrames = 128;

struct LadderState
{
    double y[5];
    bool active;
    double lastOut;
    // CONTROL cache: frequency/resonance/mode/stages/sampleRate
    bool coeffsValid;
    double lastFrequency;
    double lastResonance;
    int lastMode;
    int lastStages;
    double lastSampleRate;
    double a;
    double c[5];
    double mixS;
    double k;
    double g;
    // Latched for process_block
    double liveFrequency;
    double liveResonance;
    int liveMode;
    int liveStages;
    double liveSampleRate;
    double blockIn[kMaxBlockFrames];
    double blockOut[kMaxBlockFrames];
};

static void compute_mix(int mode, int stages, double c[5], double *s_out);

static void sync_ladder_coeffs(LadderState &s, double frequency, double resonance, int mode,
                               int stages, double sampleRate)
{
    const double safeRate = sampleRate < 1.0 ? 44100.0 : sampleRate;
    // Floor 0 / cap ~Nyquist only â€” no product 20 kHz clamp (APP_POLICY).
    const double maxFreq = safeRate * 0.49;
    const double safeFreq =
        frequency < 0.0
            ? 0.0
            : (frequency > maxFreq ? maxFreq
                                   : frequency); // SAFETY: Nyquist cap (0.49 x the sample rate);
                                                 // the floor 0 equals the Frequency min
    const double coeffFreq =
        safeFreq < 1e-9 ? 1e-9 : safeFreq; // SAFETY: div-by-zero (tan of zero cutoff)
    const double feedback = resonance;
    const int safeMode =
        mode < 0 ? 0
                 : (mode > 3 ? 3 : mode); // SAFETY: Mode is a choice index (equals the Mode range)
    const int safeStages =
        stages < 1 ? 1 : (stages > 4 ? 4 : stages); // SAFETY: the stage count indexes the stages
                                                    // (equals the Stages range)

    if (s.coeffsValid && safeFreq == s.lastFrequency && feedback == s.lastResonance &&
        safeMode == s.lastMode && safeStages == s.lastStages && safeRate == s.lastSampleRate)
    {
        return;
    }

    const double rawWc = 2.0 * kPi * coeffFreq / safeRate;
    const double wc =
        rawWc < 1e-9
            ? 1e-9
            : (rawWc > kPi * 0.98
                   ? kPi * 0.98
                   : rawWc); // SAFETY: the coefficient angle stays inside 0..pi (stability)
    const double sine = dsp_sin_0_pi(wc);
    const double cosine = dsp_cos_0_pi(wc);
    const double tangent = dsp_tan_neg_halfquarter(0.25 * (wc - kPi));

    double a = (sine - cosine * tangent);
    a = (a < 1e-12 && a > -1e-12) ? (a >= 0 ? 1e-12 : -1e-12) : a; // SAFETY: div-by-zero
    a = tangent / a;
    if (a * 0.0 != 0.0)
        a = -1.0;

    double c[5];
    double mixS;
    compute_mix(safeMode, safeStages, c, &mixS);

    const double b = 1.0 + a;
    const double denom = 1.0 + a * a + 2.0 * a * cosine;
    const double safeDenom = denom < 1e-12 ? 1e-12 : denom; // SAFETY: div-by-zero
    const double g2 = (b * b) / safeDenom;
    const double g2sq = g2 * g2 < 1e-12 ? 1e-12 : g2 * g2; // SAFETY: div-by-zero
    const double k = feedback / g2sq;
    const double g = 1.0 + mixS * k;

    s.a = a;
    for (int i = 0; i < 5; i++)
        s.c[i] = c[i];
    s.mixS = mixS;
    s.k = k;
    s.g = g;
    s.lastFrequency = safeFreq;
    s.lastResonance = feedback;
    s.lastMode = safeMode;
    s.lastStages = safeStages;
    s.lastSampleRate = safeRate;
    s.coeffsValid = true;
}

static void compute_mix(int mode, int stages, double c[5], double *s_out)
{
    for (int i = 0; i < 5; i++)
        c[i] = 0.0;
    if (mode == 0)
    {
        c[0] = 1.0;
        *s_out = 0.125;
    }
    else if (mode == 1)
    {
        c[stages] = 1.0;
        *s_out = stages * 0.25;
    }
    else if (mode == 2)
    {
        static const double bp[4][5] = {
            {1.0, -1.0, 0.0, 0.0, 0.0},
            {1.0, -2.0, 1.0, 0.0, 0.0},
            {1.0, -3.0, 3.0, -1.0, 0.0},
            {1.0, -4.0, 6.0, -4.0, 1.0},
        };
        for (int i = 0; i <= stages; i++)
            c[i] = bp[stages - 1][i];
        *s_out = stages * 0.25;
    }
    else
    {
        static const double m3[4][5] = {
            {0.0, 2.0, -2.0, 0.0, 0.0},
            {0.0, 2.0, -2.0, 0.0, 0.0},
            {0.0, 0.0, 3.0, -3.0, 0.0},
            {0.0, 0.0, 4.0, -8.0, 4.0},
        };
        for (int i = 0; i < 5; i++)
            c[i] = m3[stages - 1][i];
        *s_out = 0.125;
    }
}

static void process_one(LadderState &s, double input)
{
    const double a = s.a;
    const double k = s.k;
    const double g = s.g;
    const double *c = s.c;

    const double safeIn = safe(input);
    double y0 = g * safeIn - k * s.y[4];
    y0 = soft_clip_rational(y0);
    const double ny1 = safe(y0 + a * (y0 - s.y[1]));
    const double ny2 = safe(ny1 + a * (ny1 - s.y[2]));
    const double ny3 = safe(ny2 + a * (ny2 - s.y[3]));
    const double ny4 = safe(ny3 + a * (ny3 - s.y[4]));
    s.y[0] = y0;
    s.y[1] = ny1;
    s.y[2] = ny2;
    s.y[3] = ny3;
    s.y[4] = ny4;

    const double out =
        c[0] * s.y[0] + c[1] * s.y[1] + c[2] * s.y[2] + c[3] * s.y[3] + c[4] * s.y[4];
    s.lastOut = safe(out);
}

} // namespace ladder_detail
class Ladder
{
    ladder_detail::LadderState state{};
    unsigned rng = 1;

  public:
    void reset(unsigned seed = 0, unsigned lane = 0)
    {
        state = {};
        setSeed(seed, lane);
    }
    void setSeed(unsigned seed, unsigned lane)
    {
        rng = soemdsp::math::seed_to_rng_state(soemdsp::math::seed_mix(seed, 1u, lane));
    }
    double sample(double in, double freq, double res, double chaos, int mode, double sr)
    {
        using namespace soemdsp_maths;
        // Legacy general-purpose bank: LP6..24, HP6..24, BP6/BP12.
        int response = mode < 4 ? 1 : (mode < 8 ? 2 : 3);
        int stages = mode < 8 ? mode % 4 + 1 : (mode == 8 ? 2 : 4);
        Graph f;
        f.addNode(0, 3);
        f.addNode(1, 20000, -.95, Graph::Shape::EXPONENTIAL);
        Graph q;
        q.addNode(0, 0);
        q.addNode(1, 1, .5, Graph::Shape::EXPONENTIAL);
        rng ^= rng << 13;
        rng ^= rng >> 17;
        rng ^= rng << 5;
        double noise = (double)rng / 4294967295. * 2. - 1.;
        ladder_detail::sync_ladder_coeffs(state, f.getValue(freq), q.getValue(res), response,
                                          stages, sr);
        ladder_detail::process_one(state, soft_clip_rational(in * 2.) + noise * chaos);
        return state.lastOut * .41;
    }
};
} // namespace soundemote::flower_child::dsp
