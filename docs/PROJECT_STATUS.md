# Flower Child Filter: current status

## Rename completed in source

Repository/folder: flower-child-filter-clap.
Product: Flower Child Filter.
Plugin ID: org.soundemote.flower-child-filter.
Internal namespace: soundemote::flower_child.
Settings/preset directory: FlowerChildFilter. Patch extension: .flowerchild.
CMake targets, resources, source filenames, package naming, tests, example
presets and documentation use the new identity. Parameter numeric IDs remain
unchanged. The plugin ID changed, so hosts will treat it as a separate plugin.

**The renamed source has not been compiled or run.** Architect has not granted
build permission. Automatic build/publish triggers have been removed, both
remote workflows remain disabled, and old binary releases are legacy drafts.
The previous project folder no longer exists. Generated pre-rename build
and package outputs were preserved in a separate legacy archive, outside
this repository, rather than reused. Git history and verbatim third-party source
references are preserved.

## Implemented before rename

- Full 27-choice filter family, 20 automatable parameters and JSON presets.
- ADAA 1/2 soft clipper, with settings in the burger menu.
- Corrected seconds-based cutoff/amplitude envelope followers.
- Minimal 1D OpenGL woscope beam and filtered zero-crossing waveform locking.
- Bounded, display-only audio-to-UI frame queue and editor/context cleanup.

Before the rename, Windows native GPU proof, DSP/capture/queue regressions,
CLAP host tests and all platform builds passed. Those results do not validate
the new product identity or filenames. Historical reports are marked as such.

## Remaining work

1. With explicit permission: configure/build the renamed project, then validate
   plugin discovery, metadata/IDs, state/preset handling, install/package paths,
   editor open/close/resize and the actual GPU scope. Do not publish before
   renamed builds are validated and publication is authorized.
2. Perform a real DAW/listening and longer-session check across the filter
   family, envelope automation, host rates and scope locking. The historical
   intermittent envelope failure was not independently reproduced in the old
   executable; a concrete units bug was fixed and timing regressions passed.
3. If full legacy feature parity is wanted: port the omitted ADSR/MIDI routing,
   oversampling, mono/stereo controls, adjustable parameter smoothing, and old
   XML preset import. These are not implemented by the current revival.
4. Prepare new branded binary packages/releases only after build permission.
   No old binary is being relabeled as a tested Flower Child Filter build.
