#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <span>
#include <vector>

namespace soundemote::flower_child::ui
{
struct BeamVertex
{
    float x0, y0, x1, y1, along, side;
};
// Product-local time/amplitude mapping; all vertices share physical pixel units.
inline void buildWaveformBeam(std::span<const float> samples, float width, float height,
                              std::vector<BeamVertex> &vertices)
{
    vertices.clear();
    if (samples.size() < 2 || width <= 0 || height <= 0)
        return;
    constexpr float corners[6][2]{{-1, -1}, {-1, 1}, {1, -1}, {1, -1}, {-1, 1}, {1, 1}};
    auto y = [height](float value)
    { return height * (.5f + .44f * std::clamp(std::isfinite(value) ? value : 0.f, -1.f, 1.f)); };
    for (size_t i = 1; i < samples.size(); ++i)
    {
        float x0 = width * (float)(i - 1) / (float)(samples.size() - 1);
        float x1 = width * (float)i / (float)(samples.size() - 1);
        for (auto &corner : corners)
            vertices.push_back({x0, y(samples[i - 1]), x1, y(samples[i]), corner[0], corner[1]});
    }
}
} // namespace soundemote::flower_child::ui
