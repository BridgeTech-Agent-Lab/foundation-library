# Bit Crusher contract

Status: proposed canonical Foundation Library contract, revision 4.

This document is the behavioral source of truth for the Library Bit Crusher.
Product implementations, including NRDLR, adapt their UI and automation to
this contract. They do not redefine the DSP semantics to preserve a product's
old accidental behavior.

## Audio contract

The module processes two signed lanes:

- `int32_t` samples;
- signed 24-bit working range `-8388608..8388607`;
- left and right are processed independently;
- the sample-hold clock is shared, so both lanes update on the same frames;
- no cross-lane mixing, panning, or stereo widening occurs in the module.

The caller owns the audio buffer, block size, wet/dry chain position, and final
output routing.

## Stable parameters

The parameter IDs are part of the Library ABI and must not be reordered or
reused for different meanings.

| ID | Name | Range | Default | Meaning |
|---:|---|---:|---:|---|
| 0 | `BITS` | 1–24 | 8 | Quantization resolution in significant bits |
| 1 | `SAMPLE_HOLD` | 1–64 | 24 | Number of input frames represented by each held sample |
| 2 | `MIX` | 0–127 | 127 | Dry-to-crushed blend; 0 is fully dry, 127 fully crushed |
| 3 | `LEVEL` | 0–127 | 127 | Post-effect output level |

Products may present these controls differently. For example, a normalized
product control can map to `SAMPLE_HOLD`; the Library parameter remains the
explicit sample count.

## Processing semantics

For each refresh frame:

1. On the first frame and every `SAMPLE_HOLD` frames, quantize each input lane
   independently and store the two crushed samples.
2. Reuse the stored crushed samples for the remaining hold frames.
3. Blend dry and crushed samples using `MIX`.
4. Apply `LEVEL` to the blended result.
5. Saturate both outputs to the signed 24-bit working range.

Before quantization, the module tracks the larger absolute value of the two
input lanes. It applies the same bounded power-of-two input gain to both lanes
when the recent shared peak is below the working-range midpoint, then applies
the matching inverse gain after the mix and level stages. The gain attacks
immediately and releases gradually at approximately 1/64 of the remaining
range per frame. The maximum gain is 64x. This range staging keeps quiet input
signals audible at coarse bit settings without changing stereo balance or
raising normally full-scale signals.

Quantization is symmetric and deterministic: the positive and negative sides
use the same step size and do not introduce a lane-dependent bias.

The quantizer is zero-centered and mid-tread. Range staging makes the normal
product signal range available to the quantizer, but extremely small inputs
can still become zero at the coarsest settings. This is intentional; the
module does not inject a fixed output level or a DC offset to force activity.

`SAMPLE_HOLD = 1` means no sample-rate reduction. `BITS = 24` means the
quantizer is transparent apart from the sample-hold, mix, and level stages.

Parameter changes take effect at the next process-block boundary. The module
does not smooth parameters; products own smoothing or modulation policy.

## Lifecycle and bypass

The module must provide:

- initialization with the target sample rate;
- reset, clearing the held samples, hold counter, and adaptive range state;
- bounded processing with no allocation;
- a descriptor exposing the four parameters and state size.

Bypass is product-owned. A bypassed effect is not processed, and the product
decides whether entering bypass also calls reset. The module does not silently
change product state when bypassed.

## Target constraints

The implementation must use:

- no dynamic allocation;
- no floating point in the audio callback;
- no unbounded loops;
- no target-unsafe wide division or remainder;
- bounded, constant work per frame;
- fixed, reviewable state size.

The host tests must cover silence, impulse, constant input, signed positive and
negative values, parameter endpoints, stereo independence, hold timing, mix,
level, reset, saturation, and finite output.

## Product integration rule

NRDLR's current Bit Crusher is an integration reference only. Its existing
product controls may be mapped onto this contract, but the Library module is
the canonical behavior for all future products.

