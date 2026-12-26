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

## Evidence capture and retention

This is the shared evidence policy for Foundation Library effect testing,
Laboratory calibration, and comparisons between FM-1 products, reference
hardware, and other synthesizers.

- Keep long performance recordings in the temporary analysis workspace while
  they are actively needed. Do not commit large WAV, AIFF, or FLAC sessions to
  a normal source repository by default.
- Prefer a short, repeatable excerpt for a test fixture. Record its source
  time range and why it represents the behavior under test; a loudest or most
  dramatic moment is not automatically the best comparison window.
- Every retained comparison must identify the source and signal path, device
  or effect, relevant control settings, sample rate, bit depth, channel count,
  duration, recording/output level, normalization status, and SHA-256 checksum.
- Capture reference and implementation signals with the same source replay and
  recording conditions whenever possible. Do not normalize the original
  capture. Level-matched, converted, plotted, or otherwise processed files
  must be marked as derived artifacts.
- Treat temporary directories as working space, not durable evidence. When a
  source or derived file is superseded and no longer supports an open
  decision, delete it or move it to the workspace's explicitly designated
  archive (such as `tmp/old/`). Never silently overwrite the original capture.
- If a large recording has lasting research value, keep it outside the normal
  code tree or in a product/library-specific evidence archive with a manifest
  and checksum. The repository should retain the contract, settings, excerpt
  boundaries, and analysis summary rather than an unjustified full session.

The evidence must be sufficient to reproduce the acceptance decision without
requiring the full performance session. Retention is justified by that role,
not by the file merely existing.

The current MIX and maintainer-calibration contract is documented in
[`mix-and-calibration-contract.md`](mix-and-calibration-contract.md).

The public names are product-neutral. The existing internal module identifiers
and header filenames remain stable for compatibility: `germanium_od` provides
Discontinued OD and `bassballs` provides Baseket Balls.

## Future sound-model roadmap

- Complete the full-wet migration tests and move legacy MIX fields into the
  separate maintainer-facing trimpot metadata.
- Integrate the approved `FX CAL` product page wherever an effect exposes
  calibration metadata. The Library provides the metadata and volatile reset
  behavior; products own the page rendering and button gestures.
- Research period-component behavior before modeling it: germanium transistor
  gain, leakage, and temperature response; germanium diode forward voltage;
  carbon-composition resistor excess noise; and the dielectric, loss, and
  voltage-dependent behavior of PP, PET, PPS, PEN, and PTFE film capacitors.
  The claim that film-capacitor choice is critical to filter behavior remains
  an evidence question, not a settled contract.
