/*
 * Filters of Mass Destruction â€” Soundemote
 * Flower Child DSP: Soundemote. UI links JUCE (AGPLv3). See LICENSE.md.
 */

#ifndef SOUNDEMOTE_FMD_CLAP_PLUGIN_CLAP_ENTRY_IMPL_H
#define SOUNDEMOTE_FMD_CLAP_PLUGIN_CLAP_ENTRY_IMPL_H

namespace soundemote::fmd
{
const void *get_factory(const char *factory_id);
bool clap_init(const char *p);
void clap_deinit();
} // namespace soundemote::fmd

#endif
