# Rad Bone contract

Rad Bone is the working name for Foundation Library's clean-room,
Bad Stone-inspired phaser prototype. It is a behavioral model, not a copy of
the reference pedal's schematic, firmware, or artwork.

## First prototype

The first reusable pass is a mono-in/mono-out six-stage fixed-point phaser:

- `RATE`: bounded logarithmic mapping from approximately 0.20 Hz to a
  provisional 17.00 Hz maximum;
- `FEEDBACK`: bounded regeneration below unity, with output headroom reserved
  for the resonant setting;
- `SHIFT`: stationary phase position in Manual mode;
- `MODE`: Auto or Manual;
- internal dry/phase-shifted recombination to form the notches; and
- no player-facing MIX control.

The module processes two independent lanes through the common Library API, but
does not cross-mix them. This allows Laboratory to test stereo routing later
without changing the first mono behavioral model.

The implementation uses six bounded first-order all-pass stages, a fixed-point
triangle LFO, bounded regeneration, and a small deterministic stage mismatch.
RATE uses integer anchor interpolation on a logarithmic curve so the middle of
the control is near the Bad Stone's measured 1--2 Hz region rather than near
the maximum speed. The 17.00 Hz upper bound is provisional until a cleaner
maximum-rate reference capture confirms it. These choices are an initial
numerical model, not a claim that the original pedal used the same digital
structure.

## Calibration

The internal phase recombination amount is represented as a maintainer-only
`PHASE MIX` calibration value. It is separate from the public parameter list
and defaults to 64. It must not be presented as a normal player MIX control.

The first prototype keeps calibration volatile and resets it to its compiled
default. Persistence and product UI integration are deliberately deferred
until the model has been measured in Laboratory.

## Capture evidence

The local bench recordings used to define the first behavior pass are
reference-pedal captures: Foundation drove a real Bad Stone, producing the
`01`–`10` recordings in the workspace `tmp/` directory. They are evidence
about the reference pedal, not output from the Rad Bone implementation. The
raw files remain untouched. Level-matched comparison copies are generated
under `tmp/rad-bone-level-matched/` with the bypass-reference RMS as their
common target; they are analysis artifacts, not release assets.

The captures establish these useful acceptance observations:

- no digital clipping was present in any capture;
- maximum feedback produced the highest peak and strongest high-frequency
  emphasis, while retaining measurable digital headroom;
- Manual Shift moved the spectral center substantially across its range; and
- raw RMS must not be used as a direct product-gain target because the pedal
  and recording path levels are not matched captures.

The level-matched analysis also provides repeatable reference-pedal evidence
for the control directions: the maximum-feedback capture reached the highest
matched peak at approximately `-7.44 dBFS`, the manual-shift sweep moved its
measured spectral centroid across approximately `493–1322 Hz`, and the
auto-rate sweep moved it across approximately `541–1492 Hz`. All ten captures
were 96 kHz mono WAVs with zero clipped samples. These are recording-path
observations, not claims that the reference pedal uses the same digital
structure.

The host contract now additionally checks the dry and full phase-recombination
endpoints and runs the maximum-rate, maximum-feedback setting for 96,000
samples without leaving the signed 24-bit range. Laboratory still needs a
separate implementation capture and calibration pass against these reference
recordings before Rad Bone is promoted into The Elk.

Before product integration, Laboratory must add repeatable measurements for
rate sweep, manual freeze, feedback stability, phase-notch motion, bounded
output, and string-machine chord material.
