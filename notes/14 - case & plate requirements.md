---
created: 2026-10-20
name: 14 - case & plate requirements
tags:
  - keyboards
  - case
updated: 2026-12-03T18:00
---
# Case and plate requirements

Dimensions and clearances for the **case**, **switch plate** and their PCB-mounted parts. See [[09 - case design]] for the assembled case. The case, plate and foam files are made from the rev 1 board in `rev1/pcb/`, the one built; rev 2 differs only in where its reset button sits. The positions table is generated from the PCB by [`tools/case_refs.py`](https://github.com/milindmadhukar/keygen/blob/main/tools/case_refs.py).

## Openings in the case

USB-C and power switch emerge from the top edge of each mirrored half. The OLED and encoder mount in the top frame, outside the floating plate. Positions are in the generated table below.

![Case and plate around the controls](https://github.com/milindmadhukar/keygen/releases/download/media/render-case-top.png)
*The frame carries the OLED and encoder above the switch plate.*

- **USB-C:** the 18 mm wide socketed controller hangs under the PCB; its receptacle extends about 1 mm beyond the slanted PCB edge (1.6 mm at a corner). A 20 mm wall pocket opens at the bottom-shell split behind 1.5 mm of wall. The 14.2 × 9.8 mm port has 2 mm corner radii and centres on the receptacle 5.4 mm below PCB top with 3.0 mm sockets. It clears a 12.35 × 6.5 mm plug overmould with 0.4 mm spare through 0.5 mm lateral, 1.5 mm downward and 1.0 mm upward stack motion; 3.1 mm wall remains beneath.
- **Power switch:** the right-angle SK12D07VG5's 2 × 2 mm knob centres 2.55 mm below PCB underside and projects 4 mm past PCB edge. Its 9 × 5.3 mm slot opens at the bottom-shell split; the frame tongue fills the space above, 0.4 mm clear at full float. The knob stands 1.5 mm proud (1.0–2.0 mm during travel). The bottom-shell outer recess thins the wall to 1.5 mm from 10 mm before USB-C to past the switch corner; it ends 1 mm above the openings under a 45° sloped roof. The full-thickness upper wall keeps the top edge straight.
- **Reset:** a 6 × 6 × 5 mm underside button is reached with a paperclip through a countersunk Ø 2 mm floor hole. The Ø 5 mm guide tube ends 0.5 mm below the button at full downward travel. ZMK also enters the bootloader through a key combination.
- **Encoder:** the HongYan EC11H has a 12 × 11.7 mm body up to 6.8 mm tall. The plate has an 18 × 18 mm cut-out and the PCB an 18 × 20 mm opening. Its 7 mm bushing passes through a 7.3 mm hole in a Ø 15 mm, 2.5 mm thick frame boss; two 1.2 × 9 mm cheeks prevent rotation. Secure it with an M7 nut and washer. The Ø 17 × 13 mm knob on its 20 mm shaft (measured from the 6.5 mm body) needs **2.4 mm cut from the shaft**. Its underside sits 13.1 mm above PCB top, 4.1 mm above the deck; 7.6 mm of D flat remains engaged. Its edge is 10 mm below the OLED, 5.7 mm from the top thumb key and 9.1 mm from the G/H column. Shafts: (167.0, 134.5) left and (256.5, 134.5) right, in KiCad board coordinates.
- **OLED:** each 27.5 × 27.8 mm SSD1306 module (GME12864-11 drawing) mounts in the frame on four Ø 1.4 mm pegs through its corner holes; melt or glue their tips. The glass sits under a 1.0 mm lip, 1.0 mm below the deck. Its board rests on a boss down to 6.4 mm above the PCB, with 1.5 mm reliefs for four joints and the far-edge flex cable. The lip window clears the active area by 1 mm, opens at 45° and widens toward the thumbs. A four-wire jumper connects to a right-angle J101/J201 header under the module (2.8 mm tall). A 29.5 × 29.8 mm plate window leaves 0.5 mm clearance at full lateral float. Module positions: x 154–181.5, y 88–116 left; x 242–269.5, y 88–116 right, in board coordinates, 4.6 mm from the nearest keycap.

## Inside the case (under the PCB)

- **Tallest part: the controller on sockets.** The case reserves **9.4 mm below the PCB** for the socketed controller (the sockets, the male pins' carrier and the board, plus 3.1 mm for its parts, pin tails and spare), plus 1.5 mm of float travel to the floor. The sockets are measured: a 2.7 mm body standing on 0.32 mm brass shoulders, which stop on the board as they do not pass its 1.0 mm holes, under the male pins' 1.7 mm carrier, so the controller sits 4.72 mm below the PCB (`SOCKET_H` and `PIN_CARRIER_H` in `tools/gen_schematic.py`). The 1.6 mm SuperMini with its mid-mount USB-C hangs under that, and the USB-C port is placed from it.
- **Battery**: a **KP 357090P LiPo pouch, 90 × 70 × 3.5 mm, listed 4000 mAh**, with a protection board. The bay takes a cell **≤ 5 mm thick and at most 70 × 96 mm** including the protection board. It lies in a **bay sunk 1.6 mm into the case floor**, long side across the board, under the outer and middle key columns, held with double-sided tape. Measure the actual cell before printing.
  - **Bay:** 99 × 73 mm, with 1.5 mm clearance around the 96 × 70 mm cell envelope. Relative to each PCB bounding box below: left cell x 8.7–104.7, y 7.4–77.4; right cell x 55.5–151.5, y 7.4–77.4. [`tools/case_geometry.py`](https://github.com/milindmadhukar/keygen/blob/main/tools/case_geometry.py) places it.
  - Keep it **≥ 15 mm from the controller's antenna end** (no foil near the antenna) and ≥ 3 mm from the controller, the JST-PH connector, the slide switch, the reset button, the encoder and the OLED header pins. The geometry reserves 3 mm around tall parts.
  - The lead end faces the side-entry JST-PH next to the controller, about 40 mm away, so a lead of 80 mm or more reaches it.
  - Height: bay floor 12.5 mm below the PCB's underside. A 6.1 mm installed envelope (5.0 mm nominal cell + 0.3 mm thickness tolerance + 0.5 mm swelling + 0.3 mm tape) leaves 4.4 mm to the sockets and diodes (assumed 2.0 mm under the PCB), and 2.9 mm with the floating stack pressed 1.5 mm down. [`tools/gen_case.py`](https://github.com/milindmadhukar/keygen/blob/main/tools/gen_case.py) checks the modeled envelope. Solder higher than 2.0 mm uses that gap.
- **Case height:** 3.0 mm floor + 1.5 mm float gap + 9.4 mm controller envelope + 1.6 mm PCB puts the PCB top 15.5 mm above the desk, the plate top 20.5 mm and keycap tops about 35 mm, before tenting and feet. The full stack is in [[09 - case design#The stack]].
- **Plate standoff screws** under the PCB (M2 button heads, 1.1 mm) are lower than the hotswap sockets.
- **Other underside parts.** Kailh hotswap sockets (~1.8 mm), through-hole diodes (~2 mm body, leads clipped flush), reverse-mount LEDs (nearly flush) and the switch pins poking through. Allow **≥ 4 mm** clear under the key area.
- **Bluetooth antenna.** The nRF52840's chip antenna is at the controller's **bottom end** (opposite USB-C). The case must be **plastic**, with **no metal plate, weight or screws** under or right next to that end. The PCB already keeps ground fill out of that area.

## Switch plate (faceplate)

- **Black PETG, 1.5 mm**, the thickness the MX clips are made for, 3D-printed flat and solid with `case/plate/stl/keygen-{left,right}-plate-print-{13.9,14.0}.stl` ([plate printing notes](https://github.com/milindmadhukar/keygen/blob/main/case/plate/PLATE.md)), at 0.1 or 0.15 mm layers so the thickness is exact. `case/plate/gerber/` has the same plate as a 1.6 mm board with no copper for a PCB fab; the case takes either.
- **14.0 × 14.0 mm** square cut-out per switch. The print STLs come in two pairs, 13.9 and 14.0 mm (one and two holes through a tab), printed together and the better fit kept, as printers differ; the Gerbers give it 0.5 mm corner radii, and the DXFs a dogbone at each corner for a 1/8 in. bit.
  - Thumb keys follow the PCB rotation (±15° / ±30°).
  - The two tall 1.25u thumb switches per half are turned 90°, but the cut-out is square so that doesn't matter.
- **No stabilizer cut-outs.** Nothing is wider than 1.25u.
- **Plate-to-PCB gap.** The plate top sits 5.0 mm above the PCB top (MX standard), so the gap is 3.5 mm. At all five holes per half an **M2 × 3 mm female-female standoff** stands on a **0.5 mm DIN 988 shim** (2 × 5 mm) on the PCB, screwed on from below with an M2 × 5 button head: 2.9 mm into the 3 mm standoff, its tip within ±0.25 mm of the standoff top and free in the plate's 2.2 mm hole if it pokes past.
- **Plate fixing.** Every standoff's top bears on the plate; the switches, clipped into the plate and plugged into the hotswap sockets, hold the plate to the PCB, and the case clamps the plate's tabs between the gasket strips.
- **Mounting holes** line up with the PCB's M2 holes (table below), 2.2 mm.
- **Gasket tabs:** 8 per half, 12 × 5 mm, on the plate edge, kept 22 mm from the USB-C and the power switch. The right half's are the left's, mirrored.
- **Encoder cut-out** (18 × 18 mm) and **OLED window** (29.5 × 29.8 mm) on both halves (see above).

## Lighting

- **Per-key LEDs** sit **south** of each switch, under the MX LED window.
- **Opaque floor.** Per-key lighting shows through the smoke-translucent caps.

## Ergonomics and feel

- **Tenting and stacking.** Four 10 × 3 mm magnets in each floor, hot-glued in from below, on the inner half, at least 15 mm from the controller's antenna end and clear of the battery bay. They hold an optional printed 13° wedge per half by a 40 mm steel disc flush in its top face, and the two halves stacked floor to floor, keys out, the right half's magnets with the opposite pole out.
- **Rubber feet** and **foam** (EVA case foam, Poron switch pads). See [[07 - switch & keycap selection]].
- **Keycaps.** Blank DSA PBT, smoke translucent: 52 × 1u, 14 × 1.25u. Switches: Akko V3 Lavender Purple Pro.

## Positions (from the PCB)

Measured from the top-left corner of each half's bounding box, looking at the switch side. The y axis points down, toward the thumbs.

<!-- case-refs:start -->
**Left half**: board outline 160.2 × 126.0 mm (bounding box)

| Ref | What | x | y |
|---|---|---|---|
| BT101 | Battery JST-PH connector (underside) | 143.6 | 28.2 |
| ENC101 | Rotary encoder shaft (top) | 136.7 | 58.9 |
| H101 | M2 mounting hole | 84.0 | 60.0 |
| H102 | M2 mounting hole | 4.5 | 85.5 |
| H103 | M2 mounting hole | 152.7 | 51.4 |
| H104 | M2 mounting hole | 136.1 | 121.3 |
| H105 | M2 mounting hole | 23.5 | 8.5 |
| J101 | OLED wiring pin 1 (top); the module is above it, in the top frame | 141.2 | 39.1 |
| J102 | Encoder lead header pin 1 (underside) | 155.9 | 79.4 |
| SW190 | Power slide switch (underside), knob through the top wall | 149.6 | 7.0 |
| SW191 | Reset button (underside) -> floor pinhole | 152.6 | 41.2 |
| U101 | Controller (underside), USB-C at the top edge | 129.1 | 20.8 |

**Right half**: board outline 160.2 × 126.0 mm (bounding box)

| Ref | What | x | y |
|---|---|---|---|
| BT201 | Battery JST-PH connector (underside) | 16.7 | 28.2 |
| ENC201 | Rotary encoder shaft (top) | 23.6 | 58.9 |
| H201 | M2 mounting hole | 82.1 | 57.5 |
| H202 | M2 mounting hole | 7.5 | 51.4 |
| H203 | M2 mounting hole | 34.4 | 115.4 |
| H204 | M2 mounting hole | 155.6 | 85.5 |
| H205 | M2 mounting hole | 138.1 | 9.0 |
| J201 | OLED wiring pin 1 (top); the module is above it, in the top frame | 26.6 | 39.1 |
| J202 | Encoder lead header pin 1 (underside) | 14.5 | 79.4 |
| SW290 | Power slide switch (underside), knob through the top wall | 10.7 | 7.0 |
| SW291 | Reset button (underside) -> floor pinhole | 14.2 | 41.2 |
| U201 | Controller (underside), USB-C at the top edge | 31.2 | 20.8 |

<!-- case-refs:end -->
