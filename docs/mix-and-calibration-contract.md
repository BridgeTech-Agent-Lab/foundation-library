# MIX and calibration contract

Status: first shared contract pass.

## Public MIX

The current implementation exposes `MIX` on several effects, but the approved
product direction is to migrate those controls out of the player-facing
parameter list and into internal calibration trimpots. Until that migration is
implemented, the existing parameter IDs remain unchanged for snapshot
compatibility.

When an effect exposes a `MIX` parameter or trimpot, it is normalized to the
Foundation Library range `0..127`:

- `0` (`FOUNDATION_LIBRARY_MIX_DRY`) is fully dry/bypassed at the effect
  boundary.
- `127` (`FOUNDATION_LIBRARY_MIX_FULL`) is fully wet: the output contains the
  effect path and no hidden dry tap.
- the default is `127` unless an effect contract explicitly documents another
  choice.

`MIX` is a routing blend, not a post-effect volume control. A separate `LEVEL`
or product-level output trim must own gain changes. Products own bypass and
may bypass an effect without mutating its state.

### Approved trimpot direction

Bit Crusher, Stereo Tremolo, Killer Bee Filter, Discontinued OD, and Baseket Balls retain
their internal MIX behavior as maintainer-only trimpots, initialized to full
wet. Their MIX controls are not presented as player controls. Discontinued OD
does not claim that its hardware reference has a MIX control; its internal
trimpot exists to give products a consistent calibration path without changing
the default full-wet behavior. Baseket Balls also exposes a MIX trimpot; its
compiled default remains full wet.

The trimpots are presented on a dedicated `FX CAL` page. The approved default
product integration is:

- `SEL` enters `FX CAL` from a normal FX page when the selected effect has
  calibration parameters;
- `SEL` advances through the selected effect's calibration pages;
- `FX` returns to that effect's normal FX page;
- `HOME` exits the FX family from either view;
- effects without calibration parameters leave `SEL` inactive on their normal
  FX page.

The default first-page layout is:

```text
FX CAL                 1 / 1   HOME EXIT
Effect Name

CONTROL TRIMPOT
127                    unit

SEL: NEXT CALIBRATE
FX: NORMAL FX PAGE
```

The page must remove redundant explanatory text such as `TRIMPOT INTERNAL`.
The selected calibration control name is suffixed with `TRIMPOT`, and the
page indicator remains present for consistency even when there is only one
calibration page. This is the default for new products; existing products may
adopt it during their next planned UI iteration.

### Bass-effect research note

For bass-oriented distortion, compression, and filter effects, a dry blend is
often a preservation control rather than merely an intensity control. The dry
path retains fundamental and transient information that a nonlinear or
frequency-selective wet path may remove. In that sense, reducing `MIX` can
make the *effect* less dominant while making the instrument more usable.

This is a strong design principle, not a universal claim that every bass
version differs from its guitar counterpart only by MIX. Manufacturer
documentation also shows other common changes: wet/dry frequency shaping,
crossovers, input pads, EQ, headroom, and bass-specific voicing. The Library
must therefore test both the wet path and the preserved dry path rather than
assuming that MIX alone solves bass translation.

The player-facing symptom is often described more plainly: “it takes away the
THUNDER.” Treat that as a real acceptance criterion. It may indicate loss of
the fundamental, transient punch, dynamic headroom, or phase-coherent low end,
not merely a lower frequency-response curve. A bass-oriented effect should
therefore be evaluated with low-frequency level, transient peak, and dry/wet
phase checks alongside listening tests. The goal is to preserve the weight and
authority of the instrument while adding the effect's character.

Useful references:

- [Radial Bassbone OD manual](https://www.radialeng.com/wp-content/uploads/2018/04/BassboneOD-UserGuide.pdf), which describes MIX as a way to retain dry fundamentals when an effect reduces bass content.
- [Electro-Harmonix Deluxe Bass Big Muff manual](https://www.ehx.com/wp-content/uploads/2020/10/deluxe-bass-big-muff-pi-manual.pdf), which documents Blend as the mix between effect and dry signals and separately describes bass-oriented tone shaping.
- [BOSS effects-chain guidance](https://articles.boss.info/order-of-operation-a-guide-to-bass-effects-signal-chain/), which describes blend as a way to preserve low end and punch and notes frequency-selective dry/wet shaping.

The current explicit-MIX modules are Bit Crusher, Stereo Tremolo, and Killer
Bee Filter. Discontinued OD and Baseket Balls have no public MIX parameter;
both expose an internal MIX trimpot for product calibration and remain
full-wet processors by default at their effect boundary. The Elkorus-inspired
model is the current exception: it does not expose an FX CAL page because its
multi-line level architecture is product-specific. Adding a public MIX
control is not part of the approved direction because it would weaken the
full-wet player contract.

## Hardware-source MIX audit

The FM-1 Library policy is intentionally simpler than the hardware landscape:
our effects are full-wet at the Library boundary unless a future contract
explicitly says otherwise. That is a design choice, not a claim that the
reference hardware never offers blending.

| Library effect | Hardware reference | MIX/BLEND finding |
|---|---|---|
| Bit Crusher | Red Panda Bitcrusher | Has an explicit Wet/Dry Mix control. |
| Discontinued OD | Electro-Harmonix Germanium OD | No MIX control; Gain, Bias, and Volts are the documented controls, with true bypass. |
| Baseket Balls | Electro-Harmonix Bassballs | No global MIX control; Response and distortion are the documented effect controls, with true bypass. The Library MIX is an internal calibration trimpot. |
| Killer Bee Filter | Doepfer A-124 Wasp Filter | Has a `Mix`, but it crossfades LP/HP content to form LP, notch, and HP; it is not a dry/wet blend. |
| Stereo Tremolo | Seymour Duncan Shape Shifter, as a stereo tremolo reference | DEPTH explicitly blends dry and wet tremolo. This is a reference point, not a claim that our simple tremolo is a clone. |
| Elkorus-inspired model | Synthoma élkorus v3 | No single global MIX is documented; the three delay lines have separate level, EQ, and pan controls, plus input gain. |

This audit exposes one implementation decision to revisit: the Library's
Killer Bee `MIX` currently means dry/wet, while the Doepfer reference uses
`Mix` for LP/HP mode balance and our module already has a separate `MODE`.
Until that decision is made, products must treat the Library parameter map as
the FM-1 contract rather than implying circuit-control equivalence.

Every new effect with a public MIX control must expose the same endpoint
metadata and receive a fixture for both endpoints. `MIX=127` must be tested
against the module's wet path, not merely against a changed-output heuristic.

## Maintainer calibration parameters

Some models need internal calibration values that should not be presented as
player controls. These are proposed as *trimpots*:

- named and bounded fixed-point parameters owned by the effect model;
- compiled, documented defaults that reproduce the validated reference sound;
- visible only on a product's DEV/effect-development page;
- absent from the normal player-facing parameter list and MIDI map;
- never used as an excuse to hide an unsafe output gain or clipping problem.

The first implementation should keep trimpots volatile and reset them to
compiled defaults on boot or effect reset. Persistence is intentionally not
part of this first contract. If a calibration is proven valuable, a later
revision can add versioned persistence with migration and an explicit factory
reset path.

The Library now exposes calibration metadata separately from public player
parameters through `FoundationLibraryCalibrationDescriptor`. A product can
enumerate DEV controls without changing the stable public parameter IDs. The
player-facing migration remains a product integration step: existing public
descriptors are retained for snapshot compatibility until each product stops
rendering the legacy MIX entry.

## Required tests before implementation

Before adding or exposing a trimpot to an effect, the host fixture should
demonstrate:

1. public MIX endpoint behavior;
2. bounded output at every calibration endpoint;
3. deterministic reset to the compiled calibration defaults;
4. no change to the public parameter count or ordering; and
5. no cross-lane leakage unless the effect declares the linked-lane contract.
