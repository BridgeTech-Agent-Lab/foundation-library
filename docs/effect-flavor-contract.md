# Effect flavor and lane contract

Foundation Library effects have two independent classifications:

1. **Flavor** describes the instrument and voicing assumptions.
2. **Lane topology** describes how the processor treats Left and Right audio.

Stereo capability does not make an effect a synth effect. A dual-lane module
can still be a guitar-lineage effect adapted for a stereo product.

## Three flavors

### Guitar

Guitar is the current default flavor for the catalog. These effects begin with
the assumptions and musical behavior of guitar pedals: drive, filtering,
modulation, and rhythmic or harmonic character. The current Bit Crusher,
Discontinued OD, Baseket Balls, Stereo Tremolo, and Killer Bee Filter are
classified as guitar-lineage effects for research and voicing purposes.

This classification does not require mono I/O. The FM-1 implementation may
process two independent lanes or a linked stereo pair even when the reference
pedal would normally be mono in and mono out.

### Bass guitar

Bass effects are not yet part of the designed catalog. They must be treated as
a separate voicing target, not as guitar effects with a lower cutoff.

The bass acceptance criterion is preservation of the player's “THUNDER”:
fundamental weight, transient punch, dynamic headroom, and phase-coherent low
end. Dry blend, frequency-selective crossover, input headroom, and voicing are
candidate tools; the design must be measured and auditioned before it is
called bass-oriented.

This is a design criterion, not a prohibition. Baseket Balls is an intentional
exception: it may trade some fundamental weight for a talking, resonant voice.
That trade is valid when it is musically expressive and controllable. The
Library must preserve the distinction between an accidental loss of thunder and
an intentional timbral transformation. Music is subjective; the contract
should describe the choice and test its boundaries, not declare one universal
correct sound.

The MIX contract and supporting research are documented in
[`mix-and-calibration-contract.md`](mix-and-calibration-contract.md).

### Synth

Synth effects assume generated or line-level material, deliberate stereo
movement, and broader modulation or timbral shaping than an instrument pedal
may require. They may be designed around a stereo signal from the start.

The product-local Elkorus-inspired model in The Elk is currently classified as
a synth effect. It can later be promoted into the Library if its API and test
fixtures become reusable beyond The Elk.

## Current status

| Effect | Flavor | Lane topology |
|---|---|---|
| Bit Crusher | Guitar lineage | Independent dual-lane |
| Discontinued OD | Guitar lineage | Independent dual-lane |
| Baseket Balls | Guitar lineage | Independent dual-lane |
| Stereo Tremolo | Guitar lineage | Linked stereo modulation |
| Killer Bee Filter | Guitar lineage | Independent dual-lane |
| Elkorus-inspired model | Synth | Product-local; classify its reusable contract separately |

The table is a research and voicing classification, not a permanent product
roster. Laboratory remains free to compare, tune, and replace effects.
