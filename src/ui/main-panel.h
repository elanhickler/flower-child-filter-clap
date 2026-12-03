/*
 * Filters of Mass Destruction face host â€” no NamedPanel chrome.
 */

#ifndef SOUNDEMOTE_FMD_UI_MAIN_PANEL_H
#define SOUNDEMOTE_FMD_UI_MAIN_PANEL_H

#include <juce_gui_basics/juce_gui_basics.h>
#include "plugin-editor.h"
#include "fmd-face.h"

namespace soundemote::fmd::ui
{
struct MainPanel : juce::Component
{
    MainPanel(PluginEditor &editor);
    void resized() override;
    void pushDelayTimes(const float times[14]);

    std::unique_ptr<FmdFace> face;
    PluginEditor &editor;
};
} // namespace soundemote::fmd::ui
#endif
