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
RATE uses a moderate reverse-audio-shaped control curve followed by integer
anchor interpolation on a logarithmic frequency curve. This keeps the middle
of the control near the Bad Stone's measured 1--2 Hz region and concentrates
the dramatic speed increase toward the clockwise end, as expected from the
original 1 MΩ reverse-audio RATE pot. The current calibration targets 0.20 Hz
at minimum, approximately 1.55 Hz at the middle anchor, and 17.00 Hz at
maximum. The 17.00 Hz upper bound is provisional until a cleaner maximum-rate
reference capture confirms it. These choices are an initial numerical model,
not a claim that the original pedal used the same digital structure.

## Calibration

The internal phase recombination amount is represented as a maintainer-only
`PHASE MIX` calibration value. It is separate from the public parameter list
and defaults to 64. It must not be presented as a normal player MIX control.

Manual SHIFT currently uses a linear fixed-point mapping. A provisional
piecewise remap was tested after the first Laboratory comparison, but it
advanced the middle and upper-middle phase positions into uneven high-feedback
resonances. It was removed until a matched phase-notch sweep can justify a
different taper. This deliberately keeps the public control predictable and
does not claim circuit-level equivalence.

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
samples without leaving the signed 24-bit range.

### Laboratory rate-validation pass

The first Laboratory implementation captures were recorded after the initial
logarithmic RATE mapping was adopted:

- `07-rad-bone-default-log.wav`: RATE 64, expected 1.88 Hz; measured 1.88 Hz
  fundamental with a stronger 3.76 Hz phaser-response component;
- `08-rad-bone-rate-min-log.wav`: RATE 0 in AUTO mode, expected 0.20 Hz;
  measured 0.197 Hz fundamental with a stronger 0.395 Hz response component;
- `09-rad-bone-rate-max-log.wav`: RATE 127, expected 17.00 Hz; measured
  16.99–17.01 Hz.

The captures are 96 kHz stereo WAVs of approximately 46 seconds each. None
contains digital clipping, and their RMS/peak levels remain closely matched
across the three RATE settings. The stronger second-harmonic response at the
default and minimum settings is consistent with the phaser's two-way spectral
response to the triangle sweep; it is not evidence of a sine LFO. These files
remain temporary analysis artifacts in `tmp/`; this document records the
measurements and filenames rather than storing the large WAVs in the Library
repository.

Those captures are now historical because the RATE-64 point measured 1.88 Hz,
while the Bad Stone noon-rate comparison measured approximately 1.54–1.55 Hz.
The Rad Bone capture was therefore approximately 22% faster at the matched
control position. The raw WAV files remain temporary analysis artifacts in
`tmp/` and are not stored in this repository.

### Laboratory rate-correction comparison

The controlled comparison used the same source material and fixed effect
settings:

- `18-bad-stone-middle-rate.wav`: 96 kHz mono, approximately 46.76 seconds;
  measured modulation approximately 1.54–1.55 Hz;
- `19-rad-bone-middle-rate.wav`: 96 kHz stereo, approximately 45.68 seconds;
  measured modulation approximately 1.88 Hz.

Neither capture clipped. The new anchor table moves Rad Bone RATE 64 toward
1.55 Hz while retaining the 0.20 Hz minimum and 17.00 Hz maximum. A fresh
hardware capture is required to accept the corrected mapping.

The controlled FEEDBACK sweep below uses RATE 64, SHIFT 64, AUTO mode, and
PHASE MIX 64 held constant; its rate setting predates this correction and must
be rechecked after the corrected build.

### Laboratory phase-notch comparison

The first manual SHIFT comparison used five Rad Bone positions and five
corresponding Bad Stone positions. Both devices produced clear phase-notch
movement, but the strongest tracked attenuation did not occupy the same
frequency region at every position. Rad Bone's output also fell substantially
across its SHIFT sweep while the Bad Stone's output rose, so the comparison is
not a pure notch-position measurement.

A subsequent full manual sweep at FEEDBACK 96 exposed uneven level changes in
the upper SHIFT range. The WAV remained well below digital clipping, while
energy moved between the fundamental and upper harmonics, identifying the
problem as feedback/resonance interaction rather than a raw output-gain step.
The provisional piecewise remap was therefore rejected and Manual SHIFT was
returned to the linear mapping. A matched sweep is still required before any
nonlinear taper is accepted.

### Laboratory feedback-validation pass

The feedback sweep was captured with the Rad Bone rate approximately matched
to the Bad Stone references:

- Rad Bone captures: `10-rad-bone-feedback-000.wav` through
  `14-rad-bone-feedback-127.wav`;
- Bad Stone references: `15-bad-stone-feedback-min.wav`,
  `17-bad-stone-feedback-middle.wav`, and `16-bad-stone-feedback-max.wav`.

Rad Bone feedback rose monotonically from `-20.27 dBFS` RMS and `-7.81 dBFS`
peak at 0 to `-14.47 dBFS` RMS and `-0.87 dBFS` peak at 127. No digital
clipping or runaway instability was observed. The Bad Stone maximum reference
was quieter at approximately `-18.60 dBFS` RMS and `-2.95 dBFS` peak.

The selected operating point is capture `13`, FEEDBACK `96`: it provides the
useful high-feedback character while retaining materially more headroom than
127. The public FEEDBACK control range is therefore `0–96`. FEEDBACK `127`
remains available only as a diagnostic extreme for host stress tests; it is not
part of the player-facing parameter contract. The raw WAV files remain
temporary analysis artifacts and are not stored in this repository.

The internal mapping continues to use the full implementation scale when it is
given a diagnostic value directly. In particular, the existing denominator of
`127` is retained so the public value `96` produces the same internal setting
and sound as capture `13`; changing that denominator would silently change the
calibrated operating point.

Before product integration, Laboratory must add repeatable measurements for
manual freeze, feedback stability, phase-notch motion, bounded output, and
string-machine chord material. The rate-sweep item is now covered by the
current implementation captures above.
