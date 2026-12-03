Filters of Mass Destruction revives the complete Flower Child filter family as a CLAP-first stereo effect.

- 27 filter choices: Flower Child, Human, Yellowjacket, SuperLove, resonators, RS-MET responses, bypass, and Chaotic Phase Locking.
- Sandbox soft clipper with Off, ADAA 1, and ADAA 2.
- Independent cutoff/amplitude followers with corrected seconds-based attack/hold/decay timing.
- Original Flower Child artwork, rotary layout and fonts restored, with a live scope and central numeric entry.
- New clipper / ADAA settings and noise seed in the burger menu.
- 20 automatable parameters, state recall, six presets, and a resizable editor.

The attached Windows x64 package contains CLAP, VST3, and standalone builds. Windows Release builds, DSP regression tests, a binary CLAP host test, and a standalone UI inspection passed. macOS/Linux builds are handled by CI and are not claimed validated by the Windows test run.

This is an initial revival rather than bit-exact legacy compatibility. See README.md and docs/REVIVAL_REPORT.md for fidelity limits; old XML presets and legacy ADSR/MIDI routing are not imported.

The timing repair fixes a confirmed seconds-to-milliseconds mismatch in the original envelope adapter. It does not claim to reproduce every historical intermittent failure.
