> Historical pre-rename record. The builds described below do not validate the current renamed identity.

Flower Child Filter revives the complete Flower Child filter family as a CLAP-first stereo effect.

- 27 filter choices: Flower Child, Human, Yellowjacket, SuperLove, resonators, RS-MET responses, bypass, and Chaotic Phase Locking.
- Sandbox soft clipper with Off, ADAA 1, and ADAA 2.
- Independent cutoff/amplitude followers with corrected seconds-based attack/hold/decay timing.
- Original Flower Child artwork, rotary layout and fonts restored, with a live scope and central numeric entry.
- New clipper / ADAA settings and noise seed in the burger menu.
- 20 automatable parameters, state recall, six presets, and a resizable editor.

The packages contain CLAP, VST3, and standalone builds; macOS also includes AUv2.
Windows, universal macOS, native Ubuntu 24.04, and Docker Ubuntu 20 release builds
and DSP regressions passed. Windows binary CLAP-host tests passed. The restored
editor was verified through an offline JUCE render fed by DSP scope snapshots;
no interactive DAW listening session is claimed.


This is an initial revival rather than bit-exact legacy compatibility. See README.md and docs/REVIVAL_REPORT.md for fidelity limits; old XML presets and legacy ADSR/MIDI routing are not imported.

The timing repair fixes a confirmed seconds-to-milliseconds mismatch in the original envelope adapter. It does not claim to reproduce every historical intermittent failure.
