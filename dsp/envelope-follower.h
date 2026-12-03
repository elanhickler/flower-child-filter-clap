#pragma once
#include <algorithm>
#include <cmath>

namespace soundemote::flower_child::dsp
{
// Exponential attack/hold/decay follower. Time constants and hold use seconds.
// Called exactly once per host sample, independently of filter or AA mode.
class EnvelopeFollower
{
    double value = 0, elapsedSincePeak = 0;

  public:
    void reset()
    {
        value = 0;
        elapsedSincePeak = 0;
    }
    double sample(double input, double attack, double hold, double decay, double rate)
    {
        if (!std::isfinite(rate) || rate < 1)
            return value;
        const double dt = 1 / rate;
        const double target = std::clamp(std::isfinite(input) ? std::abs(input) : 0., 0., 1.);
        attack = std::isfinite(attack) ? std::max(0., attack) : 0.;
        hold = std::isfinite(hold) ? std::max(0., hold) : 0.;
        decay = std::isfinite(decay) ? std::max(0., decay) : 0.;
        if (target >= value)
        {
            value = attack > 0 ? target + (value - target) * std::exp(-dt / attack) : target;
            elapsedSincePeak = 0;
        }
        else if (elapsedSincePeak + dt * .000001 < hold)
        {
            elapsedSincePeak += dt;
        }
        else
        {
            value = decay > 0 ? target + (value - target) * std::exp(-dt / decay) : target;
        }
        return value;
    }
};
} // namespace soundemote::flower_child::dsp
