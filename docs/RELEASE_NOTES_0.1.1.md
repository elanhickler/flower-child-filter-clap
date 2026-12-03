> Historical pre-rename record. The builds described below do not validate the current renamed identity.

## Flower Child Filter 0.1.1

- Replaces the basic CPU trace with a custom, minimal OpenGL waveform renderer
  adapted from m1el/woscope's Gaussian beam shaders (MIT).
- Time runs left-to-right; amplitude is vertical. There is no XY vector mode
  or inherited Prettyscope feature set.
- Restores waveform locking from the filtered zero-crossing scanner used by
  the original Flower Child implementation.
- Reads full-rate left output, publishes bounded display snapshots, and drops
  display frames rather than blocking audio if the UI stalls.
- Recreates GL resources when the editor/context reopens.

The Windows renderer proof uses actual OpenGL framebuffer pixels and checks
waveform drawing, silence, 1x/2x output, lock acquisition and context recreation.
DSP/capture/queue/CLAP regressions accompany the change. No audio parameters or
preset IDs change. OpenGL 3.2 is required for the scope; no CPU trace is passed
off as the requested OpenGL renderer.

The other documented legacy revival limitations remain unchanged.
