#include "fmd-face.h"
#include "fmd-artwork.h"
#include <cmath>
namespace soundemote::fmd::ui
{
LegacyKnob::LegacyKnob(bool large)
{
    image = juce::ImageCache::getFromMemory(
        large ? FmdArtwork::knob_big_png : FmdArtwork::knob_small_png,
        large ? FmdArtwork::knob_big_pngSize : FmdArtwork::knob_small_pngSize);
    pointer = juce::Drawable::createFromImageData(
        large ? FmdArtwork::knob_big_ringpointer_svg : FmdArtwork::knob_small_ringpointer_svg,
        large ? FmdArtwork::knob_big_ringpointer_svgSize
              : FmdArtwork::knob_small_ringpointer_svgSize);
    setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    setMouseDragSensitivity(220);
}
void LegacyKnob::paint(juce::Graphics &g)
{
    g.drawImage(image, getLocalBounds().toFloat());
    if (!pointer)
        return;
    float size = (float)getWidth();
    float angle =
        juce::degreesToRadians((float)(-135 + 270 * valueToProportionOfLength(getValue())));
    juce::Graphics::ScopedSaveState save(g);
    g.addTransform(juce::AffineTransform::rotation(angle, size * .5f, size * .5f));
    pointer->drawWithin(g, {0, 0, size, size}, juce::RectanglePlacement::stretchToFit, 1.f);
}
FmdFace::FmdFace(PluginEditor &e) : editor(e)
{
    background = juce::ImageCache::getFromMemory(FmdArtwork::backround_2x_png,
                                                 FmdArtwork::backround_2x_pngSize);
    envelopePanels = juce::ImageCache::getFromMemory(FmdArtwork::ef_adsr_section_2x_png,
                                                     FmdArtwork::ef_adsr_section_2x_pngSize);
    teko = juce::Typeface::createSystemTypefaceFor(FmdArtwork::TekoMedium_ttf,
                                                   FmdArtwork::TekoMedium_ttfSize);
    mono = juce::Typeface::createSystemTypefaceFor(FmdArtwork::ShareTechMonoRegular_ttf,
                                                   FmdArtwork::ShareTechMonoRegular_ttfSize);
    roboto = juce::Typeface::createSystemTypefaceFor(FmdArtwork::RobotoRegular_ttf,
                                                     FmdArtwork::RobotoRegular_ttfSize);
    addAndMakeVisible(titleBar);
    addAndMakeVisible(parameterName);
    addAndMakeVisible(parameterValue);
    addAndMakeVisible(menuButton);
    addAndMakeVisible(algorithm);
    addChildComponent(aa);
    addAndMakeVisible(presets);
    titleBar.setText("FILTERS OF MASS DESTRUCTION", juce::dontSendNotification);
    titleBar.setColour(juce::Label::textColourId, juce::Colour(0xffd0ccd8));
    titleBar.setInterceptsMouseClicks(false, false);
    menuButton.onClick = [this] { editor.showUiSizeMenu(); };
    parameterName.setJustificationType(juce::Justification::centred);
    parameterName.setColour(juce::Label::textColourId, juce::Colour(0xffaaa17c));
    parameterValue.setJustificationType(juce::Justification::centred);
    parameterValue.setColour(juce::Label::textColourId, juce::Colour(0xffd4cfa7));
    parameterValue.setEditable(false, true, false);
    parameterValue.onTextChange = [this]
    {
        auto *p = editor.patchCopy.paramMap.at(selected);
        std::string error;
        auto v = p->meta.valueFromString(parameterValue.getText().toStdString(), error);
        if (v)
            send(selected, *v);
        else
            updateReadout();
    };
    auto setupChoice = [this](juce::ComboBox &box, uint32_t id)
    {
        auto *p = editor.patchCopy.paramMap.at(id);
        for (int i = (int)p->meta.minVal; i <= (int)p->meta.maxVal; ++i)
        {
            auto t = p->meta.valueToString((float)i);
            box.addItem(t ? *t : std::to_string(i), i + 1);
        }
        box.setSelectedId((int)p->value + 1, juce::dontSendNotification);
        box.onChange = [this, &box, id]
        {
            send(id, (float)(box.getSelectedId() - 1));
            inspect(id);
        };
        editor.componentRefreshByID[id] = [this, &box, p, id]
        {
            box.setSelectedId((int)p->value + 1, juce::dontSendNotification);
            if (selected == id)
                updateReadout();
            repaint();
        };
    };
    setupChoice(algorithm, 506);
    setupChoice(aa, 511);
    const char *names[]{"Clean Start",    "Human Voice",    "Yellowjacket Bite",
                        "SuperLove Bass", "Envelope Sweep", "Triangle Growl"};
    for (int i = 0; i < 6; ++i)
        presets.addItem(names[i], i + 1);
    presets.setText("Factory presets", juce::dontSendNotification);
    presets.onChange = [this]
    {
        const char *files[]{"CleanStart_json",    "HumanVoice_json",    "YellowjacketBite_json",
                            "SuperLoveBass_json", "EnvelopeSweep_json", "TriangleGrowl_json"};
        int i = presets.getSelectedId() - 1;
        if (i < 0 || i >= 6)
            return;
        int size = 0;
        auto *t = FmdArtwork::getNamedResource(files[i], size);
        if (t)
            editor.applyJsonPreset(juce::String::fromUTF8(t, size));
    };
    for (auto *p : e.patchCopy.params)
    {
        auto id = p->meta.id;
        if (id == 506 || id == 511 || id == 507 || (id >= 508 && id <= 510))
            continue;
        auto k = std::make_unique<LegacyKnob>(id == 500);
        auto *c = k.get();
        c->setName(p->meta.name);
        c->setTitle(p->meta.name);
        c->setRange(p->meta.minVal, p->meta.maxVal, p->meta.type == md_t::INT ? 1. : 0.);
        c->setDoubleClickReturnValue(true, p->meta.defaultVal);
        if ((id >= 512 && id <= 518 && id != 515) || id == 503 || id == 508)
            c->setSkewFactorFromMidPoint(id >= 512 ? .1 : 1.);
        c->setValue(p->value, juce::dontSendNotification);
        c->inspect = [this, id] { inspect(id); };
        c->onDragStart = [this, id]
        {
            editor.mainToAudio.push({Engine::MainToAudioMsg::BEGIN_EDIT, id});
            editor.requestParamsFlush();
        };
        c->onDragEnd = [this, id]
        {
            editor.mainToAudio.push({Engine::MainToAudioMsg::END_EDIT, id});
            editor.requestParamsFlush();
        };
        c->onValueChange = [this, id, c]
        { send(id, (float)c->getValue(), !c->isMouseButtonDown()); };
        editor.componentRefreshByID[id] = [this, id, p, c]
        {
            c->setValue(p->value, juce::dontSendNotification);
            if (selected == id)
                updateReadout();
        };
        addAndMakeVisible(*c);
        knobIds.push_back(id);
        knobs.push_back(std::move(k));
    }
    for (uint32_t id : {507u, 508u, 509u, 510u})
        editor.componentRefreshByID[id] = [this, id]
        {
            if (selected == id)
                updateReadout();
            repaint();
        };
    inspect(500);
}
void FmdFace::send(uint32_t id, float v, bool bracket)
{
    auto *p = editor.patchCopy.paramMap.at(id);
    v = std::clamp(v, p->meta.minVal, p->meta.maxVal);
    if (bracket)
        editor.mainToAudio.push({Engine::MainToAudioMsg::BEGIN_EDIT, id});
    p->value = v;
    editor.mainToAudio.push({Engine::MainToAudioMsg::SET_PARAM, id, v});
    if (bracket)
        editor.mainToAudio.push({Engine::MainToAudioMsg::END_EDIT, id});
    editor.requestParamsFlush();
    inspect(id);
}
void FmdFace::inspect(uint32_t id)
{
    selected = id;
    if (id >= 512)
        selectedHelp = "Attack / hold / decay use seconds. Depth adds envelope modulation. Timing "
                       "follows the host sample rate.";
    else if (id == 511)
        selectedHelp =
            "Output soft clipper: bypass, direct shaping, first-order ADAA, or second-order ADAA.";
    else if (id >= 508)
        selectedHelp = "Sandbox soft-knee clipper. Drive pushes the curve; Threshold sets its "
                       "onset; Knee controls the transition.";
    else if (id == 506)
        selectedHelp =
            "Choose from the complete Flower Child family, resonators and RS-MET filter responses.";
    else if (id == 507)
        selectedHelp = "Deterministic noise seed. Left and right use independent streams.";
    else
        selectedHelp = "Drag to edit. Double-click the central value for exact entry. Double-click "
                       "a knob to reset.";
    updateReadout();
    repaint();
}
void FmdFace::updateReadout()
{
    auto *p = editor.patchCopy.paramMap.at(selected);
    parameterName.setText(p->meta.name, juce::dontSendNotification);
    auto t = p->meta.valueToString(p->value);
    parameterValue.setText(p->meta.type == md_t::FLOAT
                               ? juce::String(p->value, 5)
                               : juce::String(t ? *t : std::to_string(p->value)),
                           juce::dontSendNotification);
}
juce::Rectangle<int> FmdFace::scaled(float x, float y, float w, float h) const
{
    float s = (float)getWidth() / 640.f;
    return juce::Rectangle<float>(x * s, y * s, w * s, h * s).toNearestInt();
}
void FmdFace::resized()
{
    float s = (float)getWidth() / 640.f;
    titleBar.setVisible(false);
    titleBar.setFont(juce::Font(teko).withHeight(19 * s));
    presets.setBounds(scaled(3, 2, 609, 22));
    menuButton.setButtonText(juce::String::fromUTF8("\xe2\x98\xb0"));
    menuButton.setBounds(scaled(616, 2, 22, 22));
    algorithm.setBounds(scaled(11, 31, 209, 23));
    parameterName.setBounds(scaled(265, 76, 110, 18));
    parameterName.setFont(juce::Font(teko).withHeight(18 * s));
    parameterValue.setBounds(scaled(257, 94, 126, 23));
    parameterValue.setFont(juce::Font(mono).withHeight(16 * s));
    aa.setBounds(scaled(247, 270, 146, 25));
    for (size_t i = 0; i < knobs.size(); ++i)
    {
        float x = 0, y = 0, w = 40;
        switch (knobIds[i])
        {
        case 500:
            x = 108;
            y = 139;
            w = 70;
            break;
        case 501:
            x = 188;
            y = 210;
            break;
        case 502:
            x = 188;
            y = 99;
            break;
        case 503:
            x = 412;
            y = 99;
            break;
        case 505:
            x = 412;
            y = 210;
            break;
        case 504:
            x = 477;
            y = 154;
            break;
        case 512:
            x = 63;
            y = 140;
            w = 25;
            break;
        case 513:
            x = 26;
            y = 161;
            w = 25;
            break;
        case 514:
            x = 63;
            y = 183;
            w = 25;
            break;
        case 515:
            x = 133;
            y = 250;
            w = 20;
            break;
        case 516:
            x = 551;
            y = 140;
            w = 25;
            break;
        case 517:
            x = 588;
            y = 161;
            w = 25;
            break;
        case 518:
            x = 551;
            y = 183;
            w = 25;
            break;
        case 519:
            x = 488;
            y = 250;
            w = 20;
            break;
        case 508:
            x = 44;
            y = 414;
            w = 34;
            break;
        case 509:
            x = 204;
            y = 414;
            w = 34;
            break;
        case 510:
            x = 364;
            y = 414;
            w = 34;
            break;
        case 507:
            x = 524;
            y = 414;
            w = 34;
            break;
        }
        knobs[i]->setBounds(scaled(x, y, w, w * 1.11f));
    }
}
void FmdFace::pushScope(const float *data)
{
    std::copy(data, data + scope.size(), scope.begin());
    repaint(scaled(238, 113, 164, 122));
}
void FmdFace::paint(juce::Graphics &g)
{
    g.fillAll(juce::Colour(0xff100f1c));
    float s = (float)getWidth() / 640.f;
    juce::Graphics::ScopedSaveState save(g);
    g.addTransform(juce::AffineTransform::scale(s));
    g.drawImage(background, {0, 24, 640, 360});
    g.drawImage(envelopePanels, 0, 80, 150, 200, 0, 0, 300, 400);
    g.drawImage(envelopePanels, 490, 80, 150, 200, 600, 0, 300, 400);
    g.setColour(juce::Colour(0xff191322));
    g.fillRect(490.f, 27.f, 150.f, 34.f);
    g.setColour(juce::Colour(0xffddd8e8));
    g.setFont(juce::Font(teko).withHeight(17));
    g.drawText("FILTERS OF MASS", 490, 28, 142, 15, juce::Justification::centred);
    g.drawText("DESTRUCTION", 490, 43, 142, 15, juce::Justification::centred);
    g.drawText("CHAOS", 171, 76, 72, 24, juce::Justification::centred);
    // The old smoothing/oversampling slots are not exposed as dummy controls.
    juce::Path shield;
    shield.startNewSubPath(237, 253);
    shield.lineTo(403, 253);
    shield.lineTo(403, 300);
    shield.lineTo(347, 328);
    shield.lineTo(293, 328);
    shield.lineTo(237, 300);
    shield.closeSubPath();
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xff302739), 320, 253,
                                           juce::Colour(0xff1b1624), 320, 328, false));
    g.fillPath(shield);
    g.setColour(juce::Colour(0xffbfb7cc));
    g.setFont(juce::Font(teko).withHeight(15));
    g.drawText("FLOWER CHILD SERIES", 242, 276, 156, 20, juce::Justification::centred);
    g.setFont(juce::Font(mono).withHeight(11));
    g.drawText("CLAP", 242, 301, 156, 16, juce::Justification::centred);
    g.setFont(juce::Font(teko).withHeight(14));
    g.drawText("CUTOFF ENVELOPE", 5, 63, 135, 18, juce::Justification::centred);
    g.drawText("AMPLITUDE ENVELOPE", 500, 63, 135, 18, juce::Justification::centred);
    g.setColour(juce::Colour(0xff09080e));
    g.fillRoundedRectangle(238, 113, 164, 122, 3);
    g.setColour(juce::Colour(0xff302a43));
    for (int i = 1; i < 4; ++i)
        g.drawHorizontalLine(113 + i * 30, 238, 402);
    juce::Path trace;
    for (size_t i = 0; i < scope.size(); ++i)
    {
        float x = 240.f + (float)i * 160.f / (float)(scope.size() - 1);
        float y = 174.f - std::clamp(scope[i], -1.f, 1.f) * 55.f;
        if (!i)
            trace.startNewSubPath(x, y);
        else
            trace.lineTo(x, y);
    }
    g.setColour(juce::Colour(0xffbcb5f2));
    g.strokePath(trace, juce::PathStrokeType(1.2f));
    g.setColour(juce::Colour(0xffd2c9dd));
    g.setFont(juce::Font(roboto).withHeight(9));
    g.drawFittedText(selectedHelp, 418, 325, 205, 48, juce::Justification::topLeft, 4);
}
} // namespace soundemote::fmd::ui
