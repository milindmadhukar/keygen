---
created: 2026-03-09
updated: 2026-12-03T18:00
name: 05 - pcb design
---

# PCB design

The Keygen board: one KiCad 10 project with both halves as two separate outlines, the parts on each, how the copper is generated and how it is ordered. Pin map and schematic: [[12 - final design#Controller pin map]] and [[12 - final design#Schematic]].

![The bare board from above](https://github.com/milindmadhukar/keygen/releases/download/media/render-bare-top.png)
*Both halves from above, bare: black mask, white silkscreen artwork and the encoder openings.*

## Board at a glance

| Item | Value |
|---|---|
| Tool | KiCad 10, `pcbnew` Python module, `kicad-cli` |
| Project | `pcb/keygen.kicad_pro`: top sheet, `left` (refs 1xx), `right` (refs 2xx) |
| Key geometry | Redox rev1; copper drawn new |
| Outline (one half) | 160.2 × 126.0 mm |
| Stackup | 2 layers, FR-4 1.6 mm, 1 oz copper |
| Finish | Lead-free HASL, black mask, white silkscreen |
| Footprints | marbastlib and Keebio-Parts, submodules in `lib/` |
| Mounting | 5 M2 holes per half |

- **Outline:** the bottom edge runs flat along the bottom row, then along the thumb keys at 30°.
- **Design rules:** 0.25 mm signal tracks; battery and LED supply tracks 0.4–0.6 mm (mostly 0.6 mm); 0.2 mm clearance (0.15 mm at the LED boost's 0.5 mm-pitch pins); 0.15 mm minimum track; 0.2 mm copper to edge.
- **Ground:** a fill on both layers, on thermal spokes to every pad, kept out from under each controller's antenna end by keep-out areas that survive every re-pour.

## Key matrix

Each half is **5 rows × 7 columns, COL2ROW**: each switch connects to its column, and its diode's cathode to its row. The controller drives one column at a time and reads the rows; the diodes let any combination of keys read correctly.

- **33 keys per half**, plus the encoder push switch at row 0 / column 6: 34 diodes per half.
- **Left references:** SW101–SW106 / D101–D106 and SW108–SW134 / D108–D134 (D107 is the encoder's).
- **Layers:** rows on the front copper, columns on the back.

Reference: [GOLEM Keyboard Matrix Guide](https://golem.hu/guide/keyboard-matrix/).

## Parts on the board

![The populated board from below](https://github.com/milindmadhukar/keygen/releases/download/media/render-bottom.png)
*The underside, populated: controllers, power parts, sockets, diodes and LEDs. The halves swap sides when seen from below.*

### Diodes and sockets

- **Diodes:** 1N4148W, SOD-123, on the back beside each switch. The band (cathode) goes to pad 1, the row side; the silkscreen outline has a bar at the cathode end. Pads run 0.7 mm longer outwards than standard, for an iron. Nothing comes through to the front, where the Poron switch pads lie.
- **Hotswap sockets:** Kailh MX (CPG151101S11) on the back, one per key, 66 in total.

### Per-key RGB

- **LEDs:** SK6812MINI-E, reverse-mount on the back, shining up through a milled window (about 3.5 × 3.2 mm) under each switch: 33 windows per half. The LED pads sit about 0.25 mm from the windows.
- **Data:** one chain per half. P0.06 feeds a 330 Ω resistor (R105/R205, 0805) into the first DIN. The board has an **SN74LV1T125** buffer footprint (U103/U203, SOT-23-5) between them, to drive the chain at a 5 V rail; on the built boards it is bridged with a wire (pad 2 to pad 4), as the rail runs at battery voltage.
- **Decoupling:** 10 µF (C105/C205) beside the last LED; an optional 0805 100 nF footprint beside every LED (C111–C143, C211–C243), left empty.
- **Current:** 12 mA per colour, 36 mA per LED at full white, about 1.2 A for 33 LEDs. Firmware caps brightness at 40 % PWM.

### LED supply

The board is drawn with a **TI TPS61023** boost (U102/U202, SOT-563) making a 4.95 V LED rail (LED_VDD) from B+, its enable on P0.08 (LED_EN) and held low by a 100 kΩ resistor; shut down, it disconnects its output.

| Ref (left / right) | Part | Connection |
|---|---|---|
| U102 / U202 | TPS61023, SOT-563 | VIN on B+, EN on LED_EN, VOUT on LED_VDD |
| L101 / L201 | 1 µH, 1210 | B+ to LED_SW |
| R102, R104 / R202, R204 | 732 kΩ / 100 kΩ | Feedback divider, 4.95 V |
| R103 / R203 | 100 kΩ | Holds LED_EN low at boot and sleep |
| C103 / C203 | 10 µF | Boost input, on B+ |
| C101, C104 / C201, C204 | 2 × 22 µF | Boost output, on LED_VDD |

- **Placement:** on the back between the battery connector and the board edge (on the right half turned half a turn and higher), laid out as the datasheet's example.
- **As built:** the boost is not fitted. A wire from C103 pad 1 (B+) to C101 pad 1 (LED_VDD) runs the LEDs straight from the battery rail, 3.0–4.2 V, or the charger's output on USB, inside the SK6812MINI-E's 3.7–5.5 V for most of the charge. P0.08 no longer cuts the rail, so the dark LEDs draw about 33 mA per half whenever the half is on. See [[18 - build log]].

### Rotary encoders

- **Mount:** an **EC11** with push switch and 20 mm D shaft per half, fixed to the top frame over an 18 × 20 mm PCB opening below the controller. Shafts at (167.0, 134.5) left and (256.5, 134.5) right, board coordinates. A knob press goes into the case. Details: [docs/encoder-mount.md](https://github.com/milindmadhukar/keygen/blob/main/docs/encoder-mount.md).
- **Footprints:** ENC101/ENC201 have no pads; they carry the encoder and knob 3D models.
- **Lead:** a five-wire jumper lead to a 1×5 right-angle 2.54 mm header on the back (J102/J202), pins pointing away from the thumb keys: A, C (GND), B, S1 (COL6), S2 (K06).
- **Pins:** A on P0.10 (pad 23), B on P0.09 (pad 24), NFC pins used as GPIO. The push switch has its own 1N4148W (D107/D207) beside the opening.
- **Knob:** 17 × 13 mm knurled aluminium, 10 mm below the OLED, 5.7 mm from the thumb cluster's top key, 9.1 mm from the G/H column.

### OLED

- **Module:** a generic **0.96 in. 128×64 SSD1306 I2C** module per half (J101/J201), on a 1×4 2.54 mm header footprint: GND, VCC, SCL, SDA.
- **Pins:** SDA on P0.17 (pad 5), SCL on P0.20 (pad 6), power from the controller's switched 3.3 V VCC (pad 16).
- **Position:** held in the top frame over the controller's antenna end, above the knob, plugged into a right-angle header. Left x 154–181.5, right x 242–269.5, both y 88–116; 4.6 mm from the nearest keycap. Details: [[12 - final design#OLED]].

### Power

- **Battery connector:** JST-PH 2-pin, side entry (BT101/BT201), on the back; a "+" marks the + pad.
- **Battery switch:** an SK12D07VG5 right-angle slide switch (through-hole, top edge) drives the gate of an **AO3401A P-MOSFET** (Q101/Q201; source on the battery, drain on B+). A 1 MΩ resistor (R101/R201) holds the gate at the source when off. Pin 3 is unconnected: the switch makes before it breaks.
- **Reset:** a 6 mm through-hole button (SW191/SW291) on the back beside the battery connector, labelled GENERATE. Double-tap enters the bootloader; the case floor has a pinhole under it.

## Routing

![Both copper layers](https://github.com/milindmadhukar/keygen/releases/download/media/pcb-routing.png)
*Front copper in red, back copper in blue, with the ground fill hidden.*

The scripts in `tools/` generate and route the board, so every step reruns:

1. `gen_pcb.py` places every footprint from the schematic at Redox's KLE positions, draws the outline and picks the mounting holes.
2. `trim_outline.py` runs the bottom edge along the bottom row and thumb keys.
3. `route_pcb.py` routes signals with **Freerouting** (about 85 %), leaving ground to the fill.
4. `finish_route.py`, a grid maze router, finishes the rest.
5. `smooth_route.py` straightens tracks into 0/45/90° runs.
6. `widen_power.py` widens the battery and LED supply tracks.
7. `stitch_gnd.py` adds about 280 ground stitching vias; `cleanup_pcb.py` removes dangling copper.
8. `sync_pcb.py` relinks footprints to the schematic.
9. `silkscreen_art.py` writes the black-mask stackup and the silkscreen artwork.

## Checks

- **DRC:** `kicad-cli pcb drc --schematic-parity` gives 0 errors, 0 unconnected, 0 parity issues; only cosmetic silkscreen warnings.
- **Schematic:** `tools/check_schematic.py` runs KiCad ERC and compares the netlist with the design tables.
- **Datasheets:** `tools/check_datasheets.py` checks the routed board against each part's datasheet. See [[15 - datasheet audit]].

## Fabrication

- **Fab:** JLCPCB, bare boards, 2 layers, 1.6 mm, lead-free HASL, black mask, Remove Mark. Everything is hand-soldered.
- **Files:** [`keygen-left-gerbers.zip`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-left-gerbers.zip) and [`keygen-right-gerbers.zip`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-right-gerbers.zip), ordered as **two orders of 5**.
- **Note to the fab:** the LED windows must be milled, and the LED pads sit close to them.
- **Settings and BOM:** [fab/ORDER.md](https://github.com/milindmadhukar/keygen/blob/main/fab/ORDER.md), [fab/BOM.md](https://github.com/milindmadhukar/keygen/blob/main/fab/BOM.md).

## Related notes

- [[02 - layout design]]: key positions
- [[03 - microcontroller selection]]: the controller and its pins
- [[04 - firmware options]]: ZMK
- [[06 - split architecture]]: how the halves connect
- [[08 - electronics & components]]: the component list
- [[10 - assembly & build guide]]: soldering order
- [[16 - hardware reference]]: the hardware in detail

## Resources

- [Keyboard PCB Guide by Ruiqi Mao](https://github.com/ruiqimao/keyboard-pcb-guide)
- [ai03 PCB Designer Guide](https://wiki.ai03.me/books/pcb-design/chapter/pcb-designer-guide)
- [GOLEM PCB Design Guide](https://golem.hu/article/make-keyboard-pcb/)
- How to Build a Custom Keyboard From Scratch: [Part 1](https://www.youtube.com/watch?v=IJxuzyO9b8M), [Part 2, KiCad](https://www.youtube.com/watch?v=fYNxG8RwpaE)
- [[Designing Keyboard PCBs with KiCad]]: schematic, footprints, matrix, layout, routing, Gerbers, order
- [[I Built My DREAM Keyboard from Scratch - Modular]]: KB Placer, KLE import, choosing controller pins
