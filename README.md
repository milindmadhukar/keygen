# Keygen

**A wireless split ergonomic keyboard with a custom two-layer PCB designed in KiCad 10.**

![Keygen in its black PETG case with per-key lighting under smoke translucent keycaps](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-hero.jpg)

Keygen has 66 keys across two column-staggered halves, with an OLED, a rotary encoder and RGB backlighting on each half. Each half has its own underside-mounted nRF52840 controller and battery. The halves communicate over Bluetooth; the left half connects to the host over Bluetooth or USB-C.

**Build one:** [assembly instructions](INSTRUCTIONS.md) · [parts and sources](bom/CHECKLIST.md) · [manufacturing files](https://github.com/milindmadhukar/keygen/releases/tag/build)

## Specifications

| Component | Specification |
| :--- | :--- |
| Layout | Column-staggered QWERTY; six columns per hand, an extra bottom row and a 30° 2 × 2 thumb block plus one extra thumb key per hand |
| Keys | 66 (33 per half): 52 × 1u, 14 × 1.25u; Akko V3 Lavender Purple Pro 5-pin switches in Kailh CPG151101S11 hotswap sockets; blank smoke translucent DSA PBT keycaps |
| Controller | Socketed underside nRF52840 SuperMini (nice!nano v2 clone), one per half |
| Connectivity | USB-C (left half) or Bluetooth to host (five profiles); Bluetooth between halves |
| Encoders | Two HongYan EC11H, 20 mm D shaft, with 17 mm aluminium knobs; left scroll and play/pause (double tap: middle click), right volume/mute |
| Displays | Two 0.96 in. 128 × 64 SSD1306 I2C OLEDs; boot and status screens, plus a lighting menu on the right |
| Lighting | 33 reverse-mount SK6812MINI-E RGB LEDs per half; switched 5 V TPS613222A boost and SN74LV1T125 data buffer; [18 effects and 12 colours](firmware/README.md#lighting) |
| Power | Protected KP 357090P LiPo per half (3.5 × 70 × 90 mm, listed 4000 mAh); JST-PH and slide switch; each USB-C port charges its half at about 100 mA |
| PCB | Two layers, 1.6 mm FR-4, 1 oz copper, HASL, black mask and white silkscreen; 160.2 × 126.0 mm per half |
| Plate and case | 3D-printed 1.5 mm black PETG plate with eight gasket tabs per half; 3D-printed PETG shell and frame, 175.4 × 143.7 × 24.5 mm per half; four stacking magnets per floor |
| Foam | 0.5 mm Poron switch pads, 2 mm EVA plate foam and 5 mm EVA case foam |
| Firmware | [ZMK](firmware/README.md) `main` (Zephyr 4.1), QWERTY with Nav, Fn and System layers, ZMK Studio |

The OLEDs and encoders mount in the top frames and connect to the PCBs. Lighting is controlled from the System layer or the right OLED menu; battery operation dims it and disables it on a low cell. The [logic audit](docs/logic-audit.md) lists the Rev 2 power-stage and lighting measurements still needed.

## Gallery

[![Both OLEDs booting as the per-key LEDs sweep on](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-film-poster.jpg)](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-film.mp4)

*Watch the boot sequence and studio film.*

![Keygen from above, showing both thumb clusters, OLEDs and knobs](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-top.jpg)

*Top frames, displays and thumb clusters.*

![Exploded case with shell, foam, PCB, plate, gaskets and frame](https://github.com/milindmadhukar/keygen/releases/download/media/render-case-exploded.png)

*The gasket-mounted case stack. See the [build guide](INSTRUCTIONS.md) for assembly.*

[More renders and videos](https://github.com/milindmadhukar/keygen/releases/tag/media) · [PCB and case design](notes/16%20-%20hardware%20reference.md) · [OLED screens](firmware/README.md#oled-screens)

## Documentation

| Document | Contents |
| :--- | :--- |
| [Build guide](INSTRUCTIONS.md) | Ordering, assembly, flashing and testing |
| [Hardware reference](notes/16%20-%20hardware%20reference.md) | Electronics, PCB, plate, case and silkscreen |
| [Building from source](notes/17%20-%20building%20from%20source.md) | Requirements, generators and Blender scene |
| [Firmware](firmware/README.md) | Keymap, screens, builds and flashing |
| [Design notes](notes/index.md) | Layout, components and datasheet audit |
| [Encoder mount](docs/encoder-mount.md) | Knob and cable clearances, test coupon |
| [Build plan](plan/index.html) | Layout, pin budget and checklist |
| [Printed reference](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-reference.pdf) | 1:1 layouts, keymap and parts diagrams (A4) |
| [Schematic](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-schematic.pdf) | Left and right sheets (PDF) |
| [KiCad project](pcb/keygen.kicad_pro) | Schematic and PCB in KiCad 10 |
| [Manufacturing files](https://github.com/milindmadhukar/keygen/releases/tag/build) | Gerbers, plate, case and foam files |
| [PCB ordering](fab/ORDER.md) · [plate ordering](case/plate/PLATE.md) | Fab settings and plate options |
| [Assembly BOM](fab/BOM.md) · [parts sources](plan/bom.html) · [shopping checklist](bom/CHECKLIST.md) | References, quantities and suppliers |
| [Datasheets](docs/datasheets/README.md) | Source pages for design facts |

The schematic, placement, most routing, plate and case are generated by scripts in [`tools/`](tools/). [`tools/regen.py`](tools/regen.py) updates derived files; [`tools/check_mechanical.py`](tools/check_mechanical.py) checks plate, case and component clearances. The [source-build guide](notes/17%20-%20building%20from%20source.md) lists the pipeline and requirements. [`tools/sync_notes.sh`](tools/sync_notes.sh) copies the design notes and tracked SVG diagrams into the Obsidian vault.

ZMK builds one UF2 per half on the nice!nano v2 target, with the left half as central. GitHub Actions builds the firmware when `firmware/` changes. On assembled Rev 1 boards, both halves run ZMK with working keys, encoders, OLED screens and per-key lighting. The Rev 2 boards have not been ordered or tested.

![Keygen base layer](assets/keymap-base.svg)

## Project status

- [x] Layout and schematic; ERC clean
- [x] PCB placed and routed; DRC clean with schematic parity
- [x] Datasheet audit; manufacturing files and assembly BOM
- [x] Parts sourced and priced
- [x] Rev 1 boards assembled; keys, encoders, OLED screens and lighting running in ZMK
- [x] Switch plate and gasket-mounted case designed and fit-checked against the PCB
- [ ] Rev 2 boards ordered and assembled
- [ ] Rev 2 power stage and lighting measured on hardware
- [ ] Case printed

## Credits and licenses

- [marbastlib](https://github.com/ebastler/marbastlib) footprints (CERN-OHL-P v2) and [Keebio-Parts](https://github.com/keebio/Keebio-Parts.pretty) footprints (MIT), included as submodules.
- [KeyV2](https://github.com/rsheldiii/KeyV2) DSA keycap models (GPL-3.0), included as a submodule.
- [kiswitch](https://github.com/kiswitch/kiswitch) MX switch model (MIT / CC-BY-SA 4.0); [model notice](pcb/lib/keygen.3dshapes/NOTICE.md).
- [Datasheets](https://github.com/milindmadhukar/keygen/releases/tag/datasheets) belong to their manufacturers.

The name and silkscreen artwork reference Martin Garrix's track *Keygen* (STMPD RCRDS); see [Silkscreen artwork](notes/16%20-%20hardware%20reference.md#silkscreen-artwork).
