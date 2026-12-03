#include "ui/plugin-editor.h"
#include "ui/main-panel.h"
#include "ui/flower-child-artwork.h"
#include <iostream>
#include <cmath>

int main(int argc, char **argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    clap_host_t host{CLAP_VERSION,
                     nullptr,
                     "Offline editor render",
                     "Soundemote",
                     "",
                     "1",
                     [](const clap_host_t *, const char *) -> const void * { return nullptr; },
                     [](const clap_host_t *) {},
                     [](const clap_host_t *) {},
                     [](const clap_host_t *) {}};
    auto engine = std::make_unique<soundemote::flower_child::Engine>();
    engine->clapHost = &host;
    engine->setSampleRate(48000);
    auto editor = std::make_unique<soundemote::flower_child::ui::PluginEditor>(
        engine->audioToUi, engine->mainToAudio, &host, engine->scopeToUi);
    editor->zoomFactor = 1;
    editor->setSize(640, 384);
    clap_output_events_t events{
        nullptr, [](const clap_output_events_t *, const clap_event_header_t *) { return true; }};
    for (int i = 0; i < 4096; ++i)
    {
        float sample =
            .3f * std::sin((float)i * juce::MathConstants<float>::twoPi * 440.f / 48000.f);
        const float *input[]{&sample, &sample};
        engine->process(&events, input, 2, 1);
    }
    editor->idle();
    bool sawSignal = false;
    for (auto sample : editor->mainPanel->face->scope)
        sawSignal |= std::abs(sample) > 1e-5f;
    if (!sawSignal)
        return 6;
    int size = 0;
    if (!FlowerChildArtwork::getNamedResource("EnvelopeSweep_json", size) || size == 0)
        return 2;
    auto image = editor->createComponentSnapshot(editor->getLocalBounds(), true, 2.f);
    if (argc != 2 || !image.isValid())
        return 3;
    juce::File file = juce::File::getCurrentWorkingDirectory().getChildFile(argv[1]);
    auto stream = file.createOutputStream();
    if (!stream)
        return 4;
    stream->setPosition(0);
    stream->truncate();
    juce::PNGImageFormat png;
    if (!png.writeImageToStream(image, *stream))
        return 5;
    std::cout << "Rendered editor chrome only; use flower-child-woscope-proof for the actual OpenGL beam\n";
}
