# Foundation Library

Reusable, target-safe DSP effects for FM-1 instruments built on Foundation.

The Library is deliberately separate from Foundation. Foundation owns the
effect-management shell and product UI; this repository owns reusable audio
algorithms. Products explicitly select and pin the modules they use.

## Initial scope

The first modules are dual-lane fixed-point effects extracted from current
product prototypes: Bit Crusher from NRDLR, plus experimental Germanium OD and
Bass Balls-style twin-filter models from BoarO. Each effect receives left and
right lanes, even when the algorithm is mono-safe.
The product owns bypass, ordering, wet/dry routing, persistence, modulation,
and user-facing parameter mapping.

## Contract

- C99-compatible, allocation-free processing.
- Fixed-point `int32_t` audio samples with a signed 24-bit working range.
- Bounded block processing with no unbounded loops.
- Explicit reset and initialization callbacks.
- No display, MIDI, storage, or Foundation-platform dependencies.
- Product workflows pin an exact Library commit or release tag.

The general contract is defined in `include/foundation_library/effect.h`.
The shared mono/stereo boundary and lane declarations are defined in
`docs/dual-lane-contract.md`. The reusable host fixtures live in
`tests/effect_fixture.h` and cover bypass, level/gain response, parameter
changes, bounded output, reset, and stereo lane behavior.
The canonical Bit Crusher behavior is defined in
`docs/bitcrusher-contract.md`. The two BoarO-derived modules are explicitly
experimental and are defined in `docs/germanium-od-contract.md` and
`docs/bassballs-contract.md`.

## Status

Experimental. All modules require Laboratory validation before they are
treated as stable releases. No product should consume these modules merely
because a similarly named product effect exists.

