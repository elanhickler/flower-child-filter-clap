#pragma once
#include "plugin-editor.h"
namespace soundemote::fmd::ui
{
struct FmdFace : juce::Component
{
    PluginEditor &editor;
    juce::Label titleBar;
    juce::TextButton menuButton{"Menu"};
    std::vector<std::unique_ptr<juce::Slider>> sliders;
    std::vector<std::unique_ptr<juce::Label>> labels;
    std::vector<std::unique_ptr<juce::ComboBox>> choices;
    FmdFace(PluginEditor &);
    void resized() override;
    void paint(juce::Graphics &) override;
    void pushDelayTimes(const float *) {}
};
} // namespace soundemote::fmd::ui
