# Killer Bee-inspired filter contract

The Foundation Library Killer Bee filter is a product-neutral, Wasp-family-
inspired multimode filter. It is not a circuit clone or a promise of exact
Doepfer or Behringer behavior. Its nonlinear response is part of the fixed
filter model and is intentionally not exposed as a separate DRIVE control.

## Parameters

The module exposes four bounded parameters so an FM-1 product can present the
whole effect on K1-K4:

- `CUTOFF`: 0–127, mapped to a bounded audio-frequency range.
- `Q`: 0–127, increasing resonance while retaining a stability floor.
- `MODE`: 0 LOW, 1 BAND, 2 NOTCH, or 3 HIGH.
- `MIX`: 0–127 dry/wet balance.

The initial values are CUTOFF 64, Q 32, LOW mode, and MIX 127.

## Processing contract

- Audio is signed `int32_t` in the shared signed 24-bit working range.
- Left and right are independent lanes; the filter never cross-mixes them.
- Each lane has its own low-pass and band-pass state.
- `reset` clears both lanes and is deterministic.
- Output is clamped to the Library audio range.
- The implementation uses bounded fixed-point arithmetic and does not promise
  self-oscillation.
- MIX 0 is dry; MIX 127 is fully filtered.

The internal nonlinear stage is deliberately conservative. It supplies the
family resemblance that motivates the name while leaving more extreme
character work available for Laboratory and a future Killer Bee product.
