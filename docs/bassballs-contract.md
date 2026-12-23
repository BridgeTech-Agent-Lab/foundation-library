# Experimental Baseket Balls contract

This module is a product-neutral Q23 port of BoarO's first Baseket Balls-style
behavioral model. It is intentionally not presented as a circuit-accurate
model of the Electro-Harmonix pedal; Laboratory measurements and reference
recordings are required before promotion.

The module processes two independent lanes. Each lane has its own envelope
follower and two filter state paths, while both lanes share the declared
parameters. Products own bypass, routing, persistence, modulation, and UI.

| ID | Name | Range | Default | Meaning |
|---:|---|---:|---:|---|
| 0 | `RESPONSE` | 0–127 | 75 | Envelope-driven sweep range |
| 1 | `DIST` | 0–1 | 1 | Input harmonic enrichment switch |

The current model uses two dynamically swept filter paths and a bounded
envelope follower. It is tuned for the FM-1's approximately 44.1 kHz path,
uses target-safe fixed-point arithmetic, and must be validated in Laboratory.
