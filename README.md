# Foundation Library

Reusable, target-safe DSP effects for FM-1 instruments built on Foundation.

The Library is deliberately separate from Foundation. Foundation owns the
effect-management shell and product UI; this repository owns reusable audio
algorithms. Products explicitly select and pin the modules they use.

## Initial scope

The first module is a dual-lane fixed-point Bit Crusher extracted from NRDLR.
Each effect receives left and right lanes, even when the algorithm is mono-safe.
The product owns bypass, ordering, wet/dry routing, persistence, modulation,
and user-facing parameter mapping.

## Contract

- C99-compatible, allocation-free processing.
- Fixed-point `int32_t` audio samples with a signed 24-bit working range.
- Bounded block processing with no unbounded loops.
- Explicit reset and initialization callbacks.
- No display, MIDI, storage, or Foundation-platform dependencies.
- Product workflows pin an exact Library commit or release tag.

The contract is defined in `include/foundation_library/effect.h`.

## Status

Experimental. The Bit Crusher is the first reference implementation; its
musical defaults and target resource costs still need validation in the
Laboratory before the module is treated as a stable release.

