/*
 * Flower Child Filter â€” Soundemote
 * Flower Child DSP: Soundemote. UI links JUCE (AGPLv3). See LICENSE.md.
 */

#include <clap/clap.h>
#include "plugin-clap-entry-impl.h"

extern "C"
{

#ifdef __GNUC__
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wattributes"
#endif

    // clang-format off
    const CLAP_EXPORT struct clap_plugin_entry clap_entry = {
        CLAP_VERSION,
        soundemote::flower_child::clap_init,
        soundemote::flower_child::clap_deinit,
        soundemote::flower_child::get_factory
    };
    // clang-format on
#ifdef __GNUC__
#pragma GCC diagnostic pop
#endif
}
