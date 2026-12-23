# Future test and analysis tooling

The current effect fixtures verify deterministic processing, bypass behavior,
bounded output, parameter response, reset behavior, and lane isolation. A
future layer should make audio analysis repeatable when an effect moves from
the Library into Laboratory or a product.

That work should provide:

- deterministic mono and stereo fixtures for sine, square, triangle, silence,
  impulse, and phase-offset signals;
- tolerance-based checks for peak, RMS, mean, peak-to-peak, clipping, and
  channel correlation;
- repeatable FM-1 capture procedures with fixed input level, frequency,
  duration, and effect settings; and
- tooling that summarizes WAV captures and pairs them with scope images or
  spectrograms.

This is intentionally future workbench tooling, not a requirement for
bit-for-bit golden audio or a claim that the FM-1 is a certified measurement
instrument.

The public names are product-neutral. The existing internal module identifiers
and header filenames remain stable for compatibility: `germanium_od` provides
Discontinued OD and `bassballs` provides Baseket Balls.
