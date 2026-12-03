# Flower Child Filter

The source has been renamed. No build has been authorized or run for the new
identity. Automatic builds/publication are disabled. See [current status and
remaining work](docs/PROJECT_STATUS.md). Previous binaries are legacy drafts.

Soundemote's Flower Child filter family, revived as a CLAP-first stereo effect.

[Source repository](https://github.com/elanhickler/flower-child-filter-clap)
CLAP is the native plugin; VST3, AUv2 (macOS), and standalone use clap-wrapper,
following Sabrina Reverb's SideQuest/JUCE structure.


## Filter bank

27 choices: Flower Child Clean/Dirty/Hard/Downsampled; Human BP6/LP6/LP12;
Yellowjacket; SuperLove LP18/LP24/HP6/BP6; Chaotic Phase Locking;
Sinusoid/Triangle/Sawtooth resonators; RS-MET LP6/12/18/24, HP6/12/18/24,
BP6/12; and bypass.

Frequency and Resonance use the legacy normalized 0..1 domains. Chaos changes
meaning with the selected family. Drive precedes the filter; the soft clipper
follows it. Clip Drive, Threshold and Knee reproduce the sandbox soft clipper.
Soft Clip AA selects Bypass, Off, ADAA 1, or ADAA 2. Output follows dry/wet Mix.
The plugin reports a constant one-sample latency and aligns the dry path.
ADAA treats the output soft clipper, not every nonlinearity in the feedback filters.
Seed deterministically initializes independent left/right noise streams.

Independent cutoff and amplitude followers have Attack, Hold, Decay (seconds),
and bipolar Depth. Detection links the stereo peak, avoiding cancellation from
opposite-polarity channels. Attack/Decay are exponential time constants.

The original 640 x 384 Flower Child panel, artwork, rotary controls, fonts,
central scope and editable parameter readout have been restored.
The scope is now a minimal woscope-derived OpenGL time waveform with Gaussian
beam rendering and Flower Child's filtered zero-crossing locking. It reads
every left-output sample; a bounded display queue drops frames if the UI
stalls. See [scope implementation and GPU validation](docs/WOSCOPE_PORT.md). New soft-clip
settings, ADAA modes and noise seed live in the burger menu.

All controls support host automation and state recall. Use the burger menu
for JSON preset copy/paste, load/save, and zoom. Six starting presets are in
`resources/presets/`. Double-click a knob to reset;
double-click the central value for exact entry. Filter choices use the original
selector position.

## Build

```sh
git submodule update --init --recursive
cmake -S . -B build -DCOPY_AFTER_BUILD=OFF
cmake --build build --config Release --target flower-child-filter-clap_all flower-child-filter-clap-tests flower-child-clap-host
ctest --test-dir build/tests -C Release --output-on-failure
```

Windows: Visual Studio 2022 x64 and CMake 3.28+. macOS/Linux use the same
cross-platform dependency structure; builds on those platforms require CI.
Artifacts: `build/flower-child-filter-clap_assets/`.

## Provenance and fidelity

Original source is preserved under `reference/flower-child/`. Portable DSP ports
and the ADAA soft clipper were copied from `soemdsp-sandbox` and converted to
caller-owned C++ state. No sandbox checkout is required to build or run this repo.
The wrapper derives from Sabrina Reverb and SideQuest Starting Point; Sabrina's
reverb DSP is not used.

This is a revival, not a bit-exact compatibility claim. Human's bell feedback
uses the portable port's documented Q=1, 1 kHz assumption. Flower Child Hard's
ambiguous clipping curve and Downsampled sample-and-hold interpretation are
explained in the DSP source. RS-MET uses the sandbox ladder implementation;
its input/noise conditioning and the modern output clipper differ from the old
framework wrapper. Legacy JUCE preset files are not imported.

See LICENSE.md and docs/REVIVAL_REPORT.md for attribution and validation status.
