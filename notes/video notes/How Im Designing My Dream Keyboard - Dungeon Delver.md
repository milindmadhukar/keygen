---
created: 2026-06-16
name: How Im Designing My Dream Keyboard - Dungeon Delver
source: https://www.youtube.com/watch?v=CZaAxaHlsBY
type: video-note
updated: 2026-12-03T18:00
---
# How I'm Designing My Dream Keyboard

Nick the Mimic documents the Dungeon Delver: a modular split keyboard developed through printed switch-plate tests, PCB revisions and QMK bring-up. Each half is designed to operate independently.

[![Dungeon Delver keyboard design video](https://img.youtube.com/vi/CZaAxaHlsBY/hqdefault.jpg)](https://www.youtube.com/watch?v=CZaAxaHlsBY)
*Watch the Dungeon Delver design and prototype walkthrough.*

## Build details

- **Physical tests:** A scaled Blender layout led to printed KiCad switch plates; the plate reached roughly mark 10. Early PCB prototypes exposed connector and architecture problems.
- **Electronics:** The final architecture uses reversible boards and a separate controller board. A replaceable controller accommodates a later wireless kit.
- **Bring-up:** The matrix typed first, followed by SK6812 mini LEDs and the OLED UI. An OLED hardware swap helped isolate a display fault.
- **Timing:** Limiting OLED updates and setting I2C to 400 kHz resolved roughly one-second key lag and choppy LEDs.
- **Modules:** The project includes dockable module plans and a web keymap editor.

## Watch points

| Time | Topic |
|---|---|
| [03:04](https://www.youtube.com/watch?v=CZaAxaHlsBY&t=184s) | Printed switch-plate tests |
| [07:17](https://www.youtube.com/watch?v=CZaAxaHlsBY&t=437s) | Matrix bring-up |
| [08:13](https://www.youtube.com/watch?v=CZaAxaHlsBY&t=493s) | LED installation |
| [11:05](https://www.youtube.com/watch?v=CZaAxaHlsBY&t=665s) | OLED and I2C timing |
| [14:11](https://www.youtube.com/watch?v=CZaAxaHlsBY&t=851s) | Independent halves |
| [15:07](https://www.youtube.com/watch?v=CZaAxaHlsBY&t=907s) | Reversible boards |

## Keygen

Keygen also has one controller per half and a separately built firmware image for each. Its halves communicate over Bluetooth. Its switch layout and case geometry are documented in [[02 - layout design]] and [[09 - case design]].
