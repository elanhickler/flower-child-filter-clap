/* Gaussian segment beam adapted from m1el/woscope (MIT), Igor Null and Chad von Nau.
 * Original shaders/license: reference/woscope. Time-domain mapping: Soundemote.
 */
#include "waveform-scope.h"
#include <cstddef>

namespace soundemote::flower_child::ui
{
namespace
{
constexpr auto vertexShader = R"GLSL(
attribute vec4 aSegment;
attribute vec2 aCorner;
uniform vec2 uViewport;
uniform float uRadius;
varying vec2 vLocal;
varying float vLength;
void main() {
    vec2 delta=aSegment.zw-aSegment.xy;
    float len=length(delta);
    vec2 dir=len>1e-6?delta/len:vec2(1.0,0.0);
    vec2 normal=vec2(-dir.y,dir.x);
    vec2 current=aCorner.x<0.0?aSegment.xy:aSegment.zw;
    vec2 pixel=current+(aCorner.x*dir+aCorner.y*normal)*uRadius;
    vLocal=vec2((len*0.5+uRadius)*aCorner.x+len*0.5,uRadius*aCorner.y);
    vLength=len;
    gl_Position=vec4(pixel/uViewport*2.0-1.0,0.0,1.0);
}
)GLSL";
constexpr auto fragmentShader = R"GLSL(
uniform float uRadius;
uniform float uIntensity;
varying vec2 vLocal;
varying float vLength;
// woscope's fast erf approximation, retained with its MIT attribution.
float beamErf(float x) {
    float s=sign(x),a=abs(x);
    x=1.0+(0.278393+(0.230389+(0.000972+0.078108*a)*a)*a)*a;
    x*=x;
    return s-s/(x*x);
}
void main() {
    float sigma=uRadius/4.0;
    float alpha;
    if(vLength<1e-6) {
        alpha=exp(-dot(vLocal,vLocal)/(2.0*sigma*sigma))/(2.0*sqrt(uRadius));
    } else {
        alpha=beamErf((vLength-vLocal.x)/(1.41421356237*sigma))+beamErf(vLocal.x/(1.41421356237*sigma));
        alpha*=exp(-vLocal.y*vLocal.y/(2.0*sigma*sigma))*uRadius/(2.0*vLength);
    }
    gl_FragColor=vec4(0.04,1.0,0.08,max(0.0,alpha)*uIntensity);
}
)GLSL";
} // namespace
WaveformScope::WaveformScope()
{
    setOpaque(true);
    vertices.reserve((sampleCount - 1) * 6);
    context.setOpenGLVersionRequired(juce::OpenGLContext::openGL3_2);
    context.setRenderer(this);
    context.setComponentPaintingEnabled(false);
    context.setContinuousRepainting(false);
    context.attachTo(*this);
}
WaveformScope::~WaveformScope() { context.detach(); }
void WaveformScope::pushSamples(const float *data)
{
    {
        std::lock_guard lock(dataMutex);
        std::copy(data, data + sampleCount, samples.begin());
    }
    context.triggerRepaint();
}
void WaveformScope::resized()
{
    viewWidth.store(getWidth());
    viewHeight.store(getHeight());
    context.triggerRepaint();
}
juce::String WaveformScope::error() const
{
    std::lock_guard lock(dataMutex);
    return lastError;
}
void WaveformScope::fail(const juce::String &message)
{
    {
        std::lock_guard lock(dataMutex);
        lastError = message;
    }
    state.store(Status::failed);
    auto weak = juce::Component::SafePointer<WaveformScope>(this);
    juce::MessageManager::callAsync(
        [weak]
        {
            if (weak)
            {
                weak->context.setComponentPaintingEnabled(true);
                weak->repaint();
            }
        });
}
void WaveformScope::paint(juce::Graphics &g)
{
    g.fillAll(juce::Colour(0xff09080e));
    if (state.load() != Status::ready)
    {
        g.setColour(juce::Colours::grey);
        g.setFont(10.f);
        g.drawFittedText(state.load() == Status::failed ? "OpenGL scope unavailable"
                                                        : "OpenGL scope inactive",
                         getLocalBounds().reduced(4), juce::Justification::centred, 2);
    }
}
void WaveformScope::newOpenGLContextCreated()
{
    using namespace juce::gl;
    shader = std::make_unique<juce::OpenGLShaderProgram>(context);
    if (!shader->addVertexShader(juce::OpenGLHelpers::translateVertexShaderToV3(vertexShader)) ||
        !shader->addFragmentShader(
            juce::OpenGLHelpers::translateFragmentShaderToV3(fragmentShader)) ||
        !shader->link())
    {
        fail(shader->getLastError());
        shader.reset();
        return;
    }
    viewport = std::make_unique<juce::OpenGLShaderProgram::Uniform>(*shader, "uViewport");
    radius = std::make_unique<juce::OpenGLShaderProgram::Uniform>(*shader, "uRadius");
    intensity = std::make_unique<juce::OpenGLShaderProgram::Uniform>(*shader, "uIntensity");
    segment = std::make_unique<juce::OpenGLShaderProgram::Attribute>(*shader, "aSegment");
    corner = std::make_unique<juce::OpenGLShaderProgram::Attribute>(*shader, "aCorner");
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    if (!vao || !vbo)
    {
        fail("OpenGL buffer allocation failed");
        return;
    }
    state.store(Status::ready);
}
void WaveformScope::draw(int w, int h, float scale)
{
    using namespace juce::gl;
    glViewport(0, 0, w, h);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    juce::OpenGLHelpers::clear(juce::Colour(0xff09080e));
    if (state.load() != Status::ready || !shader)
        return;
    std::array<float, sampleCount> frame;
    {
        std::lock_guard lock(dataMutex);
        frame = samples;
    }
    buildWaveformBeam(frame, (float)w, (float)h, vertices);
    const float beamRadius = 3.f * scale;
    shader->use();
    viewport->set((float)w, (float)h);
    radius->set(beamRadius);
    // Time-domain scan: preserve energy as sample density or DPI changes.
    intensity->set(.9f / beamRadius * (float)w / (float)(sampleCount - 1));
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(vertices.size() * sizeof(BeamVertex)),
                 vertices.data(), GL_STREAM_DRAW);
    auto a = (GLuint)segment->attributeID, b = (GLuint)corner->attributeID;
    glEnableVertexAttribArray(a);
    glEnableVertexAttribArray(b);
    glVertexAttribPointer(a, 4, GL_FLOAT, GL_FALSE, sizeof(BeamVertex), nullptr);
    glVertexAttribPointer(b, 2, GL_FLOAT, GL_FALSE, sizeof(BeamVertex),
                          (void *)offsetof(BeamVertex, along));
    glDrawArrays(GL_TRIANGLES, 0, (GLsizei)vertices.size());
    glDisableVertexAttribArray(a);
    glDisableVertexAttribArray(b);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    glDisable(GL_BLEND);
}
void WaveformScope::renderOpenGL()
{
    float scale = (float)context.getRenderingScale();
    draw(std::max(1, juce::roundToInt(viewWidth.load() * scale)),
         std::max(1, juce::roundToInt(viewHeight.load() * scale)), scale);
}
void WaveformScope::openGLContextClosing()
{
    using namespace juce::gl;
    state.store(Status::waiting);
    viewport.reset();
    radius.reset();
    intensity.reset();
    segment.reset();
    corner.reset();
    shader.reset();
    if (vbo)
        glDeleteBuffers(1, &vbo);
    if (vao)
        glDeleteVertexArrays(1, &vao);
    vbo = vao = 0;
}
juce::Image WaveformScope::captureFrame(float scale)
{
    juce::Image image;
    if (state.load() != Status::ready)
        return image;
    context.executeOnGLThread(
        [this, &image, scale](juce::OpenGLContext &gl)
        {
            const int w = std::max(1, juce::roundToInt(viewWidth.load() * scale)),
                      h = std::max(1, juce::roundToInt(viewHeight.load() * scale));
            auto previous = juce::OpenGLFrameBuffer::getCurrentFrameBufferTarget();
            juce::OpenGLFrameBuffer frame;
            if (!frame.initialise(gl, w, h) || !frame.makeCurrentRenderingTarget())
                return;
            draw(w, h, scale);
            std::vector<juce::PixelARGB> pixels((size_t)w * h);
            if (frame.readPixels(pixels.data(), {0, 0, w, h}))
            {
                image = juce::Image(juce::Image::ARGB, w, h, true);
                for (int y = 0; y < h; ++y)
                    for (int x = 0; x < w; ++x)
                        image.setPixelAt(
                            x, y, juce::Colour(pixels[(size_t)(h - 1 - y) * w + x].getInARGBMaskOrder()));
            }
            gl.extensions.glBindFramebuffer(juce::gl::GL_FRAMEBUFFER, previous);
        },
        true);
    return image;
}
} // namespace soundemote::flower_child::ui
