/*
 * Flower Child Filter â€” Soundemote
 * Flower Child DSP: Soundemote. UI links JUCE (AGPLv3). See LICENSE.md.
 */

#include "patch.h"
namespace soundemote::flower_child
{

float Patch::migrateParamValueFromVersion(Param *p, float value, uint32_t version) { return value; }

void Patch::migratePatchFromVersion(uint32_t version) {}

} // namespace soundemote::flower_child
