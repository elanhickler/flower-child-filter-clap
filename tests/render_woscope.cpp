#include "ui/plugin-editor.h"
#include "ui/main-panel.h"
#include <iostream>
#include <cmath>

// Native graphics self-test: no mouse/keyboard automation or screen capture.
// The temporary peer closes itself; images are read from the scope's GL FBO.
class ScopeProof final : public juce::JUCEApplication, private juce::Timer
{
    clap_host_t host{CLAP_VERSION,
                     nullptr,
                     "GPU scope proof",
                     "Soundemote",
                     "",
                     "1",
                     [](const clap_host_t *, const char *) -> const void * { return nullptr; },
                     [](const clap_host_t *) {},
                     [](const clap_host_t *) {},
                     [](const clap_host_t *) {}};
    std::unique_ptr<soundemote::flower_child::Engine> engine;
    std::unique_ptr<soundemote::flower_child::ui::PluginEditor> editor;
    std::unique_ptr<juce::DocumentWindow> window;
    juce::String outputPath;
    int ticks = 0, stage = 0;

  public:
    const juce::String getApplicationName() override { return "Flower Child OpenGL renderer proof"; }
    const juce::String getApplicationVersion() override { return "1"; }
    void initialise(const juce::String &args) override
    {
        outputPath = args.trim().unquoted();
        engine = std::make_unique<soundemote::flower_child::Engine>();
        engine->clapHost = &host;
        engine->setSampleRate(48000);
        window =
            std::make_unique<juce::DocumentWindow>("Scope proof", juce::Colours::black, 0, true);
        createEditor();
        window->setTopLeftPosition(80, 80);
        window->setVisible(true);
        startTimer(50);
    }
    void createEditor()
    {
        if (editor)
        {
            window->clearContentComponent();
            editor.reset();
        }
        editor = std::make_unique<soundemote::flower_child::ui::PluginEditor>(
            engine->audioToUi, engine->mainToAudio, &host, engine->scopeToUi);
        editor->zoomFactor = 1;
        editor->setSize(640, 384);
        window->setContentNonOwned(editor.get(), true);
    }
    void finish(int code, const juce::String &message)
    {
        std::cout << message << std::endl;
        setApplicationReturnValue(code);
        stopTimer();
        quit();
    }
    void shutdown() override
    {
        stopTimer();
        if (window)
            window->clearContentComponent();
        editor.reset();
        window.reset();
        engine.reset();
    }
    void timerCallback() override
    {
        using Scope = soundemote::flower_child::ui::WaveformScope;
        auto &scope = editor->mainPanel->face->waveform;
        if (scope.status() == Scope::Status::failed)
        {
            finish(2, scope.error());
            return;
        }
        if (++ticks > 300)
        {
            finish(3, "Timed out waiting for an actual OpenGL context");
            return;
        }
        if (scope.status() != Scope::Status::ready)
            return;
        clap_output_events_t events{nullptr, [](const clap_output_events_t *,
                                                const clap_event_header_t *) { return true; }};
        for (int i = 0; i < 16384; ++i)
        {
            float x =
                .3f * std::sin((float)i * juce::MathConstants<float>::twoPi * 440.f / 48000.f);
            const float *input[]{&x, &x};
            engine->process(&events, input, 2, 1);
            if (i % 512 == 0)
                editor->idle();
        }
        editor->idle();
        if (!engine->scopeCapture.isLocked())
        {
            finish(8, "Waveform lock was not acquired");
            return;
        }
        auto beam = scope.captureFrame(2.f);
        if (!beam.isValid())
        {
            finish(4, "GPU framebuffer readback failed");
            return;
        }
        int lit = 0, columns = 0;
        for (int x = 0; x < beam.getWidth(); ++x)
        {
            bool seen = false;
            for (int y = 0; y < beam.getHeight(); ++y)
            {
                auto c = beam.getPixelAt(x, y);
                if (c.getGreen() > c.getRed() + 30)
                {
                    ++lit;
                    seen = true;
                }
            }
            if (seen)
                ++columns;
        }
        if (lit < 100 || columns < beam.getWidth() * 8 / 10)
        {
            finish(5, "Beam did not span the time axis");
            return;
        }
        if (stage == 0)
        {
            auto image = editor->createComponentSnapshot(editor->getLocalBounds(), true, 2.f);
            {
                juce::Graphics graphics(image);
                graphics.drawImageAt(beam, 238 * 2, 113 * 2);
            }
            auto file = juce::File::getCurrentWorkingDirectory().getChildFile(outputPath);
            auto stream = file.createOutputStream();
            if (!stream)
            {
                finish(6, "Cannot save proof image");
                return;
            }
            stream->setPosition(0);
            stream->truncate();
            juce::PNGImageFormat png;
            png.writeImageToStream(image, *stream);
            std::array<float, Scope::sampleCount> zero{};
            scope.pushSamples(zero.data());
            auto silence = scope.captureFrame(1.f);
            auto middle = silence.getPixelAt(silence.getWidth() / 2, silence.getHeight() / 2);
            if (middle.getGreen() < 50)
            {
                finish(7, "Silence did not render as a horizontal beam");
                return;
            }
            stage = 1;
            ticks = 0;
            createEditor();
            return;
        }
        finish(0, "Real OpenGL shader/readback, full-width waveform, silence and editor/context "
                  "recreation passed");
    }
};
START_JUCE_APPLICATION(ScopeProof)
