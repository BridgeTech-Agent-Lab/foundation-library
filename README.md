# Foundation Library

Foundation Library is the shared effects library for FM-1 instruments.

It gives products one reusable home for effects that can be tested in
Laboratory and then used by any FM-1 synth that needs them.

## Current effects

- **Bit Crusher** — reduces bit depth and sample rate.
- **Discontinued OD** — adds light-to-medium overdrive.
- **Baseket Balls** — adds an envelope-driven twin-filter sound.
- **Stereo Tremolo** — modulates Left and Right with linked triangle VCAs.
- **Killer Bee Filter** — a Wasp-family-inspired nonlinear multimode filter.
- **Rad Bone** — a six-stage Bad Stone-inspired phaser prototype available in
  Laboratory for implementation validation before product integration.

These are audio modules, not standalone firmware or plug-ins. Each product
chooses which effects to include and how to present them to the player.

## Mono and stereo

Every effect supports separate left and right audio lanes. Mono products can
send the same signal to both lanes, while stereo products can send different
signals. The current effects preserve the separation between the two lanes.

## Audio precision

Inside the effects, audio uses an `int32_t` container with a signed 24-bit
working range. This is internal DSP precision; it does not mean that the
FM-1's physical or USB output is always 24-bit. The platform may use 16-bit or
24-bit audio at its hardware and USB boundaries.

## For firmware creators

Products pin the Library version they use. The Library owns each effect's core
audio behavior and parameter definitions. The product owns its controls,
bypass, routing, modulation, presets, and user interface.

Laboratory is used to validate new or revised effects before they are promoted
to products. Its effect roster is intentionally changeable; it is a
development workbench, not a permanent effects product.

For technical details, see the [dual-lane contract](docs/dual-lane-contract.md),
the [effect flavor contract](docs/effect-flavor-contract.md), the [test and
analysis fixtures](docs/future-test-and-analysis.md), the
[component-behavior research notes](docs/component-behavior-research.md), and
the [potentiometer and control-travel contract](docs/potentiometer-control-contract.md),
the individual
[effect contracts](docs/), including the [Killer Bee filter
contract](docs/killer-bee-filter-contract.md). The future phaser,
flanger, and chorus/ensemble roadmap for the `string-string` instrument is in
[string-string future effects](docs/string-string-future-effects.md). These
test tools and future candidates are separate from the runtime effect contract.
The current Rad Bone prototype contract and capture evidence are in
[rad-bone-contract.md](docs/rad-bone-contract.md).

## Credits and license

Foundation Library was created by Haze Anderson with OpenAI Codex assistance
under BridgeTech Dynamics. It is licensed under [MPL-2.0](LICENSE).

The FM-1 platform is based on the open-source
[fm1-base project](https://github.com/charlesvestal/fm1-base), created and
maintained by Charles Vestal. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)
for upstream notices.
