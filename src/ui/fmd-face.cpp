#include "fmd-face.h"
namespace soundemote::fmd::ui
{
FmdFace::FmdFace(PluginEditor &e) : editor(e)
{
    titleBar.setText("FILTERS OF MASS DESTRUCTION", juce::dontSendNotification);
    titleBar.setColour(juce::Label::textColourId, juce::Colour(0xffffbd55));
    titleBar.setFont(juce::Font(24.f, juce::Font::bold));
    addAndMakeVisible(titleBar);
    titleBar.setInterceptsMouseClicks(false, false);
    menuButton.onClick = [&e] { e.showUiSizeMenu(); };
    addAndMakeVisible(menuButton);
    for (auto *p : e.patchCopy.params)
    {
        auto id = p->meta.id;
        auto s = std::make_unique<juce::Slider>();
        auto *control = s.get();
        s->setSliderStyle(juce::Slider::LinearHorizontal);
        s->setTextBoxStyle(juce::Slider::TextBoxRight, false, 165, 28);
        s->setRange(p->meta.minVal, p->meta.maxVal, p->meta.type == md_t::INT ? 1. : 0.);
        s->setDoubleClickReturnValue(true, p->meta.defaultVal);
        s->setValue(p->value, juce::dontSendNotification);
        s->textFromValueFunction = [p](double v)
        {
            auto t = p->meta.valueToString((float)v);
            return juce::String(t ? *t : std::to_string(v));
        };
        s->valueFromTextFunction = [p](const juce::String &t)
        {
            std::string err;
            auto v = p->meta.valueFromString(t.toStdString(), err);
            return (double)(v ? *v : p->value);
        };
        s->onDragStart = [&e, id]
        {
            e.mainToAudio.push({Engine::MainToAudioMsg::BEGIN_EDIT, id});
            e.requestParamsFlush();
        };
        s->onDragEnd = [&e, id]
        {
            e.mainToAudio.push({Engine::MainToAudioMsg::END_EDIT, id});
            e.requestParamsFlush();
        };
        s->onValueChange = [&e, id, control, p]
        {
            bool discreteGesture = !control->isMouseButtonDown();
            if (discreteGesture)
                e.mainToAudio.push({Engine::MainToAudioMsg::BEGIN_EDIT, id});
            e.patchCopy.paramMap.at(id)->value = (float)control->getValue();
            e.mainToAudio.push({Engine::MainToAudioMsg::SET_PARAM, id, (float)control->getValue()});
            if (discreteGesture)
                e.mainToAudio.push({Engine::MainToAudioMsg::END_EDIT, id});
            e.requestParamsFlush();
        };
        e.componentRefreshByID[id] = [control, p]
        { control->setValue(p->value, juce::dontSendNotification); };
        std::unique_ptr<juce::ComboBox> choice;
        if (id == 506 || id == 511)
        {
            choice = std::make_unique<juce::ComboBox>();
            auto *box = choice.get();
            for (int value = (int)p->meta.minVal; value <= (int)p->meta.maxVal; ++value)
            {
                auto text = p->meta.valueToString((float)value);
                box->addItem(text ? *text : std::to_string(value), value + 1);
            }
            box->setSelectedId((int)p->value + 1, juce::dontSendNotification);
            box->onChange = [&e, id, box]
            {
                e.mainToAudio.push({Engine::MainToAudioMsg::BEGIN_EDIT, id});
                e.mainToAudio.push(
                    {Engine::MainToAudioMsg::SET_PARAM, id, (float)(box->getSelectedId() - 1)});
                e.mainToAudio.push({Engine::MainToAudioMsg::END_EDIT, id});
                e.requestParamsFlush();
            };
            e.componentRefreshByID[id] = [box, p]
            { box->setSelectedId((int)p->value + 1, juce::dontSendNotification); };
            addAndMakeVisible(*box);
        }
        else
            addAndMakeVisible(*s);
        choices.push_back(std::move(choice));
        sliders.push_back(std::move(s));
        auto label = std::make_unique<juce::Label>();
        label->setText(p->meta.name, juce::dontSendNotification);
        addAndMakeVisible(*label);
        labels.push_back(std::move(label));
    }
}
void FmdFace::paint(juce::Graphics &g)
{
    g.fillAll(juce::Colour(0xff171c20));
    g.setColour(juce::Colour(0xff9ea9ad));
    g.setFont(13.f);
    g.drawText("SOUNDEMOTE  /  FLOWER CHILD SERIES     /     Menu: presets & zoom", 16,
               getHeight() - 30, getWidth() - 32, 24, juce::Justification::centredLeft);
}
void FmdFace::resized()
{
    titleBar.setBounds(16, 12, getWidth() - 120, 46);
    menuButton.setBounds(getWidth() - 95, 20, 75, 30);
    int height = (getHeight() - 110) / 12;
    int width = getWidth() / 2;
    for (size_t i = 0; i < sliders.size(); ++i)
    {
        int col = i < 12 ? 0 : 1;
        int row = i < 12 ? (int)i : (int)i - 12;
        int y = 65 + row * height;
        labels[i]->setBounds(col * width + 16, y, 110, height - 4);
        sliders[i]->setBounds(col * width + 126, y, width - 142, height - 4);
        if (choices[i])
            choices[i]->setBounds(col * width + 126, y + 8, width - 142, height - 20);
    }
}
} // namespace soundemote::fmd::ui
