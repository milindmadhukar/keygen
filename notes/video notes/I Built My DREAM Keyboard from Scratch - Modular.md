---
created: 2026-06-16
name: I Built My DREAM Keyboard from Scratch - Modular
source: https://www.youtube.com/watch?v=KwFWBdfZKnI
type: video-note
updated: 2026-12-03T18:00
---
# I Built My Dream Keyboard from Scratch

Modern Hobbyist builds Project Mode: a column-staggered split keyboard with per-key RGB, 2.2-inch LCDs and a magnetic numpad module. The video follows layout, PCB, firmware, case and assembly.

[![Project Mode modular split keyboard](https://img.youtube.com/vi/KwFWBdfZKnI/hqdefault.jpg)](https://www.youtube.com/watch?v=KwFWBdfZKnI)
*Watch the Project Mode build and postmortem.*

## Build details

- **Layout:** Keyboard Layout Editor establishes 0.25u column offsets; around 20 printed plates test the thumb and arrow-key positions.
- **PCB:** KiCad and KB Placer place the switches. PCBWay makes the boards; the KiCad 3D export informs a Fusion 360 case and plate. Foam inserts are laser-cut; heat-set inserts secure the case.
- **Module:** A separate numpad PCB uses five-pin magnetic pogo connectors on either half. The creator's printer bed measures 200 × 200 mm.
- **Firmware:** QMK drives the halves and LCDs. Missing 5.1 kΩ resistors on this build's split USB connection required a hardware fix. MCU pin selection, RAM and flash limited the LCD and LEDs; the creator reduced the LCD buffer. Separate firmware images identify the halves.
- **Assembly:** Hot-air soldering, paste and IPA cleanup precede the foam, case, switches and caps.

## Watch points

| Time | Topic |
|---|---|
| [02:43](https://www.youtube.com/watch?v=KwFWBdfZKnI&t=163s) | Printed plate tests |
| [03:57](https://www.youtube.com/watch?v=KwFWBdfZKnI&t=237s) | KiCad PCB workflow |
| [05:00](https://www.youtube.com/watch?v=KwFWBdfZKnI&t=300s) | Magnetic numpad |
| [08:16](https://www.youtube.com/watch?v=KwFWBdfZKnI&t=496s) | Split USB repair |
| [08:35](https://www.youtube.com/watch?v=KwFWBdfZKnI&t=515s) | Pin selection |
| [09:41](https://www.youtube.com/watch?v=KwFWBdfZKnI&t=581s) | Case and plate |
| [11:36](https://www.youtube.com/watch?v=KwFWBdfZKnI&t=696s) | Postmortem |

## Keygen

Keygen uses Bluetooth between halves, separate ZMK builds and an nRF52840 per side. Its controller pins and peripheral capabilities are checked by `tools/check_datasheets.py`; its case parts are generated from the PCB layout. The [build guide](https://github.com/milindmadhukar/keygen/blob/main/INSTRUCTIONS.md) covers physical tests and bring-up. See [[05 - pcb design]] and [[15 - datasheet audit]].
