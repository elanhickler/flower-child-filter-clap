/*
 * Flower Child Filter face host â€” no NamedPanel chrome.
 */

#ifndef SOUNDEMOTE_FLOWER_CHILD_UI_MAIN_PANEL_H
#define SOUNDEMOTE_FLOWER_CHILD_UI_MAIN_PANEL_H

#include <juce_gui_basics/juce_gui_basics.h>
#include "plugin-editor.h"
#include "flower-child-face.h"

namespace soundemote::flower_child::ui
{
struct MainPanel : juce::Component
{
    MainPanel(PluginEditor &editor);
    void resized() override;
    void pushScope(const float times[128]);

    std::unique_ptr<FlowerChildFace> face;
    PluginEditor &editor;
};
} // namespace soundemote::flower_child::ui
#endif
