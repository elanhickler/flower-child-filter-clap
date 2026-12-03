#include "catch2/catch2.hpp"
#include "filter-bank.h"
#include <cmath>
using FlowerChild = soundemote::flower_child::dsp::FilterBank;
TEST_CASE("Every revision stays finite across rates and parameter corners")
{
    for (double sr : {22050., 44100., 48000., 96000., 192000.})
        for (int mode = 0; mode < 27; ++mode)
            for (double freq : {0., .2, .6, 1.})
                for (double res : {0., .5, 1.})
                {
                    FlowerChild f;
                    f.reset(43, 0);
                    double energy = 0;
                    for (int i = 0; i < 4096; ++i)
                    {
                        double y =
                            f.sample(i == 0 ? 5. : .2 * std::sin(i * .13), freq, res, 1., mode, sr);
                        REQUIRE(std::isfinite(y));
                        REQUIRE(std::abs(y) < 100.);
                        energy += y * y;
                    }
                    REQUIRE(energy > 0.);
                }
}
TEST_CASE("Reset is deterministic and instances do not share state")
{
    for (int mode = 0; mode < 27; ++mode)
    {
        FlowerChild a, b, other;
        a.reset(7, 1);
        b.reset(7, 1);
        other.reset(13, 0);
        for (int i = 0; i < 1000; ++i)
        {
            auto y = a.sample(.2, .7, .8, .5, mode, 48000);
            other.sample(.9, .2, 1., 1., mode, 44100);
            REQUIRE(y == b.sample(.2, .7, .8, .5, mode, 48000));
        }
        a.reset(7, 1);
        b.reset(7, 1);
        for (int i = 0; i < 100; ++i)
            REQUIRE(a.sample(.2, .7, .8, .5, mode, 48000) == b.sample(.2, .7, .8, .5, mode, 48000));
    }
}

#include "soft-clipper.h"
TEST_CASE("ADAA soft clipper is finite, bounded and deterministic at repeated inputs")
{
    for (int aa = 0; aa < 3; ++aa)
        for (double threshold : {0., .5, 1.})
            for (double knee : {0., .0001, .5, 1.})
            {
                soundemote::flower_child::dsp::SoftClipper a, b;
                for (int i = 0; i < 4000; ++i)
                {
                    double x =
                        i < 1000 ? 0. : (i < 2000 ? .3 : (i < 3000 ? -.3 : 4. * std::sin(i * .4)));
                    double y = a.sample(x, 2., threshold, knee, aa);
                    REQUIRE(std::isfinite(y));
                    REQUIRE(std::abs(y) < 1.0001);
                    REQUIRE(y == b.sample(x, 2., threshold, knee, aa));
                }
            }
}

#include "envelope-follower.h"

TEST_CASE("Follower timing stays in seconds across sample rates")
{
    for (double rate : {22050., 44100., 48000., 96000., 192000.})
    {
        soundemote::flower_child::dsp::EnvelopeFollower env;
        double v = 0;
        for (int i = 0; i < (int)(rate * .02); ++i)
            v = env.sample(1, .02, .01, .04, rate);
        REQUIRE(v == Approx(1. - std::exp(-1.)).margin(1.1 / rate / .02));
        double peak = v;
        for (int i = 0; i < (int)(rate * .01); ++i)
            v = env.sample(0, .02, .01, .04, rate);
        REQUIRE(v == Approx(peak).margin(1.1 / rate / .04));
        for (int i = 0; i < (int)(rate * .04); ++i)
            v = env.sample(0, .02, .01, .04, rate);
        REQUIRE(v == Approx(peak * std::exp(-1.)).margin(2. / rate / .04));
    }
}
TEST_CASE("Follower rate changes during hold preserve remaining seconds")
{
    soundemote::flower_child::dsp::EnvelopeFollower env;
    double v = 0;
    v = env.sample(1, 0, .1, .1, 48000);
    for (int i = 0; i < 2400; ++i)
        v = env.sample(0, 0, .1, .1, 48000);
    for (int i = 0; i < 4800; ++i)
        v = env.sample(0, 0, .1, .1, 96000);
    REQUIRE(v == Approx(1.).margin(.001));
    for (int i = 0; i < 9600; ++i)
        v = env.sample(0, 0, .1, .1, 96000);
    REQUIRE(v == Approx(std::exp(-1.)).margin(.001));
    env.reset();
    REQUIRE(env.sample(0, .1, .1, .1, 44100) == 0.);
}

#include "../src/ui/waveform-beam.h"
TEST_CASE("Waveform beam uses time on X and finite amplitude on Y")
{
    std::vector<soundemote::flower_child::ui::BeamVertex> vertices;
    const float values[]{0, 1, -1, NAN, INFINITY};
    soundemote::flower_child::ui::buildWaveformBeam(values, 164, 122, vertices);
    REQUIRE(vertices.size() == 24);
    REQUIRE(vertices.front().x0 == 0);
    REQUIRE(vertices.back().x1 == 164);
    for (auto v : vertices)
    {
        REQUIRE(v.x1 >= v.x0);
        REQUIRE(std::isfinite(v.y0));
        REQUIRE(std::isfinite(v.y1));
        REQUIRE(v.y0 >= 0);
        REQUIRE(v.y0 <= 122);
    }
    soundemote::flower_child::ui::buildWaveformBeam({}, 164, 122, vertices);
    REQUIRE(vertices.empty());
}

#include "../src/engine/waveform-capture.h"
TEST_CASE("Legacy filtered zero crossings lock the waveform across host rates")
{
    for (double rate : {22050., 44100., 48000., 96000., 192000.})
    {
        soundemote::flower_child::WaveformCapture capture;
        capture.reset(rate);
        soundemote::flower_child::WaveformCapture::Frame frame{}, previous{};
        int frames = 0, compared = 0;
        double maximumDifference = 0;
        for (int i = 0; i < (int)(rate * .5); ++i)
        {
            float signal = .5f * (float)std::sin(i * 6.283185307179586 * 440. / rate + .37);
            if (capture.push(signal, frame))
            {
                ++frames;
                if (i > rate * .3)
                {
                    REQUIRE(capture.isLocked());
                    if (compared)
                        for (size_t p = 0; p < frame.size(); ++p)
                            maximumDifference = std::max(maximumDifference,
                                                         (double)std::abs(frame[p] - previous[p]));
                    previous = frame;
                    ++compared;
                }
            }
        }
        REQUIRE(frames >= 15);
        REQUIRE(frames <= 31);
        REQUIRE(compared >= 3);
        REQUIRE(maximumDifference < .09);
    }
}
TEST_CASE("Scope silence and rate changes cannot leave stale or non-finite frames")
{
    soundemote::flower_child::WaveformCapture capture;
    soundemote::flower_child::WaveformCapture::Frame frame{};
    for (int i = 0; i < 24000; ++i)
        capture.push((float)std::sin(i * .05), frame);
    int emitted = 0;
    for (int i = 0; i < 48000; ++i)
        if (capture.push(0, frame))
            ++emitted;
    REQUIRE(emitted > 0);
    for (auto value : frame)
        REQUIRE(value == 0);
    capture.reset(192000);
    emitted = 0;
    for (int i = 0; i < 19200; ++i)
        if (capture.push(i % 17 ? NAN : INFINITY, frame))
            ++emitted;
    REQUIRE(emitted > 0);
    for (auto value : frame)
        REQUIRE(std::isfinite(value));
}

#include "../src/engine/scope-frames.h"
TEST_CASE("Full scope display queue drops frames without overwriting unread data")
{
    soundemote::flower_child::ScopeFrames queue;
    soundemote::flower_child::ScopeFrames::Frame frame{}, read{};
    for (int round = 0; round < 100; ++round)
    {
        for (int i = 0; i < 7; ++i)
        {
            frame.fill((float)(round * 7 + i));
            REQUIRE(queue.push(frame));
        }
        frame.fill(-1);
        REQUIRE_FALSE(queue.push(frame));
        for (int i = 0; i < 7; ++i)
        {
            REQUIRE(queue.pop(read));
            for (auto x : read)
                REQUIRE(x == (float)(round * 7 + i));
        }
        REQUIRE_FALSE(queue.pop(read));
    }
}
