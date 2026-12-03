#include "main-panel.h"

namespace soundemote::fmd::ui
{

MainPanel::MainPanel(PluginEditor &e) : editor(e)
{
    face = std::make_unique<FmdFace>(e);
    addAndMakeVisible(*face);
}

void MainPanel::resized()
{
    if (face)
        face->setBounds(getLocalBounds());
}

void MainPanel::pushScope(const float times[128])
{
    if (face)
        face->pushScope(times);
}

} // namespace soundemote::fmd::ui
