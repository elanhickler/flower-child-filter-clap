# Product-local DSP

The complete legacy nonlinear family plus ten RS-MET ladder responses and
bypass live in `filter-bank.h`. Its component states are owned by each plugin
instance and stereo channel; there is no process-global handle pool.

`soft-clipper.h` vendors the sandbox soft-knee and ADAA1/ADAA2 antiderivatives.
Only the output clipper is antialiased by these modes. No sandbox runtime or
sibling checkout is required. The minimal math-header closure is vendored here.

`envelope-follower.h` accepts seconds and host rate explicitly; see
`../docs/ENVELOPE_TIMING_FIX.md`. Approximation/fidelity notes from the portable
ports remain in their headers. The original old-framework source is retained
under `../reference/flower-child/`.
