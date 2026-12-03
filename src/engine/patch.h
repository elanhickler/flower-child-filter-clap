/*
 * Flower Child Filter â€” based on SideQuest Starting Point
 *
 * Parameter surface matches soemdsp-sandbox reverbEffect
 * (public/node-graph-module-definitions.js).
 *
 * Copyright 2024-2025, Paul Walker and Various authors, as described in the github
 * transaction log. Soundemote adaptations for Flower Child Filter.
 *
 * This source repo is released under the MIT license, but has
 * GPL3 dependencies, as such the combined work will be
 * released under GPL3.
 *
 * The source code and license are at https://github.com/baconpaul/sidequest-startingpoint
 */

#ifndef SOUNDEMOTE_FLOWER_CHILD_ENGINE_PATCH_H
#define SOUNDEMOTE_FLOWER_CHILD_ENGINE_PATCH_H

#include <vector>
#include <array>
#include <unordered_map>
#include <algorithm>
#include <clap/clap.h>
#include "configuration.h"
#include "sst/cpputils/constructors.h"
#include "sst/cpputils/active_set_overlay.h"
#include "sst/basic-blocks/params/ParamMetadata.h"
#include "sst/basic-blocks/dsp/Lag.h"
#include "sst/plugininfra/patch-support/patch_base.h"

namespace soundemote::flower_child
{
namespace scpu = sst::cpputils;
namespace pats = sst::plugininfra::patch_support;
using md_t = sst::basic_blocks::params::ParamMetaData;
struct Param : pats::ParamBase, sst::cpputils::active_set_overlay<Param>::participant
{
    Param(const md_t &m) : pats::ParamBase(m) {}

    Param &operator=(const float &val)
    {
        value = val;
        return *this;
    }

    uint64_t adhocFeatures{0};
    enum AdHocFeatureValues : uint64_t
    {
    };

    bool isTemposynced() const
    {
        if (tempoSyncPartner)
            return tempoSyncPartner->value;

        return false;
    }

    Param *tempoSyncPartner{nullptr};

    sst::basic_blocks::dsp::LinearLag<float, false> lag;
};

struct Patch : pats::PatchBase<Patch, Param>
{
    static constexpr uint32_t patchVersion{1};
    static constexpr const char *id{"org.soundemote.flower-child-filter"};

    static constexpr uint32_t floatFlags{CLAP_PARAM_IS_AUTOMATABLE};
    static constexpr uint32_t boolFlags{CLAP_PARAM_IS_AUTOMATABLE | CLAP_PARAM_IS_STEPPED};

    static md_t floatMd() { return md_t().asFloat().withFlags(floatFlags); }
    static md_t boolMd() { return md_t().asBool().withFlags(boolFlags); }
    static md_t intMd() { return md_t().asInt().withFlags(boolFlags); }

    // Host reports the real DSP number (0.43, not 43%). Modulation linear
    // 0..1 lives on soemdsp::plugin::Parameter::getLinear().
    static md_t unit01(float def)
    {
        return floatMd()
            .withRange(0.f, 1.f)
            .withDefault(def)
            .withDimensionlessFormatting()
            .withDecimalPlaces(3);
    }
    static md_t unitRange(float def, float lo, float hi)
    {
        return floatMd()
            .withRange(lo, hi)
            .withDefault(def)
            .withDimensionlessFormatting()
            .withDecimalPlaces(3);
    }

    Patch() : pats::PatchBase<Patch, Param>()

    {
        auto pushParams = [this](auto &from) { this->pushMultipleParams(from.params()); };

        pushParams(flowerChild);

        std::sort(params.begin(), params.end(),
                  [](const Param *a, const Param *b)
                  {
                      auto ga = a->meta.groupName;
                      auto gb = b->meta.groupName;
                      if (ga != gb)
                      {
                          if (ga == "Main")
                              return true;
                          if (gb == "Main")
                              return false;

                          return ga < gb;
                      }

                      return a->meta.id < b->meta.id;
                  });
    }

    struct FlowerChildNode
    {
        Param frequency{floatMd()
                            .withRange(0, 1)
                            .withDefault(0.6f)
                            .withName("Frequency")
                            .withGroupName("Main")
                            .withID(500)
                            .withDimensionlessFormatting()};
        Param resonance{floatMd()
                            .withRange(0, 1)
                            .withDefault(0.25f)
                            .withName("Resonance")
                            .withGroupName("Main")
                            .withID(501)
                            .withDimensionlessFormatting()};
        Param chaos{floatMd()
                        .withRange(0, 1)
                        .withDefault(0.f)
                        .withName("Chaos")
                        .withGroupName("Main")
                        .withID(502)
                        .withDimensionlessFormatting()};
        Param drive{floatMd()
                        .withRange(0, 10)
                        .withDefault(1.f)
                        .withName("Drive")
                        .withGroupName("Main")
                        .withID(503)
                        .withDimensionlessFormatting()};
        Param mix{floatMd()
                      .withRange(0, 1)
                      .withDefault(1.f)
                      .withName("Mix")
                      .withGroupName("Main")
                      .withID(504)
                      .withDimensionlessFormatting()};
        Param amplitude{floatMd()
                            .withRange(0, 2)
                            .withDefault(0.8f)
                            .withName("Output")
                            .withGroupName("Main")
                            .withID(505)
                            .withDimensionlessFormatting()};
        Param mode{intMd()
                       .withRange(0, 26)
                       .withDefault(0)
                       .withName("Filter")
                       .withGroupName("Main")
                       .withID(506)
                       .withUnorderedMapFormatting({{0, "Flower Child Clean"},
                                                    {1, "Flower Child Dirty"},
                                                    {2, "Flower Child Hard"},
                                                    {3, "Flower Child Downsampled"},
                                                    {4, "Human BP6"},
                                                    {5, "Human LP6"},
                                                    {6, "Human LP12"},
                                                    {7, "Yellowjacket BP"},
                                                    {8, "SuperLove LP18"},
                                                    {9, "SuperLove LP24"},
                                                    {10, "SuperLove HP6"},
                                                    {11, "SuperLove BP6"},
                                                    {12, "Chaotic Phase Locking"},
                                                    {13, "Sinusoid Resonator"},
                                                    {14, "Triangle Resonator"},
                                                    {15, "Sawtooth Resonator"},
                                                    {16, "RS-MET LP6"},
                                                    {17, "RS-MET LP12"},
                                                    {18, "RS-MET LP18"},
                                                    {19, "RS-MET LP24"},
                                                    {20, "RS-MET HP6"},
                                                    {21, "RS-MET HP12"},
                                                    {22, "RS-MET HP18"},
                                                    {23, "RS-MET HP24"},
                                                    {24, "RS-MET BP6"},
                                                    {25, "RS-MET BP12"},
                                                    {26, "Bypass"}})};
        Param seed{intMd()
                       .withRange(0, 16777215)
                       .withDefault(0.f)
                       .withName("Seed")
                       .withGroupName("Main")
                       .withID(507)
                       .withDimensionlessFormatting()};
        Param clipDrive{floatMd()
                            .withRange(0, 8)
                            .withDefault(1)
                            .withName("Clip Drive")
                            .withGroupName("Main")
                            .withID(508)
                            .withDimensionlessFormatting()};
        Param threshold{floatMd()
                            .withRange(0, 1)
                            .withDefault(0)
                            .withName("Clip Threshold")
                            .withGroupName("Main")
                            .withID(509)
                            .withDimensionlessFormatting()};
        Param knee{floatMd()
                       .withRange(0, 1)
                       .withDefault(1)
                       .withName("Clip Knee")
                       .withGroupName("Main")
                       .withID(510)
                       .withDimensionlessFormatting()};
        Param aa{intMd()
                     .withRange(0, 3)
                     .withDefault(3)
                     .withName("Soft Clip AA")
                     .withGroupName("Main")
                     .withID(511)
                     .withUnorderedMapFormatting(
                         {{0, "Bypass"}, {1, "Off"}, {2, "ADAA 1"}, {3, "ADAA 2"}})};
        Param freqAttack{floatMd()
                             .withRange(0, 10)
                             .withDefault(0.01)
                             .withName("Cutoff Attack")
                             .withGroupName("Cutoff Envelope")
                             .withID(512)
                             .withDimensionlessFormatting()};
        Param freqHold{floatMd()
                           .withRange(0, 10)
                           .withDefault(0)
                           .withName("Cutoff Hold")
                           .withGroupName("Cutoff Envelope")
                           .withID(513)
                           .withDimensionlessFormatting()};
        Param freqDecay{floatMd()
                            .withRange(0, 10)
                            .withDefault(0.1)
                            .withName("Cutoff Decay")
                            .withGroupName("Cutoff Envelope")
                            .withID(514)
                            .withDimensionlessFormatting()};
        Param freqDepth{floatMd()
                            .withRange(-1, 1)
                            .withDefault(0)
                            .withName("Cutoff Depth")
                            .withGroupName("Cutoff Envelope")
                            .withID(515)
                            .withDimensionlessFormatting()};
        Param ampAttack{floatMd()
                            .withRange(0, 10)
                            .withDefault(0.01)
                            .withName("Amp Attack")
                            .withGroupName("Amp Envelope")
                            .withID(516)
                            .withDimensionlessFormatting()};
        Param ampHold{floatMd()
                          .withRange(0, 10)
                          .withDefault(0)
                          .withName("Amp Hold")
                          .withGroupName("Amp Envelope")
                          .withID(517)
                          .withDimensionlessFormatting()};
        Param ampDecay{floatMd()
                           .withRange(0, 10)
                           .withDefault(0.1)
                           .withName("Amp Decay")
                           .withGroupName("Amp Envelope")
                           .withID(518)
                           .withDimensionlessFormatting()};
        Param ampDepth{floatMd()
                           .withRange(-1, 1)
                           .withDefault(0)
                           .withName("Amp Depth")
                           .withGroupName("Amp Envelope")
                           .withID(519)
                           .withDimensionlessFormatting()};
        std::vector<Param *> params()
        {
            return {&frequency, &resonance, &chaos,     &drive,   &mix,      &amplitude,  &mode,
                    &seed,      &clipDrive, &threshold, &knee,    &aa,       &freqAttack, &freqHold,
                    &freqDecay, &freqDepth, &ampAttack, &ampHold, &ampDecay, &ampDepth};
        }
    };
    FlowerChildNode flowerChild;

    char name[256]{"Init"};

    float migrateParamValueFromVersion(Param *p, float value, uint32_t version);
    void migratePatchFromVersion(uint32_t version);
};
} // namespace soundemote::flower_child
#endif // PATCH_H
