# Minimal 1D OpenGL woscope port

Drawing is adapted directly from m1el/woscope's MIT-licensed vsLine/fsLine
shaders (original copies and revision in reference/woscope). Each adjacent
waveform pair becomes a quad. The fragment shader evaluates the integrated
Gaussian beam using the original error-function approximation; additive
blending supplies the soft green core/halo. Coordinates are physical pixels,
so the nonsquare panel and high-DPI scaling preserve the beam shape.

Time is X and left-channel output amplitude is Y. The component owns one GL
3.2 context, one shader, VAO and streaming VBO; resources are destroyed on
context close and recreated on reopen. Drawing runs only when a new scope
frame or size change arrives. There is no XY mode, palette system, blur stack,
shared renderer framework, inherited Prettyscope features, or CPU line fallback.
Unsupported OpenGL is reported rather than disguised as the requested renderer.

After the GPU beam proof passed, the filtered upward zero-crossing trigger
from Flower Child's RAPT rsScopeScreenScanner was extracted. Its BP_6_6 / 20 Hz
conditioning and crossing separation remain; the separation scales with host
rate. Complete single-cycle windows are resampled to 128 display points and
published at at most 60 frames/sec. The detector consumes every host sample;
the old 8 kHz point-decimation path is gone. Silence/DC/no stable trigger uses
a bounded 20 ms free-running window after a 200 ms trigger timeout.

Capture is display-only, reads the left output as the original Flower Child
did, uses fixed storage and no allocation/lock in the audio callback, and resets
on editor attachment, host reset and sample-rate changes. A new frame starts at
the left edge; no segment connects the previous right edge to the next left.

## Validation

- CPU tests: monotone time coordinates, finite/clamped geometry, filtered
  trigger stability at 22.05/44.1/48/96/192 kHz, bounded frame rate, silence,
  non-finite input and rate/reset recovery.
- flower-child-woscope-proof: actual compiled OpenGL shaders, framebuffer readback,
  a full-width time waveform, silence at 1x, rendered scope at 2x, waveform
  lock acquisition, and destruction/recreation of the editor and context.
  The temporary native test peer closes itself. It does not automate another
  app or capture the desktop. The preview combines a JUCE panel snapshot with
  those actual GL framebuffer pixels.
- Existing DSP and CLAP host regressions are retained.

Sources:
https://m1el.github.io/woscope-how/
https://github.com/m1el/woscope
https://github.com/RobinSchmidt/RS-MET/tree/master/Libraries/RobsJuceModules/rapt/Visualization/Misc

To repeat the native graphics proof on a machine with OpenGL 3.2:

```sh
cmake --build build --config Release --target flower-child-woscope-proof
build/tests/Release/flower-child-woscope-proof.exe build/woscope-proof.png
```

The audio-to-UI scope channel has seven usable frames. A full channel drops a
new display frame without overwriting unread data or waiting. The UI consumes
a bounded number per idle tick and sends the newest to the GL thread. The
small UI/GL snapshot lock is never entered by the audio callback.
