# Experimental Germanium OD contract

This module is a product-neutral Q23 port of BoarO's first behavioral
Germanium OD model. It is an experimental reference, not a component-level
claim about the Electro-Harmonix pedal.

The module processes left and right independently and owns no bypass state.
Products own bypass, routing, persistence, modulation, and parameter mapping.
The current model is tuned for the FM-1's approximately 44.1 kHz path and
must be measured in Laboratory before it is considered stable.

| ID | Name | Range | Default | Meaning |
|---:|---|---:|---:|---|
| 0 | `GAIN` | 0–127 | 0 | Input drive |
| 1 | `BIAS` | 0–127 | 64 | Positive/negative headroom asymmetry |
| 2 | `VOLTS` | 0–127 | 127 | Available headroom |

The model uses bounded asymmetric soft clipping and target-safe fixed-point
arithmetic. Its Q23 headroom spans approximately one-third through three
quarters of full-scale as `VOLTS` rises from 0 to 127. `GAIN` uses a squared
drive response so its low and middle range eases into the nonlinear stage
instead of reaching the output rail immediately. Consequently, the default
`GAIN=0,
VOLTS=127` setting preserves a normal full-range input until it is actually
overdriven; higher gain then supplies progressively stronger nonlinear drive.
It has no
allocation, no floating point, and no hidden state apart from its parameter
values.
