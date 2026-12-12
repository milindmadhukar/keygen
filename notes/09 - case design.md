---
created: 2026-03-09
updated: 2026-12-03T18:00
name: 09 - case design
---
# Case design

Each half has a **closed, flat PETG case** with a bottom shell, top frame and gasket-mounted plate, all printed in black PETG. The floor carries foam, feet and magnets; the top edge carries USB-C and the power switch. Dimensions and PCB positions are in [[14 - case & plate requirements]].

![Exploded view of the case, plate, foam and PCB](https://github.com/milindmadhukar/keygen/releases/download/media/render-case-exploded.png)
*Both halves with top frames, switch plates, plate foam, PCBs and bottom shells separated.*

## Construction

- **Shell:** 175.4 × 143.7 × 24.5 mm per half, 7.5 mm beyond the PCB outline; 19.0 mm bottom and 5.5 mm top. The walls are 6.5 mm thick, the floor 3.0 mm (1.4 mm under the battery bay).
- **Plate mount:** the plate and PCB form a unit held by the switches and five M2 standoffs per half. Eight 12 × 5 mm plate tabs per half float between lower and upper **12 × 4 × 3 mm Poron strips**, cut from 80 × 4 × 3 mm stock. The closed case compresses each strip by 1.0 mm: 16 strips per half. Board and plate edges clear the walls by 1.0 mm; the controller clears the floor by 1.5 mm.
- **Fasteners:** eight M2 × 16 socket-head screws per half enter from below into M2 × 3 heat-set inserts in blind holes under the top frame. The inserts have 1.7 mm of frame above them. Screw heads sit 2 mm inside floor counterbores with 0.6 mm mouth chamfers; at least 0.8 mm of wall surrounds each. Screws and inserts stay 15 mm from the controller antenna end.
- **Deck:** the 2 mm printed top-frame deck lies 7.0–9.0 mm above the PCB, 4.0 mm above the plate. Keycap windows clear the largest 18.4 mm DSA skirts by 1.2 mm including 0.5 mm lateral plate float; each has a 0.4 mm mouth chamfer. Narrower-than-4 mm webs end in rounded tips.
- **Top wall:** the USB-C and power-switch area is recessed externally to 1.5 mm of wall in front of the controller pocket and beyond the switch. The recess reaches from the floor to 1 mm above the openings, with a 45° roof. Above it the wall and frame retain full thickness and a straight top edge.

## The stack

Heights are relative to the PCB top. Negative values lie below it.

| Layer | Bottom (mm) | Top (mm) |
|---|---:|---:|
| Case floor; bay bottom −14.1 | −15.5 | −12.5 |
| Cavity; controller reaches −11.0 | −12.5 | −1.6 |
| PCB | −1.6 | 0 |
| Bottom shell wall | — | 3.5 |
| Lower gasket on ledge | 1.5 | 3.5 |
| Plate tab | 3.5 | 5.0 |
| Upper gasket | 5.0 | 7.0 |
| Top frame rim | 3.5 | 9.0 |
| Top frame deck | 7.0 | 9.0 |
| Poron switch pads | 0 | 0.5 |
| EVA plate foam (measured 1.9) | 1.6 | 3.5 |
| EVA case foam (measured 5.5) | −12.5 | −7.0 |
| Knob underside | 14.5 | — |

PCB top is 15.5 mm above the desk, plate top 20.5 mm, and keycap tops about 35 mm, before feet or tenting.

## Openings and controls

- **USB-C:** a 20 mm pocket open at the bottom-shell split surrounds the controller end. The 14.2 × 9.8 mm wall port has 2 mm corner radii and clears a 12.35 × 6.5 mm plug overmould by 0.4 mm through the stack's travel. Port height uses measured socket and pin-carrier heights in [`tools/gen_schematic.py`](https://github.com/milindmadhukar/keygen/blob/main/tools/gen_schematic.py).
- **Power switch:** its knob exits a 9 × 5.3 mm slot in the thin wall, standing 1.5 mm proud (1.0–2.0 mm with float). The slot opens at the shell split; a top-frame tongue fills the space above the knob, clearing it by 0.4 mm at full float.
- **Reset:** a countersunk Ø 2 mm floor pinhole and Ø 5 mm guide tube admit a paperclip to the underside button. The tube ends 0.5 mm below the button with the stack fully pressed down.
- **OLED:** a 29.5 × 29.8 mm plate window clears the module by 0.5 mm with the plate floated sideways. The top frame holds its glass under a 1.0 mm lip, 1.0 mm below the deck; the display window opens at 45° on three sides and farther toward the thumbs, showing the active area at 50° from vertical. A boss down to 6.4 mm above the PCB supports the board. Four Ø 1.4 mm pegs pass through its corner holes; melt or glue their tips. Reliefs 1.5 mm deep accommodate four solder joints and the far-edge flex cable. A four-wire Dupont lead runs from the module under the plate's web and down through the encoder opening to a plug under the PCB, so the frame detaches by unplugging it.
- **Encoder:** the body fixes to the frame and clears an 18 × 18 mm plate cut-out and 18 × 20 mm PCB opening. Its Ø 7 mm bushing mounts in a 7.3 mm hole through a Ø 15 mm frame boss, under a washer and M7 nut. The 17 × 13 mm knob sits on the shaft cut 1.0 mm short, underside 14.5 mm above the PCB (5.5 mm above the deck); 9.0 mm of the D flat remains engaged. The body relief and wiring are detailed in [the encoder mount](https://github.com/milindmadhukar/keygen/blob/main/docs/encoder-mount.md).

## Sound

- **Case floor:** 5 mm EVA (measured 5.2–5.5 mm), cut around the battery bay, controller, connector, switch, reset tube, OLED pins and encoder lead bay. It clears parts by 1 mm and walls by 0.5 mm; its top stays 2.5 mm below underside parts at rest, 1.0 mm when pressed.
- **Plate gap:** 3.5 mm. At each of five mounting holes, an M2 × 3 female-female standoff rests on a 0.5 mm shim and takes an M2 × 5 button-head screw from below, engaging 2.9 mm of thread. The switches hold the plate to the PCB; no top screw enters a standoff.
- **Switch pads:** 0.5 mm Poron square rings, about 18 mm across, with 14.2 mm open centres and notches beside the switch clips. Seven per half have a corner trimmed around a standoff. Pins and LED windows remain open.
- **Plate foam:** nominal 2 mm EVA taped underneath the plate, 1 mm above the pads. Its 14.4 mm switch openings have 4.5 × 1.0 mm latch notches, plus openings for the encoder, OLED, pads and standoffs. Up to 3.0 mm foam fits.
- **Cut files:** [`tools/gen_case.py`](https://github.com/milindmadhukar/keygen/blob/main/tools/gen_case.py) writes per-half 1:1 DXF/SVG plate and case foam to `case/foam/{dxf,svg}/`, ready for a laser: every contour one closed polyline (whole holes as circles), holes on layer `CUTOUTS` and the edge on `OUTLINE`. Each row of pin pads is one straight slot, and no web is narrower than 1.5 mm in the plate foam or 3 mm in the case foam. Ready-made switch pads have placement STEP models in `case/foam/step/`.

## Feet and tenting

- **Feet:** four self-adhesive clear domed silicone bumpers per half, Ø 8 × 3 mm. They sit in Ø 9 mm, 0.4 mm deep floor recesses and stand 2.6 mm proud. Outer-bottom and thumb-tip feet lie 7 mm from the edges; outer-top and inner-top feet lie 7 mm from the side and 23 mm below the top. The mirrored right-half feet shift 14 mm inward for floor-to-floor stacking.
- **Magnets:** four 10 × 3 mm N35 discs per floor, hot-glued in Ø 10.6 mm pockets 0.2 mm below the outside surface, on a 13 mm radius circle. Interior Ø 14 mm bosses rise 0.8 mm and leave 0.6 mm plastic above each magnet. The right half has opposite outward poles. Stacked floor to floor, keys out, the halves are 3.0 mm apart: about 430 g attraction per pair, 1.7 kg total, versus about 620 g per half. The circles sit at least 15 mm from the antenna end, 2 mm from bay, screws and reset pinhole, and 12 mm from the floor edge.
- **Optional wedge:** printed PETG, 13°, 4.0 mm thick at the outer edge and 44.5 mm at the inner. Its top sits 0.3 mm below the floor, with four Ø 12 mm, 2.3 mm deep recesses for the case feet. A self-adhesive Ø 40 mm steel disc sits flush in a 1.0 mm pocket, about 0.75 mm from the floor magnets. Four feet go under each wedge. Print its STL top-face down, 20% infill, without supports. See [feet and tenting installation](https://github.com/milindmadhukar/keygen/blob/main/INSTRUCTIONS.md#feet-and-tenting).
- **Phone stand:** a magnetic phone stand tents a half instead of the wedge, with a 40 mm steel disc stuck on its pad; the floor magnets hold to it. Nothing on the floor stands within 31 mm of the magnets' centre, so a MagSafe-size pad sits flat.

## Files and assembly

[`tools/gen_case.py`](https://github.com/milindmadhukar/keygen/blob/main/tools/gen_case.py) generates printable bottom, top and wedge STL/STEP files in `case/` and checks the fit of board, plate, electronics, keycaps and foam. [`tools/gen_plate.py`](https://github.com/milindmadhukar/keygen/blob/main/tools/gen_plate.py) generates `pcb/plate/keygen-plate.kicad_pcb` and plate Gerbers; [plate ordering settings](https://github.com/milindmadhukar/keygen/blob/main/case/plate/PLATE.md) are provided. Both use [`tools/case_geometry.py`](https://github.com/milindmadhukar/keygen/blob/main/tools/case_geometry.py) to follow PCB positions. [`tools/render_case.py`](https://github.com/milindmadhukar/keygen/blob/main/tools/render_case.py) generates case views.

The OLED lead, PCB standoffs and switch pads go in before plate foam, plate and switches. Seat the unit on lower gaskets, place upper gaskets, connect the OLED in the top frame and close it with the screws. Full sequence: [[10 - assembly & build guide#Case assembly]].
