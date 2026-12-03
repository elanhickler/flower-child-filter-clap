#pragma once
#include "plugin-editor.h"
#include "waveform-scope.h"
#include <array>
namespace soundemote::fmd::ui
{
struct LegacyKnob : juce::Slider
{
    juce::Image image;
    std::unique_ptr<juce::Drawable> pointer;
    std::function<void()> inspect;
    explicit LegacyKnob(bool large);
    void paint(juce::Graphics &) override;
    void mouseEnter(const juce::MouseEvent &e) override
    {
        if (inspect)
            inspect();
        juce::Slider::mouseEnter(e);
    }
    void mouseDown(const juce::MouseEvent &e) override
    {
        if (inspect)
            inspect();
        juce::Slider::mouseDown(e);
    }
};
struct FmdFace : juce::Component
{
    PluginEditor &editor;
    WaveformScope waveform;
    juce::Label titleBar, parameterName, parameterValue;
    juce::TextButton menuButton{"Menu"};
    juce::ComboBox algorithm, aa, presets;
    juce::Image background, envelopePanels;
    juce::Typeface::Ptr teko, mono, roboto;
    std::vector<std::unique_ptr<LegacyKnob>> knobs;
    std::vector<uint32_t> knobIds;
    std::array<float, 128> scope{};
    uint32_t selected = 500;
    juce::String selectedHelp;
    explicit FmdFace(PluginEditor &);
    void resized() override;
    void paint(juce::Graphics &) override;
    void pushScope(const float *);
    void inspect(uint32_t);
    void updateReadout();
    void send(uint32_t, float, bool bracket = true);
    juce::Rectangle<int> scaled(float, float, float, float) const;
};
} // namespace soundemote::fmd::ui
