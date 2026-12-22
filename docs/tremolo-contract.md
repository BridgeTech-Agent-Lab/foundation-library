# Stereo Tremolo contract

Stereo Tremolo is the first Foundation Library effect that intentionally uses
the linked-lane contract. It processes Left and Right independently, but the
two VCA gains are related by a shared triangle modulation phase.

## Parameters

- `RATE` is normalized 0--127 and maps linearly from 1 Hz to 20 Hz.
- `DEPTH` is normalized 0--127. Zero leaves the modulated signal unchanged;
  127 allows the VCA gain to reach zero.
- `MIX` is normalized 0--127. Zero is dry and 127 is fully modulated.
- `MODE` is `MONO` (0) or `STEREO` (1).

## Lane behavior

In MONO mode both lanes use the same triangle phase. In STEREO mode Right uses
the phase opposite Left, so one lane rises while the other falls. The module
does not copy audio between lanes and does not create stereo separation from a
mono input by itself.

Changing MODE crossfades the Right lane's mono/stereo modulation relationship
over approximately 10 ms. This prevents a mode change from producing an
instantaneous VCA step while preserving the exact MONO and STEREO behavior
after the transition completes.

The implementation uses a paired phase relationship rather than independent
free-running clocks, so the stereo relationship remains exact at every sample.
The triangle is unipolar for VCA control and has a linear rise/fall without the
lingering null behavior of a sine LFO.

## Runtime contract

- The effect is allocation-free and bounded per sample.
- State is fixed-size and reset returns the modulation phase to zero.
- Output is clamped to the signed 24-bit Library working range.
- Product bypass is outside the module and must not mutate effect state.
- The descriptor declares `FOUNDATION_LIBRARY_LANES_LINKED`.
