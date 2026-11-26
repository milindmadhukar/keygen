---
created: 2026-03-09
updated: 2026-10-22T17:00
name: 05 - pcb design
---

> [!success] Decision (2026-10-19)
> KiCad 10, **one project** (`pcb/keygen.kicad_pro`) with left and right sheets, and both halves in one board file as **two separate outlines**, each ordered on its own. Key geometry comes from **Redox rev1**; the copper is drawn new. Kailh MX hotswap sockets, 1N4148W SMD diodes, SK6812MINI-E per-key LEDs on a 5 V boost from the battery, an EC11 encoder and an SSD1306 OLED module on each half, and a LiPo with a slide switch driving a P-MOSFET battery switch. The nice!nano mounts socketed on the underside and provides USB-C. Ground fill stays off each controller's antenna end. JLCPCB, lead-free HASL, black mask with white silkscreen, 5 + 5 boards. Status 2026-10-20: schematic generated and ERC clean; **PCB fully routed, DRC clean with schematic parity**. See [[12 - final design#Schematic]] and [[12 - final design#Controller pin map]].

## Board at a glance

| | |
|---|---|
| Tool | KiCad 10, with its `pcbnew` Python module and `kicad-cli` |
| Project | `pcb/keygen.kicad_pro`: top sheet plus `left` (refs 1xx) and `right` (refs 2xx) sub-sheets |
| Outline | One half is 160.2 × 126.0 mm. The bottom edge runs along the bottom row, flat, then along the thumb keys at 30° |
| Stackup | 2 layers, FR-4 1.6 mm, 1 oz copper, HASL, black soldermask, white silkscreen |
| Footprints | marbastlib (MX hotswap, EC11, nice!nano) and Keebio-Parts, as git submodules in `lib/` |
| Mounting | 5 M2 holes per half, placed where nothing else is |
| Rules | 0.25 mm signal, 0.4 mm power, 0.2 mm clearance, 0.15 mm minimum track, 0.2 mm copper-to-edge. The smallest SMD pitch is 0.95 mm (SOT-23, SOT-23-5) |

## Key matrix

Each half is **5 rows × 7 columns, COL2ROW**: each switch connects to its column, and its diode's cathode connects to its row. The controller drives one column at a time and reads which rows see it. The diode per key stops current flowing backwards through other pressed keys, so any combination of keys reads correctly.

- 33 keys per half. Each half's encoder push switch sits in its matrix at row 0 / column 6, so each half has 34 diodes. The left switches and diodes are SW101–SW106 / D101–D106 and SW108–SW134 / D108–D134.
- Rows run on the front copper and columns on the back.

**Reference:** [GOLEM Keyboard Matrix Guide](https://golem.hu/guide/keyboard-matrix/)

## Parts on the board

### Diodes
**1N4148W, SOD-123**, on the back, standing beside each switch. The band (cathode) goes toward pad 1, the row side. The silkscreen draws each diode as it looks: an outline with a bar at the cathode end. Nothing comes through to the front, where the Poron switch pads lie flat round the switches. Its pads run 0.7 mm longer outwards than the standard footprint, for an iron.

### Hotswap sockets
**Kailh MX hotswap (CPG151101S11)** on the back. Switches press in and pull out without soldering. One per key: 66 in total.

### Per-key RGB: SK6812MINI-E
- Reverse-mount on the back, shining up through a window under each switch. Each half has 33 windows (about 3.5 × 3.2 mm) that the fab mills; the LED pads sit about 0.25 mm from them.
- One daisy chain per half: data runs from the controller (P0.06, a full-speed pin) along the data line to an **SN74LV1T125** buffer (U103/U203, SOT-23-5) on the LED rail beside the first LED, then through a 330 Ω resistor (R105/R205, 0805) into the first LED and through every LED in turn. The buffer reads 3.3 V as high (2.03 V threshold at 5 V) and drives the chain at 5 V.
- **Power:** the LED rail (LED_VDD) is 5.0 V (4.85–5.15 V) from a **TI TPS613222A** fixed-output boost (U102/U202, SOT-23-5), fed from B+ through a MOSFET switch, TI's own true-shutdown circuit (TPS61322 datasheet, section 8.3, figure 8-22). An **AO3401A P-MOSFET** (Q102/Q202) has its source on B+ and its drain on the boost's input (BOOST_IN), with a 1 MΩ resistor (R102/R202) holding its gate (LED_GATE) at B+ so it is off. An **AO3400A N-MOSFET** (Q103/Q203), its gate on P0.08 (LED_EN) and held low by a 100 kΩ resistor (R103/R203) while the controller boots or sleeps, pulls the gate down through a second 100 kΩ (R104/R204, to LED_DRV): on, the gate sits at B+ × 100k/1.1M, about 3.4 V of gate drive at 3.7 V, and the turn-on is slowed. With the switch off the boost has no supply and the rail sits at 0 V. Around the boost sit a 1 µH 1210 inductor (L101/L201, BOOST_IN to LED_SW), 10 µF at its input (C103/C203) and 2 × 22 µF at its output (C101/C104, C201/C204), the datasheet's 500 mA parts. The group sits on the back below the reset button, beside the battery connector and toward the board edge, its parts 1 mm or more apart for an iron.
- **Decoupling:** a 10 µF capacitor (C105/C205) beside the last LED, and an optional 0805 100 nF footprint beside every LED (C111–C143, C211–C243), left empty.
- **Current:** 12 mA per colour, so 36 mA per LED at full white, about 1.2 A for 33 LEDs. Brightness is capped in firmware at 40 % PWM: about 508 mA at 5 V for full white. At the TPS613222A's minimum 1.1 A current limit it delivers roughly 0.5 A from a 3.5 V cell (about 0.9 A at the typical 1.8 A limit); above its limit the rail sags rather than shutting down. Each LED draws about 1 mA even when dark; the LED supply is switched off whenever the lighting is, so the dark LEDs draw nothing.
- The datasheet's VDD range is 3.7–5.5 V; the boost holds the rail at 5.0 V over the cell's whole 3.0–4.2 V. See [[12 - final design#Schematic]].

### Rotary encoders
**EC11** with a push switch and a 20 mm D shaft on each half, fixed to the top frame over an 18 × 20 mm opening in the PCB, below the controller, mirrored: shafts at (167.0, 134.5) left and (256.5, 134.5) right, in board coordinates. A press on the knob goes into the case, not into the gasket-mounted plate and PCB. ENC101 and ENC201 are board-only footprints with no pads, which carry the encoder and knob 3D models. Each encoder connects through a five-wire jumper lead to a 1×5 right-angle 2.54 mm pin header on the back (J102, J202), beside the opening, its pins pointing away from the thumb keys: A, C (GND), B, S1 (COL6), S2 (K06). Each takes a 17 × 13 mm knurled aluminium knob, whose edge sits 10 mm below the OLED, 5.7 mm from the thumb cluster's top key and 9.1 mm from the G/H column. On both halves A is on P0.10 (pad 23) and B on P0.09 (pad 24), both NFC pins used as GPIO. Each push switch is in its half's matrix at row 0 / column 6, with its own 1N4148 (D107, D207) on the back beside the opening.

### OLED
A generic **0.96 in. 128×64 SSD1306 I2C module** per half (J101 / J201), on a 1×4 2.54 mm header footprint, pin order GND, VCC, SCL, SDA. SDA is on P0.17 (pad 5), SCL on P0.20 (pad 6), and power on the controller's switched 3.3 V VCC (pad 16). The module is held in the top frame and plugs into a right-angle header in the footprint, over the lower (antenna) end of the controller, above the knob: right x 242–269.5, y 88–116; left x 154–181.5, y 88–116. Its nearest keycap gap is 4.6 mm on either half. Details: [[12 - final design#OLED]].

### Power
- **Battery:** JST-PH 2-pin side-entry connector (BT101/BT201) on the back. A "+" on the silkscreen marks the + pad.
- **Battery switch:** the SK12D07VG5 right-angle slide switch (through-hole, top edge, knob out) drives the gate of an **AO3401A P-MOSFET** (source on the battery, drain on B+), with a 1 MΩ resistor holding the gate at the source when it is off. Its pin 3 is unconnected: the switch makes before it breaks.
- **Reset:** a 6 mm through-hole button (SW191/SW291) on the back, labelled GENERATE, above the battery connector, between it and the slide switch near the top edge, clear of the battery plug's path. Double-tap enters the bootloader. The case's reset pinhole in the floor sits under it.

## Routing

The board is generated and routed by the scripts in `tools/` of the repo, so every step reruns:

1. `gen_pcb.py` places every footprint from the schematic using Redox's KLE positions, draws the outline and picks the mounting holes.
2. `trim_outline.py` runs the bottom edge along the bottom row and the thumb keys.
3. `route_pcb.py` routes signals with **Freerouting** (about 85%), leaving ground to the fill.
4. `finish_route.py`, a custom grid maze router, finishes what Freerouting leaves.
5. `smooth_route.py` straightens tracks into 0/45/90° runs.
6. `stitch_gnd.py` adds ground stitching vias (about 280); `cleanup_pcb.py` removes dangling copper.
7. `sync_pcb.py` relinks footprints to the schematic.
8. `silkscreen_art.py` writes the black-mask stackup and the silkscreen artwork.

Ground is a fill on both layers of each half, on thermal spokes to every pad, kept out from under each controller's antenna end by keep-out areas that survive every re-pour.

## Checks

- `kicad-cli pcb drc --schematic-parity`: 0 errors, 0 unconnected, 0 parity issues. Only cosmetic silkscreen warnings remain.
- `tools/check_schematic.py`: KiCad ERC plus a netlist comparison against the design tables.
- `tools/check_datasheets.py`: the routed board against each part's datasheet. See [[15 - datasheet audit]].

## Fabrication

- **JLCPCB**: black mask, lead-free HASL, Remove Mark, shipped to India by UPS.
- Order [`keygen-left-gerbers.zip`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-left-gerbers.zip) and [`keygen-right-gerbers.zip`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-right-gerbers.zip) (the [build release](https://github.com/milindmadhukar/keygen/releases/tag/build)) as **two orders of 5**: bare boards, 2 layers, 1.6 mm, HASL lead-free. Everything is hand-soldered.
- Raise with the fab: the LED windows must be milled, and the LED pads sit close to them. Settings: `fab/ORDER.md`. Assembly BOM: `fab/BOM.md`.

## Related Notes
- [[02 - layout design]] for key positions
- [[03 - microcontroller selection]] for the controller and its pins
- [[04 - firmware options]] for ZMK
- [[06 - split architecture]] for how the halves connect
- [[08 - electronics & components]] for the full component list
- [[10 - assembly & build guide]] for soldering order

## Resources

- [Keyboard PCB Guide by Ruiqi Mao](https://github.com/ruiqimao/keyboard-pcb-guide)
- [ai03 PCB Designer Guide](https://wiki.ai03.me/books/pcb-design/chapter/pcb-designer-guide)
- [GOLEM PCB Design Guide](https://golem.hu/article/make-keyboard-pcb/)
- [How to Build a Custom Keyboard From Scratch | Part 1](https://www.youtube.com/watch?v=IJxuzyO9b8M) and [Part 2, KiCad](https://www.youtube.com/watch?v=fYNxG8RwpaE)

### Video Notes
- [[Designing Keyboard PCBs with KiCad]] — the KiCad workflow: schematic, footprints, matrix, layout, routing, edge cuts, Gerbers, order
- [[I Built My DREAM Keyboard from Scratch - Modular]] — KiCad with KB Placer and a KLE import, and choosing controller pins by function
