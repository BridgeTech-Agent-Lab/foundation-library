# Foundation Library dual-lane contract

Every Foundation Library effect is a two-lane processor. The caller supplies
separate signed 24-bit working-range buffers for `left` and `right`, together
with one frame count:

```c
void process(void *state, int32_t *left, int32_t *right, uint32_t frames);
```

This is the common boundary for both mono and stereo products:

- a mono product may copy one source into both lanes;
- a stereo product may supply independent left and right signals;
- the effect must write exactly `frames` samples to each lane;
- the effect must keep every output in `-8388608..8388607`;
- the effect must not allocate, change buffer ownership, or require an
  interleaved buffer;
- the product owns bypass, ordering, wet/dry routing, persistence, parameter
  smoothing, and modulation policy.

## Lane contracts

The descriptor declares how the effect relates the lanes:

### `FOUNDATION_LIBRARY_LANES_NO_CROSS_MIX`

The effect does not mix audio from one lane into the other lane's output.
Per-lane state is allowed. Shared timing or control state is also allowed when
the effect contract says so; for example, Bit Crusher shares its sample-hold
clock and adaptive range gain while quantizing the two lanes separately.

This is the contract used by Bit Crusher, Discontinued OD, and Baseket Balls.

### `FOUNDATION_LIBRARY_LANES_LINKED`

Reserved for effects that intentionally relate the audio lanes, such as a
linked compressor, stereo widener, or cross-feed processor. Such an effect
must document its cross-lane behavior and receive a dedicated fixture before
being added to the catalog.

## Shared fixture contract

Every catalog effect is checked with the common host fixtures for:

- bypass passthrough at the product boundary;
- gain or level response;
- parameter change between process blocks (the modulation boundary);
- bounded output and reset behavior;
- no-cross-mix stereo behavior when its descriptor declares it.

The fixtures test DSP behavior, not product UI. Product-specific bypass,
parameter mapping, modulation sources, and effect-chain ordering remain in the
product repositories.
