#pragma once
#include "flower-child.h"
#include "ladder.h"
#include "human_filter.h"
#include "yellowjacket_filter.h"
#include "superlove_filter.h"
#include "resonator_filter.h"
#include "chaotic_phase_locking_filter.h"
namespace soundemote::flower_child::dsp
{
class FilterBank
{
    Ladder ladder;
    FlowerChild flower;
    Human human;
    Yellowjacket yellow;
    SuperLove love;
    Resonator resonator;
    Chaotic chaotic;
    int previousMode = -1;
    unsigned seed = 0, lane = 0;

  public:
    void setSeed(unsigned s, unsigned l)
    {
        seed = s;
        lane = l;
        flower.setSeed(s, l);
        love.setSeed(s, l);
        ladder.setSeed(s, l);
    }
    void reset(unsigned s = 0, unsigned l = 0)
    {
        seed = s;
        lane = l;
        previousMode = -1;
        flower.reset(s, l);
        human.reset(s, l);
        yellow.reset(s, l);
        love.reset(s, l);
        resonator.reset(s, l);
        chaotic.reset(s, l);
        ladder.reset(s, l);
    }
    double sample(double in, double freq, double res, double chaos, int mode, double sr)
    {
        if (mode != previousMode)
        {
            reset(seed, lane);
            previousMode = mode;
        }
        if (mode < 4)
            return flower.sample(in, freq, res, chaos, mode, sr);
        if (mode < 7)
            return human.sample(in, freq, res, chaos, mode - 4, sr);
        if (mode == 7)
            return yellow.sample(in, freq, res, chaos, 0, sr);
        if (mode < 12)
            return love.sample(in, freq, res, chaos, mode - 8, sr);
        if (mode == 12)
            return chaotic.sample(in, freq, res, chaos, 0, sr);
        if (mode == 26)
            return in;
        if (mode >= 16)
            return ladder.sample(in, freq, res, chaos, mode - 16, sr);
        return resonator.sample(in, freq, res, chaos, mode - 13, sr);
    }
};
} // namespace soundemote::flower_child::dsp
