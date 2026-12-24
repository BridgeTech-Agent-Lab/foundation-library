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
