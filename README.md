# Keygen

**A wireless split ergonomic keyboard, designed and hand-built from the PCB up.**

![Keygen in its black PETG case with per-key lighting under smoke translucent keycaps](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-hero.jpg)
<!-- photo: replace the render above with the real keyboard once it is in the photos release
![Keygen on the desk, both halves lit](https://github.com/milindmadhukar/keygen/releases/download/photos/photo-hero.jpg)
-->

Keygen has 66 keys across two column-staggered halves, each with a knob, an OLED screen and
per-key RGB lighting. Each half runs ZMK on its own nRF52840 controller and battery; the halves talk
over Bluetooth, and the left half connects to the computer over Bluetooth or USB-C. The two-layer
PCB was drawn in KiCad 10, the case is 3D-printed and gasket-mounted, and every part was soldered
by hand.

**Build one:** [build guide](INSTRUCTIONS.md) · [parts and sources](bom/CHECKLIST.md) · [manufacturing files](https://github.com/milindmadhukar/keygen/releases/tag/build)

## Specifications

| Component | Specification |
| :--- | :--- |
| Layout | Column-staggered QWERTY; six columns per hand, an extra bottom row and a 30° 2 × 2 thumb block plus one extra thumb key per hand |
| Keys | 66 (33 per half): 52 × 1u, 14 × 1.25u; Akko V3 Lavender Purple Pro 5-pin switches in Kailh CPG151101S11 hotswap sockets; blank smoke translucent DSA PBT keycaps |
| Controller | Socketed underside nRF52840 SuperMini (nice!nano v2 clone), one per half |
| Connectivity | USB-C (left half) or Bluetooth to the host, five profiles, one host at a time; Bluetooth between the halves |
| Encoders | Two HongYan EC11H, 20 mm D shaft, with 17 mm aluminium knobs; left scroll and play/pause (double tap: middle click), right volume and mute |
| Displays | Two 0.96 in. 128 × 64 SSD1306 I2C OLEDs in the top frames; boot animation, status screens and a lighting menu on the right |
| Lighting | 33 reverse-mount SK6812MINI-E RGB LEDs per half, on the battery rail; [18 effects and 12 colours](firmware/README.md#lighting) |
| Power | Protected KP 357090P LiPo per half (3.5 × 70 × 90 mm, listed 4000 mAh) on JST-PH, with a slide switch; each USB-C port charges its half at about 100 mA |
| PCB | Two layers, 1.6 mm FR-4, 1 oz copper, HASL, black mask and white silkscreen; 160.2 × 126.0 mm per half |
| Plate and case | 3D-printed 1.5 mm black PETG plate with eight gasket tabs per half; 3D-printed PETG shell and frame, 175.4 × 143.7 × 24.5 mm per half; four stacking magnets per floor |
| Foam | 0.5 mm Poron switch pads, 2 mm EVA plate foam and 5 mm EVA case foam |
| Firmware | [ZMK](firmware/README.md) `main` (Zephyr 4.1) with Keygen's own lighting and OLED screens; Base, Nav, Fn and System layers; ZMK Studio |

## Gallery

<!-- photos: uncomment each once its file is in the photos release (tools/publish.py photos)
![Both halves on the desk](https://github.com/milindmadhukar/keygen/releases/download/photos/photo-desk.jpg)
![The left half's OLED and knob](https://github.com/milindmadhukar/keygen/releases/download/photos/photo-oled.jpg)
![The back of a soldered board](https://github.com/milindmadhukar/keygen/releases/download/photos/photo-board-back.jpg)
![Inside the case: plate, foam and the floating PCB](https://github.com/milindmadhukar/keygen/releases/download/photos/photo-inside.jpg)
-->

[![Both OLEDs booting as the per-key LEDs sweep on](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-film-poster.jpg)](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-film.mp4)

*The boot sequence (click to play).*

![Keygen from above, showing both thumb clusters, OLEDs and knobs](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-top.jpg)

![Exploded case with shell, foam, PCB, plate, gaskets and frame](https://github.com/milindmadhukar/keygen/releases/download/media/render-case-exploded.png)

*The gasket-mounted stack of one half: shell, case foam, PCB, switch pads, plate foam, plate,
gaskets and top frame.*

More in the [media release](https://github.com/milindmadhukar/keygen/releases/tag/media).

## Keymap

![Keygen base layer](assets/keymap-base.svg)

The other layers, the knobs and the lighting controls are in the [firmware guide](firmware/README.md#keymap).

## Documentation

| Document | Contents |
| :--- | :--- |
| [Build guide](INSTRUCTIONS.md) | Ordering, soldering, bring-up, case assembly and flashing, with the build log |
| [Firmware](firmware/README.md) | Keymap, lighting, OLED screens, building and flashing |
| [Hardware reference](notes/16%20-%20hardware%20reference.md) | Electronics, PCB, plate, case, foam and silkscreen |
| [Design notes](notes/index.md) | The design notes, from layout to the build log |
| [Building from source](notes/17%20-%20building%20from%20source.md) | The scripts that generate the board, case and pictures |
| [Manufacturing files](https://github.com/milindmadhukar/keygen/releases/tag/build) | Gerbers, case, plate and foam files, [schematic](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-schematic.pdf), [printed reference](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-reference.pdf) |
| [PCB ordering](fab/ORDER.md) · [assembly BOM](fab/BOM.md) · [shopping checklist](bom/CHECKLIST.md) | Fab settings, references and suppliers |
| [KiCad project](pcb/keygen.kicad_pro) | Schematic and PCB in KiCad 10 |
| [Datasheets](docs/datasheets/README.md) | Source pages for design facts |

## Credits and licenses

- [marbastlib](https://github.com/ebastler/marbastlib) footprints (CERN-OHL-P v2) and [Keebio-Parts](https://github.com/keebio/Keebio-Parts.pretty) footprints (MIT), included as submodules.
- [KeyV2](https://github.com/rsheldiii/KeyV2) DSA keycap models (GPL-3.0), included as a submodule.
- [kiswitch](https://github.com/kiswitch/kiswitch) MX switch model (MIT / CC-BY-SA 4.0); [model notice](pcb/lib/keygen.3dshapes/NOTICE.md).
- [Datasheets](https://github.com/milindmadhukar/keygen/releases/tag/datasheets) belong to their manufacturers.

The name and silkscreen artwork reference Martin Garrix's track *Keygen* (STMPD RCRDS); see [Silkscreen artwork](notes/16%20-%20hardware%20reference.md#silkscreen-artwork).
