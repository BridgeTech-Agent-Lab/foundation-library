# MIX and calibration contract

Status: first shared contract pass.

## Public MIX

When an effect exposes a public `MIX` parameter, it is normalized to the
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
Bee Filter. Discontinued OD and Baseket Balls currently have no public MIX
parameter; they are treated as full-wet processors at their effect boundary.
Adding a public MIX control to either module is a separate compatibility and
sound-design decision because it changes product parameter mappings.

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

The Library should expose calibration metadata separately from public player
parameters when this is implemented. The product must be able to enumerate
the DEV controls without changing the stable public parameter IDs.

## Required tests before implementation

Before adding a trimpot to an effect, the host fixture should demonstrate:

1. public MIX endpoint behavior;
2. bounded output at every calibration endpoint;
3. deterministic reset to the compiled calibration defaults;
4. no change to the public parameter count or ordering; and
5. no cross-lane leakage unless the effect declares the linked-lane contract.
