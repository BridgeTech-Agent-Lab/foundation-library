# String-string: future Library effects and product plan

The Elk is the current FM-1 string-machine implementation; `string-string` was
its earlier working name. The product draws from the character
and interface history of the Roland VP-330 (without its vocoder), Solina String
Ensemble, Roland RS-202, Logan String Melody, Korg Polyphonic Ensemble S,
Crumar Orchestrator, Eminent 310, and Freeman String Symphonizer.

The later Waldorf Streichfett will be used as a modern interface reference,
not as a circuit, sound, or effect clone. The first product target is the
string-machine voice and its period-appropriate modulation path: phaser,
flanger, and chorus/ensemble. Product controls and effect names remain subject
to research, listening tests, and available FM-1 resources.

## Library backlog

These are research and implementation candidates, not promises that every
effect will ship in the first product:

- [ ] Add a reusable stereo phaser, beginning with a neutral phase-stage model
  and a bounded modulation/feedback contract.
  - Reference behavior: Bad Stone/Small Stone-inspired phase movement.
  - Product-facing name and implementation identity should remain generic until
    the behavior is characterized.
- [ ] Add a reusable stereo flanger with bounded delay, modulation depth,
  feedback, mix, and safe phase behavior.
  - Reference behavior: BF-1-inspired metallic comb movement.
- [ ] Add a reusable stereo chorus/ensemble effect with multiple short,
  modulated delay voices and stable stereo spread.
  - Reference behavior: Mr Black Double Chorus-inspired width and the lush
    ensemble character associated with classic string machines.
- [x] Build and hardware-test a product-local Elkorus-inspired multi-voice
  ensemble prototype in The Elk, with three modulated delay lines, stereo
  placement, wet/dry smoothing, safe interpolation, and bounded wet gain.
- [ ] Promote the proven Ensemble behavior into a reusable Library contract
  only after its controls, resource cost, and artifact behavior are stable.
- [ ] Add mono/stereo fixtures for modulation depth, feedback bounds, phase
  continuity, bypass, lane isolation, and stereo correlation.
- [ ] Add repeatable WAV/spectrogram procedures for comparing slow modulation,
  stereo width, and audible artifacts on real FM-1 hardware.

The Library must own reusable DSP contracts and deterministic fixtures. A
product will own its page layout, presets, routing, and player-facing names.

## Proposed string-string work sequence

### 1. Research the reference family

- Start with the [Firmware Hub string-machine research](string-machine-firmware-hub-research.md)
  and refresh its catalog snapshot before release decisions.
- Build a comparison table for the eight historical instruments: section
  structure, register choices, envelope shape, ensemble behavior, stereo
  character, and interface affordances.
- Separate shared string-machine traits from details unique to one model.
- Use recordings, manuals, service information, and available hands-on
  evidence as references; do not promise circuit-level emulation.

### 2. Establish the sound contract

- Extract the shared musical traits from the research before choosing the
  product's oscillator, envelope, registration, and modulation architecture.
- Decide whether the first revision is a true multi-note string machine or a
  resource-bounded layered single-voice instrument with chord-friendly MIDI
  behavior.
- Define the string sections, register/octave choices, envelope behavior,
  detune, and ensemble width before adding effects.
- Keep the initial output trim conservative and preserve the Foundation output
  safety contract.
- Measure target CPU, RAM, flash, and polyphony/voice limits before committing
  to a dense voice architecture.

### 3. Build the Library effects independently

- Implement phaser, flanger, and chorus/ensemble as separate reusable modules.
- Keep all three compatible with the existing dual-lane `int32_t`/signed
  24-bit working-range contract.
- Add host fixtures before Laboratory integration.
- Validate bypass, gain neutrality, modulation bounds, reset/phase continuity,
  stereo behavior, and transition artifacts.

### 4. Validate in Laboratory

- Add the new effects one at a time to the Laboratory catalog.
- Capture scope, measurement, WAV, and spectrogram evidence at fixed input and
  output levels.
- Tune the effects for a convincing string-machine role rather than chasing a
  literal brand or circuit clone.
- Record safe defaults and document any settling or mode-transition behavior.

The Elk deliberately skipped a first-pass Laboratory promotion for its
Elkorus prototype so the product could reach hardware quickly. That is an
exception for this experiment, not a change to the normal Library → Laboratory
→ product workflow.

### 5. Bootstrap the product on Foundation

- Create the product from the hardened Foundation starter.
- Start with the main string voice and a small, readable interface modeled on
  the functional clarity of modern string-machine interfaces.
- Add a dedicated DEV page for calibration and a player-facing page for
  sections, registration, ensemble character, and output level.
- Keep presets and effect routing explicit; do not hide essential behavior in
  undocumented magic values.

The Elk bootstrap is complete through the first hardware candidate. Its
remaining work is refinement and release validation, not repository creation.

### 6. Presets and release validation

- Create presets representing useful string-machine roles: ensemble strings,
  orchestral strings, slow pad, bright registry, and a restrained solo layer.
- Validate headphones and USB output separately because the FM-1 speaker is
  mono and cannot demonstrate stereo ensemble behavior.
- Release only after repeatable host tests, hardware listening, stereo capture,
  resource measurements, and safe-output checks pass.

## Deliberate non-goals for the first revision

- No vocoder.
- No claim of exact circuit or trademarked-product emulation.
- No automatic commitment to the full Elkorus-style effect until the simpler
  modulation effects are useful and affordable on the FM-1.
- No permanent effect roster imposed on Laboratory; Laboratory remains the
  changing workbench used to refine Library effects.
