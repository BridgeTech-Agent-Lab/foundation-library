# Component-behavior research notes

This document records research directions for modeling the behavior of real
analog circuits. Component names are not effect controls and do not guarantee
a desirable sound. The circuit topology, operating point, gain staging,
tolerances, and the component's location determine whether a behavior matters.
Potentiometer value, taper, wiring, and travel behavior are covered by the
[potentiometer and control-travel contract](potentiometer-control-contract.md)
and must be analyzed before a digital control curve is chosen.

## Carbon-composition resistor noise

All resistors contribute thermal noise. Carbon-composition resistors can also
contribute more excess or current-dependent noise than quieter modern resistor
types, particularly under higher voltage stress. That noise is not distortion
by itself, but a nonlinear overdrive or fuzz stage can amplify and reshape it.

Potential audible consequences include:

- a higher noise floor during sustained gain;
- a grainier or less sterile fuzz texture;
- unstable or hissy decay tails;
- noise being converted into additional harmonics by clipping; and
- different behavior when the resistor is in a bias, feedback, or high-gain
  signal path rather than a low-sensitivity location.

The likely impact is circuit-dependent. In a low-gain stage carrying a strong
signal, the resistor's noise may be masked. In a high-gain, compressed, gated,
or feedback-heavy stage, it may become part of the perceived quality of the
distortion. It should therefore be treated as a possible excitation of the
nonlinear circuit, not as a universal “vintage warmth” ingredient.

## Future investigation

When a Library effect needs this behavior, compare the same circuit model with
and without bounded resistor-noise and excess-noise terms. Test both:

1. isolated sweeps and null/A-B measurements for noise floor, harmonic
   structure, decay behavior, and clipping texture; and
2. complete musical stems and mixes, where masking and interaction may make a
   rough solo tone useful in context.

The model should expose measurable circuit behavior internally and keep the
effect's public controls focused on musical results. Do not add a “carbon
resistor” switch unless the circuit evidence and listening tests justify it.

The same method should guide future research into germanium devices, diode
curves, capacitor dielectrics, and other proposed “mojo” mechanisms.

