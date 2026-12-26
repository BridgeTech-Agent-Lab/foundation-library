# Potentiometer and control-travel contract

Status: adopted Foundation Library modeling contract.

A potentiometer in a reference circuit is part of the circuit's behavior. Its
value, taper, wiring, and electrical role determine how a control changes the
sound across its physical travel. A control must not be modeled as linear just
because its name is familiar or because a normalized digital parameter is
convenient.

## Required circuit analysis

For every potentiometer-controlled behavior, the analysis record must identify,
when available:

- nominal resistance or voltage range;
- taper, such as linear, audio/log, or reverse-audio/reverse-log;
- which terminals are used and whether the pot is a divider or rheostat;
- clockwise and counter-clockwise electrical endpoints;
- any series or parallel resistors that reshape the effective range;
- the circuit quantity being controlled, such as frequency, gain, feedback,
  bias, phase position, or mix; and
- the evidence source: schematic, service documentation, component marking,
  measured hardware, or a listening/recording comparison.

If the schematic leaves the taper unmarked, that uncertainty must be recorded.
The implementation may use a measured or documented behavior, but it must not
present an assumption as a confirmed component fact.

## Digital mapping requirements

When a product exposes the behavior digitally, the Library implementation must:

1. preserve the confirmed direction and useful endpoints;
2. preserve important measured reference points, such as a noon setting or a
   reference-device operating point;
3. model the control's travel distribution rather than defaulting to a linear
   map;
4. keep the mapping monotonic unless the source circuit is intentionally
   non-monotonic;
5. use bounded fixed-point arithmetic that is safe on the FM-1 target; and
6. document any difference between the physical control position and the
   public normalized parameter.

A digital curve may be an approximation of a physical taper. It must be named
as such—for example, “reverse-audio-shaped logarithmic mapping”—rather than
described as an exact recreation when the original pot or circuit is not fully
measured.

## Required validation

Effect tests and Laboratory captures should cover the endpoints, a midpoint,
and enough intermediate positions to show where the meaningful change occurs.
They should verify:

- direction and monotonicity;
- endpoint values and bounded output;
- the distribution of change across the control travel;
- default and reset behavior; and
- comparison against reference hardware when that hardware is available.

The acceptance record should retain the control settings and the analysis
summary. Large source recordings remain subject to the shared evidence and
retention policy; they are not committed merely because a potentiometer was
studied.

## Current example: Rad Bone RATE

The Bad Stone reference circuit identifies a `1 MΩ` RATE potentiometer. Its
reverse-audio behavior concentrates the dramatic speed increase toward the
clockwise end. Rad Bone therefore uses a bounded reverse-audio-shaped control
curve followed by logarithmic frequency anchors. Its validated `0.20 Hz`,
`1.88 Hz`, and `17.00 Hz` reference points are preserved while the control
travel is no longer treated as linear.

This example is a behavior model, not a claim that the Library reproduces the
reference pedal's component topology or exact electrical transfer function.
