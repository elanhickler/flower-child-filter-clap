#pragma once
#include <juce_opengl/juce_opengl.h>
#include "waveform-beam.h"
#include <atomic>
#include <mutex>

namespace soundemote::flower_child::ui
{
class WaveformScope final : public juce::Component, private juce::OpenGLRenderer
{
  public:
    static constexpr size_t sampleCount = 128;
    enum class Status
    {
        waiting,
        ready,
        failed
    };
    WaveformScope();
    ~WaveformScope() override;
    void pushSamples(const float *data);
    void resized() override;
    void paint(juce::Graphics &) override;
    Status status() const { return state.load(); }
    juce::String error() const;
    // A real GL framebuffer readback, for the renderer proof and diagnostics.
    juce::Image captureFrame(float scale = 2.f);

  private:
    juce::OpenGLContext context;
    std::unique_ptr<juce::OpenGLShaderProgram> shader;
    std::unique_ptr<juce::OpenGLShaderProgram::Uniform> viewport, radius, intensity;
    std::unique_ptr<juce::OpenGLShaderProgram::Attribute> segment, corner;
    std::atomic<Status> state{Status::waiting};
    std::atomic<int> viewWidth{1}, viewHeight{1};
    mutable std::mutex dataMutex;
    std::array<float, sampleCount> samples{};
    juce::String lastError;
    std::vector<BeamVertex> vertices;
    unsigned vao = 0, vbo = 0;
    void newOpenGLContextCreated() override;
    void renderOpenGL() override;
    void openGLContextClosing() override;
    void draw(int width, int height, float scale);
    void fail(const juce::String &);
};
} // namespace soundemote::flower_child::ui
