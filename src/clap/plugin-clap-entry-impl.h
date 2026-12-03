/*
 * Flower Child Filter â€” Soundemote
 * Flower Child DSP: Soundemote. UI links JUCE (AGPLv3). See LICENSE.md.
 */

#ifndef SOUNDEMOTE_FLOWER_CHILD_CLAP_PLUGIN_CLAP_ENTRY_IMPL_H
#define SOUNDEMOTE_FLOWER_CHILD_CLAP_PLUGIN_CLAP_ENTRY_IMPL_H

namespace soundemote::flower_child
{
const void *get_factory(const char *factory_id);
bool clap_init(const char *p);
void clap_deinit();
} // namespace soundemote::flower_child

#endif
