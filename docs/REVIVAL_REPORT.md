> Historical pre-rename record. The builds described below do not validate the current renamed identity.

# Flower Child Filter revival checkpoint

Date: 2026-12-03 (America/Phoenix). Version: 0.1.0.

## Delivered

- New repository: flower-child-filter-clap, derived from Sabrina
  Reverb's CLAP-first/JUCE/SideQuest wrapper. Original sources untouched.
- 27 choices covering the full legacy family, RS-MET LP/HP/BP responses,
  bypass, and Chaotic Phase Locking.
- Product-local, caller-owned stereo state; deterministic independent seeds.
- 20 automatable, serialized parameters; six JSON starting presets;
  original artwork/rotary layout, a live scope, numeric editing and zoom.
  ADAA/clipper settings and seed are in the burger menu.
- Sandbox soft clipper with selectable Bypass / Off / ADAA 1 / ADAA 2.
  One-sample reported latency, aligned dry path. ADAA is for the output
  clipper and does not antialias all feedback nonlinearities.
- Independent cutoff/amplitude exponential attack/hold/decay followers with
  bipolar depth. Correct seconds units, stereo-peak linking, host-rate timing.
  See ENVELOPE_TIMING_FIX.md for the confirmed legacy unit mismatch and
  limits of the historical diagnosis.
- Arbitrary CLAP buffer sizes preserve every input sample and event timing.
  Reset reinitializes DSP, clip histories, smoothers and envelopes.
- Vendored-header compatibility overlay avoids modifying dependency checkouts.

## Validation

- Windows x64 Release: CLAP, VST3 wrapper, standalone built with MSVC 2022.
- CTest: both DSP suite and binary CLAP host suite pass.
- DSP: every mode tested at 22.05/44.1/48/96/192 kHz, frequency/resonance
  corners, chaos, deterministic reset and interleaved instance isolation.
- ADAA: Off/1/2, threshold/knee corners, repeated values, bounded finite
  output, and deterministic state.
- Envelope: measured exponential attack/decay constants, hold duration,
  reset and a sample-rate change halfway through hold.
- CLAP binary: descriptor identity, all 20 parameter ranges/defaults,
  latency, uneven host buffers, active-envelope buffer invariance, reset,
  and non-default filter state recall.
- Initial standalone shell inspected interactively. After Architect requested
  the original interface, its 30 embedded resources were recovered and its
  rotary/follower layout restored at 640 x 384. A 2x offscreen JUCE render
  verified the artwork, fonts, controls, branding and scope layout. Computer
  Use inspection was stopped by physical Escape and was not resumed.
  No DAW listening session or spectral alias benchmark is claimed.
- git diff --check passes.

## Remaining release limits

This is an initial revival, not bit-exact old-preset compatibility.
Human's bell-filter assumptions, Hard's ambiguous curve, Downsampled's
sample-and-hold interpretation and the RS-MET conditioning differences are
explicit in README/DSP sources. Legacy ADSR/MIDI modulation routing and old
JUCE XML preset import are not part of this checkpoint.

The initial template run passed Windows, macOS and Docker Linux builds;
the rolling Ubuntu runner hit a libjack/C++ ABI mismatch. The native Linux
runner is now pinned to Ubuntu 24.04 for revalidation. Updated interface
builds and AU require the new CI run on their platforms. Windows binaries are not
code-signed. Publication destination approved by Architect: elanhickler/flower-child-filter-clap.
The initial release includes tested Windows artifacts; other platforms depend on CI.

## Sources

- Original oldcode/se_framework/Modules/FlowerChildFilter, copied under reference.
- Original PreciseTimer.h envelope adapter, retained under reference.
- soemdsp-sandbox portable family and soft_clipper DSP; Flower Child/math
  closure also uses the existing Vision release-migration snapshot.
- Sabrina Reverb CLAP template and its pinned upstream submodules.
- soemdsp-sandbox observed HEAD: `585b5e178b6bc35e01987802b19837c0dd1357c8` (working-copy sources inspected).
- sabrina-reverb-clap observed HEAD: `8da83ea4378b0486fb78e80ad3cc5a78a42406eb` (working-copy sources inspected).

## Final release validation

Tag v0.1.0 / source 9d03ea9: Windows, universal macOS, native Ubuntu 24.04,
and Docker Ubuntu 20 builds passed. The first upload attempt expected an
existing release; a release entry was created and only the upload job retried.
Future tags use the template's fresh-release setting. The original panel and
burger-menu settings are included in all platform packages.

The upload retry published all six assets successfully, then the legacy
composite action's redundant tag rewrite was denied by GitHub. Future releases
no longer rewrite an existing tag. A separate verified-artifact publisher
checks all four platform build results and the exact tag/source SHA before
uploading; it reuses those tested artifacts and preserves the tag.

Release v0.1.0 is public with all three platform packages, full source archive,
MD5/SHA256 manifests. Verified-artifact publish run 47082173919 passed. The
release tag remains at 9d03ea9; subsequent main changes are release tooling/docs.

## 0.1.1: actual OpenGL waveform scope

The placeholder trace has been removed. A product-local 1D renderer ports the
m1el/woscope Gaussian segment beam, with time on X, left output amplitude on Y,
and no XY/Prettyscope feature set. The original Flower Child/RAPT filtered
zero-crossing trigger now locks complete waveform cycles. Capture consumes
full-rate samples and publishes through a bounded, nonblocking display queue.

Windows CLAP/VST3/standalone builds pass. All nine DSP/capture/queue cases
(13,826,035 assertions), the CLAP host suite, and actual OpenGL framebuffer
proof pass locally. The GPU proof verifies time-domain span, silence, lock,
1x/2x rendering and editor/context destruction/recreation. The preview is
composited from JUCE panel pixels and an actual GL framebuffer readback.
See WOSCOPE_PORT.md for implementation boundaries, source/license references,
and repeatable validation commands.
