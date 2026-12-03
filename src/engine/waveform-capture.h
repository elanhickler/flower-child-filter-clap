#pragma once
#include "ladder.h"
#include <array>
#include <algorithm>
#include <cmath>

namespace soundemote::flower_child
{
// Trigger extracted from the RAPT rsScopeScreenScanner used by Flower Child:
// BP_6_6 at 20 Hz, upward zero crossings, and a minimum crossing separation.
// Original source/license: reference/rsmet-scope-scanner (Robin Schmidt).
class WaveformCapture
{
  public:
    static constexpr size_t points = 128;
    using Frame = std::array<float, points>;
    void reset(double newRate)
    {
        rate = std::isfinite(newRate) && newRate >= 1 ? newRate : 48000.;
        bandpass = {};
        dsp::ladder_detail::sync_ladder_coeffs(bandpass, 20., 0., 3, 2, rate);
        previous = 0;
        sinceCross = sinceFrame = sinceTrigger = count = 0;
        triggered = false;
        locked = false;
        minimumCross = std::max(size_t(1), (size_t)std::lround(rate * 20. / 44100.));
        frameInterval = std::max(size_t(1), (size_t)std::ceil(rate / 60.));
        freeWindow = std::clamp((size_t)std::lround(rate * .02), size_t(2), capacity);
        timeout = std::max(freeWindow, (size_t)std::lround(rate * .2));
    }
    WaveformCapture() { reset(48000); }
    bool push(float input, Frame &frame)
    {
        input = std::isfinite(input) ? input : 0.f;
        dsp::ladder_detail::process_one(bandpass, input);
        double filtered = bandpass.lastOut;
        ++sinceFrame;
        ++sinceTrigger;
        ++sinceCross;
        bool ready = false;
        if (sinceCross >= minimumCross && previous < 0 && filtered >= 0)
        {
            if (triggered && count >= 2 && sinceFrame >= frameInterval)
            {
                makeFrame(frame);
                sinceFrame = 0;
                locked = true;
                ready = true;
            }
            triggered = true;
            sinceCross = sinceTrigger = count = 0;
        }
        previous = filtered;
        if (sinceTrigger > timeout)
        {
            triggered = false;
            locked = false;
        }
        if (count == capacity)
        {
            count = 0;
            triggered = false;
            locked = false;
        }
        raw[count++] = input;
        // Silence/DC/no stable pitch: a bounded free-running 20 ms window.
        if (!triggered && count >= freeWindow && sinceFrame >= frameInterval)
        {
            makeFrame(frame);
            sinceFrame = count = 0;
            ready = true;
        }
        return ready;
    }
    bool isLocked() const { return locked; }

  private:
    static constexpr size_t capacity = 65536;
    dsp::ladder_detail::LadderState bandpass{};
    std::array<float, capacity> raw{};
    double rate = 48000, previous = 0;
    size_t sinceCross = 0, sinceFrame = 0, sinceTrigger = 0, count = 0;
    size_t minimumCross = 20, frameInterval = 800, freeWindow = 960, timeout = 9600;
    bool triggered = false, locked = false;
    void makeFrame(Frame &frame) const
    {
        for (size_t i = 0; i < points; ++i)
        {
            double position = (double)i * (double)(count - 1) / (double)(points - 1);
            size_t index = (size_t)position, next = std::min(index + 1, count - 1);
            frame[i] = raw[index] + (raw[next] - raw[index]) * (float)(position - index);
        }
    }
};
} // namespace soundemote::flower_child
