# Test and analysis tooling

The shared host fixtures verify deterministic processing, bypass behavior,
bounded output, parameter response, reset behavior, and lane isolation. They
also provide deterministic test signals and integer audio measurements so an
effect can be compared repeatably as it moves from the Library into
Laboratory or a product.

The fixture layer provides:

- deterministic stereo fixtures for sine, square, triangle, silence, impulse,
  and independently phase-offset signals;
- integer measurements for peak, RMS, mean, peak-to-peak, and rail clipping;
- a normalized Q15 channel-correlation score for comparing stereo behavior;
- shared assertions for bypass, bounds, change response, and lane isolation;

The remaining workbench layer should add:

- repeatable FM-1 capture procedures with fixed input level, frequency,
  duration, and effect settings; and
- tooling that summarizes WAV captures and pairs them with scope images or
  spectrograms.

The FM-1 capture and WAV/spectrogram summary workflow remains future workbench
tooling. The current fixture layer is not a requirement for bit-for-bit golden
audio and does not claim that the FM-1 is a certified measurement instrument.

The public names are product-neutral. The existing internal module identifiers
and header filenames remain stable for compatibility: `germanium_od` provides
Discontinued OD and `bassballs` provides Baseket Balls.
