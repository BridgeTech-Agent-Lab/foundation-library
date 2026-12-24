# Firmware Hub string-machine research

Snapshot captured for the `string-string` planning effort. The Firmware Hub
catalog reported `updated: 2026-12-24 00:35 UTC` at capture time. Install counts
are installs through the Hub, not total GitHub or manual installs.

The Hub's public catalog is the source for install counts and weekly movement;
its public aggregate-ratings endpoint supplies the Hub rating and vote count.
The Hub page may also show GitHub stars, which are recorded separately below
and must not be confused with the player rating.

## Direct string-machine matches

These entries explicitly describe themselves as a string machine or string
ensemble and are the closest competitive references for `string-string`.

| Firmware | Author | Version | Total installs | Installs this week | Hub rating | Votes | GitHub stars | Evidence |
|---|---|---:|---:|---:|---:|---:|---:|---|
| Shine On | zvenson | 3.5.2 | 358 | 17 | 4.8/5 | 20 | 9 | [Hub page](https://thefirmwarehub.com/firmware/shineon/) |
| ETHER | T-TAURI | 1.9 | 60 | 60 | 4.5/5 | 4 | 1 | [Hub page](https://thefirmwarehub.com/firmware/ether/) |
| MUCKE FM | Marc Van Nuffel | 0.8.35 | 1 | not reported | 3.4/5 | 5 | 1 | [Hub page](https://thefirmwarehub.com/firmware/muckefm/) |

### What the direct matches suggest

- Shine On is the strongest established direct competitor by installs and
  combines divide-down string sections, register choices, ensemble, phaser,
  tracks, and sequencing.
- ETHER is the closest interface/positioning comparison because it explicitly
  references the Waldorf Streichfett and currently shows unusually strong
  weekly momentum relative to its total installs.
- MUCKE FM is too new for install demand to mean much, but its lower rating
  demonstrates that a string-machine claim alone does not guarantee player
  approval.

## Adjacent string, ensemble, and tape-instrument references

These are not direct string-machine emulators, but they compete for similar
player interest or provide useful evidence about strings, ensemble behavior,
Mellotron-style instruments, or layered atmospheric voices.

| Firmware | Author | Version | Total installs | Installs this week | Hub rating | Votes | GitHub stars | Why it is relevant |
|---|---|---:|---:|---:|---:|---:|---:|---|
| FMEL-1 | Antonio Altea | 1.3 | 716 | 54 | 4.65/5 | 20 | 13 | Mellotron-style tape instruments including strings and choirs; [Hub page](https://thefirmwarehub.com/firmware/fmel/) |
| GuitChordi | Stoogs | 0.1.0-beta.1 | 139 | not reported | 5.0/5 | 5 | 4 | String/chord instrument with editable voicings; [Hub page](https://thefirmwarehub.com/firmware/guitchordi/) |
| mellodron | eduskii | 1.0.1 | 22 | 22 | 5.0/5 | 1 | 2 | Tape-inspired layered flute, strings, and choir instrument; [Hub page](https://thefirmwarehub.com/firmware/mellodron/) |
| FMTRON | Tower0f Silence | 1.9.53 | not reported | not reported | 5.0/5 | 1 | 0 | Mellotron-style tape ROMpler; [Hub page](https://thefirmwarehub.com/firmware/fmtron/) |
| BIG SCREEN CLASSICAL | Patrick Kellogg | 1.2.1 | 10 | not reported | not rated | 0 | 0 | Recorded strings among a broad classical instrument set; [Hub page](https://thefirmwarehub.com/firmware/bigscreenclassical/) |

## Interpretation for `string-string`

The direct category is small, but it is not empty: the strongest entries have
already converged on the same broad promise—layered string voices, register or
section control, ensemble width, and a modern performance interface. That
validates the product direction while leaving room for a more focused
instrument.

The most important competitive lesson is that the product should not be only
“another string machine.” It should have a clear reason to exist, such as:

- a particularly immediate section/register interface;
- convincing stereo ensemble movement through headphones and USB audio;
- a period-aware phaser/flanger/chorus path with restrained defaults;
- presets that make the instrument useful before the player understands the
  synthesis model; and
- a distinctive visual identity without claiming an exact clone.

The current numbers do not establish that a string-machine firmware is a high-
volume Hub category. They do show that the concept can earn attention when it
offers a complete instrument, recognizable character, and a polished workflow.
We should therefore optimize for identity and finish rather than feature count.

## Historical architecture and polyphony reference

This section records the architecture hypothesis for the eight historical
references selected for `string-string`.

### The qualified conclusion

All eight references use divide-down pitch generation in their principal
string/ensemble path, based on the available public documentation. That is the
correct shared historical foundation for the project, but it is too broad to
say that every section of every instrument is identical or that every note has
an independent modern synthesizer voice.

Divide-down architecture starts with a small bank of high-frequency master
oscillators, commonly one source per pitch class in the top octave. Divider
stages derive the lower octaves, and keying circuits gate the required notes.
This made full keyboard polyphony practical before affordable independent
polyphonic synthesizer voices existed.

| Reference | Divide-down evidence | Polyphony and important limitation |
|---|---|---|
| Roland VP-330 | Single master oscillator with divider-based string generation; the service/specification record identifies a top-octave divider chip. | 49-key string coverage. Its string/voice sections are not equivalent to 49 independently articulated modern voices; the vocoder and human-voice paths have separate paraphonic/shared processing. |
| Solina String Ensemble | Twelve discrete tone generators with octave divide-down. | Full 49-key polyphony, with shared oscillator character and global ensemble processing rather than independent per-note filtering. |
| Roland RS-202 | Sawtooth oscillators use frequency division like an electronic organ. | Full polyphony across a five-octave keyboard, but a single envelope shaper makes the instrument paraphonic in its main signal path. Per-note articulation is used to avoid unwanted retrigger behavior. |
| Logan String Melody | High-frequency square-wave generator, top-octave divider, and additional lower-octave divider stages. | Full polyphony for the four-octave string ranges, with a variable-gain amplifier for each key. The Bass/Perc section on the lower range is monophonic. |
| Korg Polyphonic Ensemble S / PE-2000 | Top-octave synthesizer and divider chips are identified in technical documentation; the instrument uses multiple source banks. | Full 48-note polyphony. It appears more independently articulated than the simplest Solina-style machines; exact per-note oscillator/envelope topology should be verified against the service schematic before implementation claims become contractual. |
| Crumar Orchestrator / Multiman-S | Top-octave generator and divider circuitry are identified in repair and parts documentation. | Full polyphony across the available keyboard, with model/revision-dependent reports of 49 or 61 keys. The bass section is range-limited and several sections share global or section-level processing. |
| Eminent 310 | Organ-derived system: top-octave frequencies are divided down into the required footages. | Full polyphony across its manuals/string system. It is an organ/string architecture with shared or section-level treatment, not a single 88-key modern polysynth voice bank. |
| Freeman String Symphonizer | Three master oscillator banks are distributed through divider sets. | Full 61-note polyphony. Its multiple oscillator banks provide unusually rich detuning and modulation compared with one-bank string machines. |

### What this does and does not prove

The public evidence supports these statements:

- No core string-machine reference in our list is shown to use a purely
  voice-allocated, one-complete-synth-voice-per-note architecture as its main
  string generator.
- The string paths of all eight use divide-down techniques, although the
  number of oscillator banks and the amount of per-key articulation differ.
- “Full polyphony” means all notes within the instrument's own keyboard/range
  can sound together. It does not mean an 88-note piano range, nor does it
  imply independent envelopes, filters, or effects for every note.
- Auxiliary sections can break the pattern: VP-330 vocoder/human-voice,
  Logan Bass/Perc, and Crumar bass/brass sections have different constraints.

Primary and technical references consulted:

- [Roland VP-330 specifications and service information](https://analogpolyphonic.com/roland-vp-330)
- [Roland RS-202 architecture summary](https://en.wikipedia.org/wiki/Roland_RS-202)
- [Logan String Melody technical summary](https://en.wikipedia.org/wiki/Logan_String_Melody)
- [Korg Polyphonic Ensemble S](https://www.vintagesynth.com/korg/polyphonic-ensemble-s)
- [Korg PE-2000 circuit overview](https://www.sounddoctorin.com/synthtec/korg/pe2000.htm)
- [Crumar Multiman-S / Orchestrator repair and divider notes](https://sounddoctorin.com/synthtec/crumar/multiman.htm)
- [Eminent 310 architecture](https://www.soundonsound.com/reviews/eminent-310-string-synthesizer)
- [Ken Freeman and the String Symphonizer](https://www.soundonsound.com/people/ken-freeman-birth-string-synthesis)
- [National Music Centre: Freeman String Symphonizer](https://nmc.emuseum.com/objects/357/freeman-string-symphonizer)

## FM-1 polyphony boundary

The FM-1's hardware keybed has 27 physical keys, while octave shifting and
external MIDI provide access to a much larger note range. The stock firmware's
voice count is firmware-dependent: M-VAVE's current product information
advertises up to 12 voices, while later V16 release notes describe 20 synthesis
voices shared across eight parts.

That stock voice count is not automatically the ceiling for custom firmware.
`fm1-base` supplies the platform, input, timing, and audio interfaces; the
product firmware owns its voice architecture. The Foundation starter/template
deliberately begins with one voice and last-note-wins behavior, so that is a
template choice rather than proof that the FM-1 can only sound one note.

For `string-string`, the practical contract should therefore be:

1. Do not promise 88 simultaneous independent voices before target measurement.
2. Implement a divide-down-style shared pitch bank where practical, because it
   matches the references and is much cheaper than 88 complete voices.
3. Define the supported MIDI/key range separately from the number of notes that
   may be held simultaneously.
4. Measure CPU deadline, RAM, audio stability, and note behavior at the chosen
   worst-case held-note count.

The FM-1 can receive an 88-note MIDI passage, but the current stock firmware
cannot render all 88 notes simultaneously. A custom divide-down-style product
may be able to accept and sound a much larger range, but the maximum useful
simultaneous note count remains an implementation and resource-budget result.

FM-1 references:

- [M-VAVE FM-1 product information](https://www.m-vave.com/product?id=fm-1)
- [M-VAVE FM-1 V16 release notes](https://forum.m-vave.com/topic/23)
- [`fm1-base` starter voice implementation](https://github.com/charlesvestal/fm1-base/blob/main/template/app.c)

## Reproduction notes

The catalog and aggregate ratings should be rechecked before product release.
For future comparisons, record:

1. catalog timestamp;
2. firmware ID and version;
3. total installs and `installs7` when present;
4. Hub rating and vote count;
5. GitHub stars separately; and
6. the inclusion category: direct match or adjacent reference.

Sources:

- [Firmware Hub catalog](https://thefirmwarehub.com/catalog.json)
- [Firmware Hub knowledge base](https://thefirmwarehub.com/kb/)
- [Firmware Hub home/catalog explanation](https://thefirmwarehub.com/)
