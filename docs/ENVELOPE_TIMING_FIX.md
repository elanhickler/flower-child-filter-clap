# Envelope follower timing repair

The old FlowerChildFilterModule exposes CutoffEnvAttack/Hold/Decay and
AmpEnvAttack/Hold/Decay as 0.001..10 second controls. Its adapter in
`reference/flower-child/PreciseTimer.h` forwards each value directly to
`rsSlewRateLimiterWithHold` (attack, hold, release setters).

RS-MET documents attack/release in **milliseconds** and calculates hold samples
as `0.001 * holdTime * sampleRate`. This makes the adapter's requested times
1000 times too short. The neighboring EnvelopeFollower2 adapter explicitly
multiplies seconds by 1000, corroborating the intended unit conversion.

Upstream reference:
https://github.com/RobinSchmidt/RS-MET/blob/master/Libraries/RobsJuceModules/rapt/Analysis/SlewRateLimiter.h

This is a confirmed unit mismatch in the available source. The historical
intermittent symptom was not reproduced in an executable legacy plugin;
this report does not claim the mismatch explains every occurrence.

The revived plugin removes that adapter. Its follower accepts seconds, retains
hold elapsed time in seconds, and is called exactly once per host sample.
It receives the current host sample rate explicitly, independent of selected
filter and soft-clip AA. Attack/decay retain exponential AR time-constant
semantics: one time constant reaches 1-1/e on attack and 1/e on decay.
A host reset/activation clears envelope state. Preset parameter updates and
sample-rate changes cannot leave cached step sizes or stale hold-sample counts.

The detector rectifies the larger absolute stereo channel, clamped to 0..1;
the old raw signed/mid signal could respond differently or cancel stereo input.
No original repository files were changed.

Regression tests measure attack/hold/decay at 22.05, 44.1, 48, 96 and 192 kHz,
change rate halfway through hold, and verify reset. CLAP tests compare audio
across arbitrary host block splits and state round trips.
