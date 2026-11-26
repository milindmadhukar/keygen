# Keygen rev 1

The rev 1 board as ordered from JLCPCB on 2026-11-14 (W2026111414014404) and as built, kept here
until the rev 2 boards replace it. Rev 1 feeds the LEDs from a TPS61023 boost (U102 / U202,
SOT-563); rev 2 replaces it with a MOSFET switch and a TPS613222A boost and moves the reset button
above the battery connector.

| Path | What |
|---|---|
| [`pcb/`](pcb/) | The KiCad project: board, schematics, design rules and project library. `lib` links to the repository's footprint libraries |
| [`INSTRUCTIONS.md`](INSTRUCTIONS.md) | The rev 1 build guide. Its pictures link to the current release, which shows rev 2 |
| [`fab/`](fab/) | The rev 1 order settings and assembly BOM |

The generators in `tools/` build rev 2 only; nothing here is regenerated. The same files are in
git under the tag `rev1`. Delete this folder once the rev 2 boards are built.
