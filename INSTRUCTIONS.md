# Keygen build guide

How to build Keygen from nothing: the parts, the order to get them in, then soldering, flashing and
closing the case. Every part is hand-soldered. Read the parts list and [The plan](#the-plan) first:
the plate and the case are made to fit parts you buy, so the order matters. This is how the one
Keygen was built, by a first-time solderer; the notes marked **What happened** and the
[Build log](#build-log) at the end record what went wrong and how it was fixed.

![Keygen, both halves](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-hero.jpg)

## Parts list

Counts are for the whole keyboard (two halves). Stores, links, prices and spares are in the
[shopping checklist](bom/CHECKLIST.md); the specs are in the [parts list](plan/bom.html).

### Electronics

| Part | Count | Remarks |
| :--- | ---: | :--- |
| Keygen PCB, left and right | 1 + 1 | Bare boards, black mask; settings in [`fab/ORDER.md`](fab/ORDER.md) |
| nRF52840 SuperMini | 2 | nice!nano v2 clone, socketed on the back |
| Round-hole female header + machined male pins | 4 rows of 12 each | Controller sockets, cut from 1×40 strips |
| SK6812MINI-E LED | 66 | Reverse-mount, one per key; buy spares |
| 1N4148W diode, SOD-123 | 68 | One per key and per encoder switch |
| Kailh hotswap socket (CPG151101S11) | 66 | |
| AO3401A P-MOSFET, SOT-23 | 2 | Battery switch |
| 1 MΩ resistor, 1206 | 2 | Battery switch gate |
| 22 µF capacitor, 16 V X7R, 1206 | 4 | LED rail |
| 10 µF capacitor, 1206 | 4 | Battery rail and last LED |
| Thin insulated wire (wire-wrap or 30 AWG) | 100 mm | The LED supply and data bypass ([LED supply](#led-supply-and-data-buffer)) |
| 330 Ω resistor, 0805 | 2 | Beside the first LED |
| 100 nF capacitor, 0805 | 2 | At the buffers; the LED footprints stay empty |
| SK12D07VG5 right-angle slide switch | 2 | Power switch |
| 6 × 6 × 5 mm tact switch | 2 | Reset button |
| JST-PH side-entry connector (S2B-PH-K-S) | 2 | Battery connector |
| EC11 encoder with switch, 20 mm D shaft | 2 | |
| M7 × 0.75 nut and washer | 2 | Encoder to top frame; from a WH148 potentiometer |
| 1×5 right-angle male header, 2.54 mm | 2 | Encoder header, cut from a 1×40 strip |
| Female–female jumper wire, 2.54 mm | 10 | Five per encoder lead |
| Male–female jumper wire, 2.54 mm | 8 | Four per OLED lead, each cut in two: female ends to the board, male ends to the OLED |
| 0.96 in. I2C OLED, pins GND VCC SCL SDA | 2 | Not a module with GND and VCC swapped |
| LiPo KP 357090P (3.5 × 70 × 90 mm) | 2 | With protection board, bare leads |
| 1S 3.7 V protection board, 3 A | 2 | Only for a cell without its own |
| JST-PH 2.0 plug with wires, 2-pin | 2 | To the cell leads or P+ / P−; heat-shrink each joint |

### Switches, keycaps and knobs

| Part | Count | Remarks |
| :--- | ---: | :--- |
| Akko V3 Lavender Purple Pro switch, 5-pin | 66 | |
| DSA keycap, 1u | 52 | Blank PBT, smoke translucent |
| DSA keycap, 1.25u | 14 | |
| Aluminium knob, 17 × 13 mm, 6 mm D bore | 2 | |

### Plate, case and foam

| Part | Count | Remarks |
| :--- | ---: | :--- |
| Switch plate, 1.5 mm black PETG | 1 + 1 | 3D-printed ([Switch plates](#switch-plates)) |
| Case, PETG: bottom shell and top frame | 2 + 2 | 3D-printed |
| Poron ring switch pad, 0.5 mm | 66 | Pre-cut pack of 120; on the PCB round each switch |
| EVA foam: 2 mm plate foam, 5 mm case foam | 2 + 2 pieces | Cut from A4 sheets |
| Poron gasket strip, 12 × 4 × 3 mm | 32 pieces | Cut from 80 × 4 × 3 mm strips |
| M2 × 3 mm brass standoff, female-female | 10 | PCB front, one per mounting hole |
| M2 shim, 2 × 5 × 0.5 mm (DIN 988) | 10 | Under each standoff |
| M2 × 5 mm button-head screw (ISO 7380) | 10 | Up through the PCB into the standoffs |
| M2 × 3 mm heat-set insert, 3.5 mm OD | 16 | |
| M2 × 16 mm socket-head screw (ISO 4762) | 16 | |

### Feet and tenting

| Part | Count | Remarks |
| :--- | ---: | :--- |
| Silicone bumper, 8 × 3 mm | 16 | 8 without the wedges |
| Round steel plate, 40 mm, self-adhesive | 2 | Flush in a pocket in each wedge |
| 3D-printed tenting wedge | 2 | Optional |
| Neodymium disc magnet, 10 × 3 mm, N35 | 8 | Four per floor |
| USB-A to 2 × USB-C cable | 1 | Optional: both halves from one port |

## Tools

- **Soldering iron**, temperature-controlled (300–350 °C; 320 °C for the LEDs), with a 1–1.6 mm
  chisel or bevel tip
- **Solder and flux:** 0.5–0.6 mm flux-core solder, no-clean flux paste in a syringe, desoldering
  wick, heat-shrink tubing
- **Glue and marking:** superglue for the connector plugs, hot glue for the floor magnets, a paint pen
- **Fine-point straight tweezers**, flush cutters, small sharp scissors
- **Multimeter:** continuity, diode mode, voltage, and current for the charge and sleep checks
- **Calipers**, for the OLED module, the controller sockets and the knobs
- **Shaft cutting:** a fine hacksaw or cutting disc, pliers and a small file
- **Kapton tape**
- **Cleaning:** isopropyl alcohol (90 % or more) and an old toothbrush
- **Magnifier** for every surface-mount joint: a headband loupe, or a phone camera at 2–3× zoom
- A USB-C cable and a computer, to flash and test
- **Hex keys:** 1.3 mm (button heads) and 1.5 mm (case screws); an iron tip or heat-set tool for the
  inserts
- **Thin double-sided tape** for the battery and the plate foam: tissue tape, 0.3 mm or less, not
  foam tape
- A keycap and switch puller
- A craft knife and a steel ruler, to cut foam by hand

## Introduction

### What you are building

Two halves, built the same way. Each is a stack, from the bottom:

1. A 3D-printed **bottom shell**, with the battery and the 5 mm case foam in it.
2. The **PCB**, most parts on its underside, a foam ring round each switch and five brass standoffs
   on its front.
3. A 3D-printed **switch plate** resting on the standoffs and holding the switches, with
   2 mm foam taped under it.
4. A 3D-printed **top frame**, screwed to the bottom shell.

The plate-and-PCB unit floats on foam gasket strips between the shell and the frame.

![The case layers, exploded: bottom shell, case foam, standoff screws, PCB, switch pads, shims and standoffs, plate foam, gasket strips, plate and top frame](https://github.com/milindmadhukar/keygen/releases/download/media/render-case-exploded.png)

*One half, exploded: bottom shell, case foam, PCB, switch pads, standoffs, plate foam, gaskets,
plate and top frame.*

### What goes where

Everything sits on the back of the PCB except the switches and the OLED lead's joints. The encoder and
the OLED module are held in the top frame and plug into the PCB. The right half is the left half
mirrored.

![Which side each part goes on, left half from the front and from the back](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-overview.png)

*The left half from the front and the back, each part type in its own colour.*

### Words used here

- **Front** is the switch side of the PCB. **Back** is the other side, with two large pads per key
  for the hotswap sockets.
- **Left and right.** Left-half parts are numbered 1xx, right-half parts 2xx (Q101 on the left is
  Q201 on the right). This guide gives the left reference first. To tell the bare boards apart, lay
  them front up: the left half has its encoder opening and OLED holes along its right-hand (inner)
  edge, the right half along its left-hand edge.
- **Through-hole** parts have legs that go through the board; solder them on the opposite side and
  trim the legs. **Surface-mount (SMD)** parts sit on pads on one side.
- **References** (Q101, D107, H102) name each part's place on the board. The silkscreen is artwork
  and prints only a few; the assembly maps show all of them.

### Assembly maps

Each map shows one side of one half with every reference and pad number. The back maps are drawn as
the board lies when turned over, so they match what you see. Find each part on its map before you
solder it. Click a map for full size.

| Half | Back | Front |
| :--- | :---: | :---: |
| Left | <a href="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-left-back.png"><img src="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-left-back.png" alt="Left half, back" width="340"></a> | <a href="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-left-front.png"><img src="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-left-front.png" alt="Left half, front" width="340"></a> |
| Right | <a href="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-right-back.png"><img src="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-right-back.png" alt="Right half, back" width="340"></a> | <a href="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-right-front.png"><img src="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-right-front.png" alt="Right half, front" width="340"></a> |

The power parts beside each controller, enlarged:

![The power parts of both halves seen from the back, with their references](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-power.png)

The same maps are in the printed reference,
[`keygen-reference.pdf`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-reference.pdf),
on A4 in black and white: each half's key layout, the case footprint and the back of the board at
1:1, the power parts and each part type close up, the keymap, the key matrix and parts lists to tick
off. Print it at 100 % ("Actual size") and check its 100 mm ruler.

## The plan

Most things can be ordered on day one. The switch plate and its foam wait for the OLED modules; the
case and its foam wait for the controller sockets, their pins and the OLED modules. Soldering needs
neither, so the boards can be built and tested while the plate and case are made.

| When | Do |
| :--- | :--- |
| Day one | Print the [fit test](#fit-test). Order the PCBs and every part above, overseas parts and PCBs first |
| OLED modules arrived | [Check one](#switch-plates), then have the plates cut and cut the plate foam |
| Sockets, pins and OLED modules arrived | [Measure them](#case), then print the case and cut the case foam |
| PCBs and electronics arrived | Solder and test both boards: [Inspect the board](#inspect-the-board) to [Encoder and matrix test](#encoder-and-matrix-test) |
| Boards tested; OLEDs, standoffs, switch pads arrived | [OLED lead](#oled-lead), [Standoffs](#standoffs), [Switch pads](#switch-pads) |
| Plates and plate foam ready | [Plate foam and plate](#plate-foam-and-plate), [Switches](#switches) |
| Case and case foam ready | [Heat-set inserts](#heat-set-inserts) to [Feet and tenting](#feet-and-tenting) |

Every file to order, print or cut is in the
[build release](https://github.com/milindmadhukar/keygen/releases/tag/build). Take all of them from
the same release, so the plate, foam and case match.

## Order and make the parts

### Fit test

Print [`keygen-plate-print.pdf`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-plate-print.pdf)
at 100 % ("Actual size") on A4. Measure its 100 mm ruler; if it is not exactly 100 mm, reprint.
Rest your hands on it and check the thumb cluster and the knob positions.

### PCBs

Two orders of 5, one per half, bare boards, black mask:
[`keygen-left-gerbers.zip`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-left-gerbers.zip)
and [`keygen-right-gerbers.zip`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-right-gerbers.zip).
Order-form settings and the DFM report checks are in [`fab/ORDER.md`](fab/ORDER.md).

### When the parts arrive

- **OLED modules:** the pin order printed on the module is GND, VCC, SCL, SDA.
- **Batteries:** look for a protection board under the tape at the lead end. A cell without one
  gets the separate 1S board: cell leads to B+ and B−, the JST-PH plug's wires to P+ and P−, the
  board taped flat with Kapton across the cell's lead end. Then measure the cell with its board:
  the bay takes up to 70 × 96 mm and 5 mm thick. If yours is smaller, set `BATTERY_W` and
  `BATTERY_L` in [`tools/case_geometry.py`](tools/case_geometry.py) and run `tools/regen.py` before
  printing the case.
- **Battery connectors:** side-entry (S2B-PH-K-S), the opening facing sideways, not up.
- **Encoders:** check it is the HongYan EC11H-7CE20P1ZD20F10 version
  ([datasheet index](docs/datasheets/README.md)): a D-flat shaft (not round or knurled), about
  20 mm (not 15 or 25). Its drawing gives 20 ± 0.3 mm above the 6.5 mm body, a D flat along the top
  10 mm, 6 mm across.
- **Knobs:** measure with calipers **A**, from the bottom edge to the inside of the top where the
  shaft stops, and **B**, how far the plastic hub's bottom face is set up inside from the bottom
  edge. The case assumes A = 11.0 mm and B = 2.0 mm. Set `KNOB_DEPTH` and `KNOB_HUB_UP` in
  [`tools/case_geometry.py`](tools/case_geometry.py) to your values and run `tools/regen.py`; the
  shaft to cut (`ENC_SHAFT_CUT`) is printed by `python3 tools/case_geometry.py`. The case does not
  change.
- **Encoder shafts:** with A = 11.0 and B = 2.0 mm, keep **19.0 mm** of shaft above the body
  (`python3 tools/case_geometry.py` prints it as "shaft to keep above the encoder body"). Measure
  from the body's top face to the tip and cut off only the excess: 1.0 mm from a 20 mm shaft,
  nothing from 19 mm or less.
  1. Print the [test coupon](docs/encoder-mount.md#test-coupon) and dry-fit the encoder, washer,
     nut and knob on it **before cutting**: the knob's D bore must land on the flat, and the pushed
     knob must clear the nut.
  2. Tape the body against filings and hold the shaft so it cannot turn in the encoder.
  3. Cut with a fine hacksaw or disc, file the end flat with a small chamfer, and dry-fit the knob
     again.

### Switch plates

**When:** once the OLED modules have arrived.

The plate window and the top frame's OLED mount follow the
[GME12864-11 drawing](https://robu.in/wp-content/uploads/2019/12/GME12864-11.pdf) (p. 5). Take
sizes from the drawing, not calipers:

| Feature | Size (mm) | Position |
| :--- | :--- | :--- |
| Board | 27.5 × 27.8 × 1.2 | ±0.5 along the pins, ±0.2 across |
| Mounting holes (4) | Ø 2.0 | 2.0 in from each edge |
| Pin row | | 1.5 from one edge |
| Glass panel | 26.7 × 19.26 × 1.6 (with tape) | 4.27 from pin edge and far edge, ±0.2 |
| Lit area | 21.744 × 10.864 | 6.37 from pin edge |

On the delivered module, check two things: the label reads GND, VCC, SCL, SDA, and the board and
glass together are no thicker than 2.8 mm. For a different module, update the `OLED_*` values in
[`tools/case_geometry.py`](tools/case_geometry.py) from its drawing and run `tools/regen.py` (see
[Building from source](notes/17%20-%20building%20from%20source.md)) before using the plate, case or
foam files.

Then print the plates in black PETG, 1.5 mm, solid, flat as they lie: two pairs, one with 13.9 mm
switch cut-outs (one hole through a tab) and one with 14.0 mm (two holes), with the files and
settings in [`PLATE.md`](case/plate/PLATE.md#printing-the-plates). Keep the pair a switch clicks into
without force and stays in. Printing two pairs costs less than a reprint when there is no printer
at hand for a test strip.

### Foam

**When:** the plate foam with the plates, the case foam with the case. Neither goes in until the
board is soldered.

Four different 1:1 DXFs, in millimetres, each seen from above. Send each to the laser cutter with
its material and thickness:

| Cut file | Material | Goes |
| :--- | :--- | :--- |
| [`keygen-left-plate-foam.dxf`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-left-plate-foam.dxf) | 2 mm EVA | Under the left plate |
| [`keygen-right-plate-foam.dxf`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-right-plate-foam.dxf) | 2 mm EVA | Under the right plate |
| [`keygen-left-case-foam.dxf`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-left-case-foam.dxf) | 5 mm EVA | Left bottom-shell floor |
| [`keygen-right-case-foam.dxf`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-right-case-foam.dxf) | 5 mm EVA | Right bottom-shell floor |

- **Sheets:** each piece is about 161 × 127 mm, so one A4 sheet holds a left and a right piece
  side by side, turned with the 127 mm sides along the 297 mm edge. One 2 mm sheet and one 5 mm
  sheet make a full set.
- **For the laser shop:** CO2 laser, EVA foam (no chlorine, safe to laser). Each contour is one
  closed polyline; the holes are on layer `CUTOUTS` and the edge on `OUTLINE`: cut `CUTOUTS`
  first, so the piece does not move before its holes are cut. Cut on the line, with no kerf
  offset: the clearances allow for the 0.2–0.3 mm the beam takes. Several fast, low-power passes
  with air assist keep the 5 mm foam from melting at the edges.
- **By hand:** the matching `.svg` files have physical millimetre dimensions. Print one at 100 %,
  tape it to the sheet and cut along the lines with a craft knife and steel ruler. Keep each piece
  the right way up as drawn: they are not symmetrical.
- **Switch pads:** the Poron rings come pre-cut. Use 33 per half, one round each switch on the PCB
  ([Switch pads](#switch-pads)).
- **Gasket strips:** cut the Poron strips across into 12 mm pieces, 16 per half: one below and one
  above each of the plate's eight edge tabs.

### Case

**When:** once the controller sockets, their pins and the OLED modules have arrived.

1. With calipers, measure the plastic body of a female socket strip and the plastic carrier of the
   male pin strip, then push the pins into the socket and measure the stack. The case is set for a
   2.7 mm socket body on brass shoulders that stand 0.32 mm proud of the board, and a 1.7 mm
   carrier: 4.72 mm from the board to the controller. If yours differ, set `SOCKET_H` (body and
   shoulders) and `PIN_CARRIER_H` in [`tools/gen_schematic.py`](tools/gen_schematic.py) and run
   `tools/regen.py` before printing.
2. Check the OLED module as in [Switch plates](#switch-plates): the top frame holds its glass.
3. Print [`keygen-left-bottom.stl`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-left-bottom.stl),
   [`keygen-right-bottom.stl`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-right-bottom.stl),
   [`keygen-left-top.stl`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-left-top.stl) and
   [`keygen-right-top.stl`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-right-top.stl)
   in PETG, 0.2 mm layers, 90 % infill, no supports: bottom shells floor-down, top frames
   deck-down. The top-frame STLs lie right side up, so a printing service needs them turned over
   (180° about X) before upload, or it prints them with supports.

For a Bambu Lab X1E,
[`keygen-case.3mf`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-case.3mf)
is a Bambu Studio project with the four parts on four plates, sliced for the 0.4 mm nozzle with
Generic PLA on the textured PEI plate (5 walls, 90 % infill): about 9 hours and 300 g. Open it,
check each plate, and send it from there.

The optional tenting wedges can come later:
[`keygen-left-wedge.stl`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-left-wedge.stl)
and [`keygen-right-wedge.stl`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-right-wedge.stl),
PETG, 0.2 mm layers, 20 % infill, top face down as the STLs lie, no supports.

> [!NOTE]
> The fits are close: 1.0 mm from the plate edge to the wall, 0.5 mm round each gasket tab.
> Calibrate the printer's flow and dimensions first, and try the plate in each bottom shell before
> setting the inserts: sand a tight wall or pocket rather than forcing the plate. 

---

## Inspect the board

- Tell the front from the back and the left half from the right ([Words used here](#words-used-here)).
- Check the 33 LED cut-outs are milled cleanly and nothing is bridged.
- With the multimeter, check for no short between B+ (VBAT), the LED rail (LED_VDD) and GND.

> [!WARNING]
> Keep the battery unplugged whenever you solder. Clean off flux with isopropyl alcohol as you go.

---

## Small surface-mount parts

Their real sizes, smallest pin spacing first:

| Part | Package | Body (mm) | Legs | Per half |
| :--- | :--- | :--- | :--- | ---: |
| AO3401A MOSFET | SOT-23 | 2.9 × 1.3 | 3: two on one side, one opposite | 1 |
| 330 Ω resistor, 100 nF capacitor | 0805 | 2.0 × 1.25 | 2 ends | 2 |
| 1N4148W diode | SOD-123 | 2.7 × 1.6 | 2, pads 2.4 mm apart | 34 |
| Resistor and capacitors | 1206 | 3.2 × 1.6 | 2 ends | 5 |

The board also has footprints for a TPS61023 boost (SOT-563, 1.6 mm square, six legs 0.5 mm
apart), its inductor and resistors, and an SN74LV1T125 buffer (SOT-23-5). This build leaves them
out; see [LED supply and data buffer](#led-supply-and-data-buffer).

### Practise first

The PCB order brings five boards per half and the build uses one of each. On a spare board, solder
five or six diodes, an 0805 resistor and a SOT-23. The shopping list has spares (12 diodes,
8 MOSFETs, 23 of the 330 Ω resistors). Move to the real board once the practice joints look right
under the magnifier.

### How to solder each one

1. Tape the board flat to the bench with Kapton, back up. Work in good light, with the magnifier.
2. Flux the pads. Melt a small blob of solder onto **one** pad.
3. Set the part on its pads with the tweezers, the right way round, hold it down, and touch the
   iron to the blob for a second. That joint holds the part.
4. Check under the magnifier that every leg sits on its pad. If not, reheat the blob and nudge it.
5. Solder the other legs: iron on pad and leg together, then feed solder in where they meet. Last,
   go back over the first joint.
6. A good joint is shiny and slopes from the pad up the leg. Remove a bridge with fresh flux and
   the wick.
7. Clean off the flux with isopropyl alcohol and the toothbrush, and look again.

---

## Battery switch

On the back, beside the controller's footprint (see the [power map](#assembly-maps)).

- AO3401A P-MOSFET **Q101 / Q201**, between the controller and the power switch. It fits one way:
  the lone leg on one side, two on the other. Tack the lone leg first, then the other two.
- 1 MΩ resistor **R101 / R201**, below it.

The through-hole power switch beside them goes on with the battery connector.

![MOSFET close-up](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-mosfet.png)

![Resistor close-up](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-resistor.png)

---

## LED supply and data buffer

As designed, a TPS61023 boost (**U102 / U202**, SOT-563) makes a 5 V LED rail from the battery,
enabled from P0.08, and an SN74LV1T125 buffer (**U103 / U203**) drives the LED data at that rail. On
this build neither worked, and the keyboard runs with two wires instead: the LEDs straight off the
battery rail, and the data straight from the controller. Build it that way from the start.

**Fit these**, on the back:

- 22 µF capacitors **C101, C104 / C201, C204** and 10 µF capacitor **C103 / C203**, in the group
  between the battery connector and the board edge (on the right half the group is turned half a
  turn and sits higher).
- 100 nF capacitor **C102 / C202** and 330 Ω resistor **R105 / R205**, beside the first LED
  (LED101 / LED201).
- 10 µF capacitor **C105 / C205**, beside the last LED.

**Leave out** the boost **U102 / U202**, its inductor **L101 / L201**, the resistors
**R102–R104 / R202–R204** and the buffer **U103 / U203**. The footprints beside each LED
(**C111–C143 / C211–C243**) stay empty too.

**Then fit the two bypass wires**, each a short length of thin insulated wire, laid flat and
soldered to the pads:

1. **Supply:** from **C103 / C203 pad 1** (VBAT, the battery after the power switch) to
   **C101 / C201 pad 1** (LED_VDD). The LED rail is now the battery, 3.0–4.2 V, or the charger's
   output on USB.
2. **Data:** across the buffer's footprint, from **U103 / U203 pad 2** (LED_DIN, from P0.06) to
   **pad 4** (LED_DY, on to R105 / R205 and the first LED).

![LED boost close-up](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-boost.png)

![LED data buffer close-up](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-buffer.png)

With the bypass, P0.08 no longer switches the LED supply: the LEDs are powered whenever the half is,
and 33 dark LEDs draw about 33 mA from the battery. The firmware still turns the lighting off on
battery and when idle, but that standing draw empties a full 4000 mAh cell in about five days.
Switch the half off when it is not in use, or use it on USB.

> [!NOTE]
> **What happened.** The boost was soldered on both halves, three spares went in the attempts, and
> none switched: with 3.3 V on its enable and 3.95 V at its input, its output read 0.19 V. Reflowing
> did not help, and whether the cause was a ground joint under the 0.5 mm-pitch chip or heat damage
> was never settled. The boosts came off and the supply wire went in on both halves. The left
> buffer then passed no data even with the rail live, so it was lifted off and its pads 2 and 4
> wired together. After that every LED on both halves lit. The data straight from the controller works because the rail is now at battery
> voltage, not 5 V, so the controller's 3.3 V data clears the LEDs' 0.7 × VDD input threshold.

> [!WARNING]
> Ceramic capacitors carry no marking. Keep each value in its labelled bag and take it out only as
> you place it.

---

## Battery connector, reset button and power switch

All three are through-hole: place them on the back and solder them on the front.

- JST-PH side-entry connector **BT101 / BT201**, turned to match its outline on the map.
- 6 mm reset button **SW191 / SW291** (labelled GENERATE), above the battery connector.
- SK12D07VG5 slide switch **SW190 / SW290**, at the top edge, body flat on the board, knob out over
  the edge. Solder the three pins and the two mounting tabs, then trim them flush on the front.
  Pad 3 is unconnected.

![Battery connector close-up](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-battery.png)

![Reset button close-up](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-reset.png)

![Power switch close-up](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-slide-switch.png)

---

## Controller

The controller (**U101 / U201**) plugs into sockets on the back. It sits chip and USB-C away from
the PCB.

1. Before soldering, check the SuperMini with the multimeter at **B+** (pad 13), **GND** and **VCC**
   (pad 16). On USB, VCC must read 3.3 V; reject a board that shows about 4.7 V there. Check that
   `INFO_UF2.TXT` on its drive shows a nice!nano-compatible bootloader.
2. Check its **BOOST (BI-PROG) link is open**. The charger then runs at its stock 100 mA; bridged,
   it reaches about 100 °C.
3. Cut two 12-pin lengths of the female socket strip and two of the round male pins. Push the
   socket strips into the footprint from the back, the male pins into the sockets, and lay the
   controller on the pins.
4. Seat the controller chip and USB-C away from the PCB, the USB-C end at the board's top edge (the
   map marks it USB).
5. Solder the pins to the controller, then turn the board over and solder the socket strips on the
   front. Lift the controller out and check every joint.
6. Check the USB-C end overhangs the board's top edge by 1 mm.

Keep the pins' plastic carrier on, between the socket and the controller.

> [!WARNING]
> Seated chip-side down, the pinout is mirrored and the battery lands on a GPIO.

> [!NOTE]
> **What happened.** An early draft of this guide said to bridge the charge-boost pads for faster
> charging. Bridged, they measured about 1.65 kΩ on PROG, which sets about 600 mA, and both
> chargers ran near 100 °C within a day. The bridges came off; both halves charge at the stock
> 100 mA. A full controller seat matters too: the left half's row 0 ghosting cleared, for a while,
> when its controller was pushed fully home in its sockets ([Troubleshooting](#troubleshooting)).

---

## Bring-up

1. Flash the firmware ([Flashing](#flashing)) and check that the half shows up over USB.
2. **Protection board.** Check the cell has one, its own or the separate 1S board
   ([When the parts arrive](#when-the-parts-arrive)).
3. **Battery polarity.** With the multimeter, confirm the red wire lands on the PCB's **+** pad
   before plugging in. Swap the crimps if it does not.
4. Plug the battery in and check that the slide switch turns the half on and off. Leave the switch
   on while charging. Switched off, the battery MOSFET's body diode still conducts, so check the
   polarity even then.
5. **LED supply, before any LED goes on.** With the battery plugged in and switched on, measure
   the LED rail at C101 / C201 pad 1 against GND: it must read the battery voltage, 3.0–4.2 V
   (about 4.2 V on USB). Near 0 V, check the supply bypass wire.
6. **Charge current.** With the meter in series with the battery and USB plugged in, confirm about
   **100 mA**. An empty 4000 mAh cell takes about forty hours. With no battery fitted, the keys,
   OLED and Bluetooth run from USB, but the lighting has no supply.
7. **Lead length.** Measure the battery lead from the pouch to the end of the plug. It runs about
   50 mm in the case, from the bay to **BT101 / BT201**. Under about 80 mm, plug it in before
   taping the cell down ([Battery](#battery)).

> [!WARNING]
> JST-PH packs come wired both ways round, and a reversed battery kills the controller. Check the
> polarity every time, and unplug the battery again before you solder anything else.

---

## LEDs

SK6812MINI-E **LED101–LED133 / LED201–LED233**, reverse-mount: placed on the back, upside down,
lit side down through the cut-out so it shines out of the front.

![LED close-up](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-led.png)

1. Turn each LED so its cut corner (GND) sits on pad 1.
2. Iron at 320 °C, plenty of flux, 2–3 seconds per pad. Tin one pad, place the LED in its cut-out,
   reheat the tinned pad, then solder the other three. Kapton tape keeps neighbouring pads clean.
3. Solder them in number order, about six at a time, battery unplugged. Then, with the LED test
   build on the controller, plug in the battery and USB: each new LED must light before you go on.
   Unplug the battery again before soldering.
4. With all 33 on, flash the normal build. SYS + `A` toggles the lighting; on battery it stays off
   until SYS + `Z` allows it.

> [!NOTE]
> Data passes from LED to LED in number order, LED101 first, so one bad joint darkens every LED
> after it. Test as you go.

---

## Diodes

1N4148W **D101–D134 / D201–D234**, SOD-123, on the back. **D107 / D207** is the encoder's, beside
its opening.

![Diode close-up](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-diode.png)

The silkscreen draws each diode with a bar at the cathode end, pad 1: the diode's band goes over
that bar. Work one row of keys at a time:

1. Melt a small blob onto pad 1 of every footprint in the row.
2. Take one diode at a time from its tape, check the band under the magnifier, hold it on its pads
   band towards pad 1, and touch the blob. Do the whole row.
3. Solder every pad 2 along the row, then go back over every pad 1.

Nothing comes through to the front.

**Test each diode** before the hotswap sockets go on, meter in diode mode, red probe on pad 2,
black on pad 1 (the band end):

| Reading | Probes swapped | Meaning |
| :--- | :--- | :--- |
| 0.5–0.7 V | OL | Good |
| OL | 0.5–0.7 V | Diode backwards |
| OL | OL | Open joint |
| Near 0 V | Near 0 V | Bridge across the pads |

---

## Hotswap sockets

Kailh sockets on the back, one per switch position (33).

![Hotswap socket close-up](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-socket.png)

Tack one pad while holding the socket flat, solder the other pad fully, then finish the first. Use
plenty of solder: both joints should be concave, as the socket takes the force of every switch
insertion.

Before soldering any, push one switch into one loose socket: its two metal pins must grip. Kailh
makes a near-identical socket for Choc switches (PG1350), which does not take MX pins.

> [!NOTE]
> **What happened.** The bag on hand was labelled CPG151101S11 (MX) but held 70 Choc sockets. A
> fresh pack of 80 Kailh MX sockets came from Meckeys, and all 66 were soldered on 26 November.

---

## Encoder and matrix test

A 1×5 right-angle header in **J102 / J202** on the **back**, beside the encoder opening.

![Encoder header close-up](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-encoder.png)

1. Cut a 1×5 piece from the right-angle header strip. Solder it into J102 / J202 from the back,
   pins flat and pointing **away from the thumb keys**, and trim the pins flush on the front.
2. Glue the plug ends of five female–female jumper wires side by side into one 5-pin plug with a
   thin smear of superglue. Cut the wires **100 mm** from the plug, strip 2 mm, and solder each to
   its encoder terminal, heat-shrink over each joint:

   | J102 / J202 pin | Encoder terminal | Net |
   | ---: | :--- | :--- |
   | 1 (square pad, outer end) | A | `ENC_A` |
   | 2 | C (middle of three) | `GND` |
   | 3 | B | `ENC_B` |
   | 4 | S1 | `COL6` |
   | 5 | S2 | `K06` (to the diode) |

3. The plug is not keyed: mark pin 1 on it and beside the header with a paint pen. Check each wire
   with the meter from plug to terminal. A and B swapped only reverses the rotation; C, S1 or S2 in
   the wrong place leaves the encoder dead.
4. Plug the lead in. Short each socket's two contacts with tweezers and check the key registers
   (ZMK Studio on the left half, or a key tester such as
   [keyboard-test.space](https://keyboard-test.space)).
5. Turn and press the encoder. Left: scroll, and play/pause (double tap: middle click). Right: volume and mute.
   If one turns the wrong way, A and B are swapped: swap the wires, or swap `a-gpios` and
   `b-gpios` in that half's overlay (the right half's lead was rewired on this build, and its
   overlay swapped to match).
6. Unplug the lead.

The OLED lead, standoffs and switch pads come next; none needs the plate.

---

## OLED lead

**When:** once the board passes the tests above and the OLED modules have arrived. This is the
last soldering on the board: do it before the switch pads, which a hot iron melts.

![OLED connection close-up](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-oled.png)

The OLED connects to **J101 / J201** by a four-wire lead in two halves that plug together **under
the PCB**, in the case foam's encoder bay. Nothing stands on the front of the board under the
module.

1. Check the pin order printed on the module is GND, VCC, SCL, SDA, the same as the footprint. If
   the module came with a header soldered on, remove it: clip the plastic bar off with flush
   cutters, heat each pin and pull it out with tweezers, and clear the holes with wick.
2. **Board side.** Cut four jumper wires with **female** Dupont ends, ideally four colours, long
   enough to reach from J101 / J201 to the encoder opening with some slack. Push the bare ends into **J101 / J201 from the back** and solder them on the front,
   the joints trimmed and kept low: the plate foam sits 1.5 mm above them.
3. **Module side.** Cut four wires with **male** Dupont ends, the same colours, long enough to
   reach from the module in the top frame, through the encoder opening, to the board-side plug,
   with the frame laid beside the half. Solder
   them into the module's holes at its pin edge, from its back (the side without the glass), the
   joints trimmed to 1 mm or less.
4. **Route.** The module's wires run under the plate's web to the encoder cut-out, then down beside
   the encoder body on the side away from the thumb keys. Cut a notch in the plate foam's web where
   they cross it.
5. **Glue and mark.** Glue each set of four Dupont housings side by side into one plug with a thin
   smear of superglue, colours in the same order on both. The plugs are not keyed: mark GND on both
   with the paint pen. Reversed, the plug puts VCC and GND on the data pins.
6. With the half switched off, mate the plugs, then switch on: the boot animation and then the
   status screen should appear. The firmware sets the screen up only at boot, so a module plugged in
   while the half runs stays dark until a reset.

The module is mounted in [Encoder and OLED in the top frame](#encoder-and-oled-in-the-top-frame). Its glass sits in a pocket **1.0 mm below the top
surface**, under a 1.0 mm lip. The lip window is 23.7 × 12.9 mm, chamfered at 45° to 25.7 × 14.6 mm
at the top.

![OLED module, glass, lit area, top-frame pegs and pocket](assets/assembly-oled.svg)

![Section through the OLED, foam, switch plate and case gaskets](assets/assembly-stack.svg)

> [!NOTE]
> **What happened.** The board was designed for a right-angle header in J101 / J201 with a plug
> under the module. In the closed case that plug left about 0.2 mm under the module, pressed into
> the display's ribbon fold and cracked it: both OLEDs died soon after the case was closed. The headers
> came out and the lead above replaced them.

> [!WARNING]
> A module with GND and VCC swapped is powered backwards. Check the printed order before soldering.

---

## Standoffs

**When:** after [OLED lead](#oled-lead), all soldering done and tested;
before the switch pads and the plate.

**Per half:** five 0.5 mm shims, five M2 × 3 mm female-female standoffs, five M2 × 5 button-head
screws, and the 1.3 mm hex key.

![How to fit a shim, standoff and screw at a mounting hole, and the fitted section under the plate](assets/assembly-standoffs.svg)

1. Find the five mounting holes, **H101–H105 / H201–H205**, on the
   [front maps](#assembly-maps): plain 2.2 mm holes with bare board round them.
2. Lay the board front up near the bench edge, so you can reach under it. Put a shim centred on the
   first hole and stand a standoff on it.
3. Hold the standoff down with a finger. From the back, push a screw up through the hole and the
   shim into the standoff and turn it a few times by hand.
4. Tighten with the hex key until it stops, then a little more: snug, not hard. The shim must not
   spin and the standoff must not rock.
5. Repeat for the other four holes, then the other half.

**Nothing screws into the standoffs from above.** Shim and standoff set a 3.5 mm gap from the PCB's
top to the plate's underside; the plate's top is 5.0 mm above the PCB. The screw takes about seven
turns and stops 0.1 mm under the standoff's top. The plate rests on the standoffs, held by the
switches, and the closed case clamps its tabs between the gasket strips.

---

## Switch pads

**When:** straight after the standoffs, before the plate. No more soldering once the rings are on.

**Where:** on the **front of the PCB**, one ring round each switch, 33 per half. Never on the plate:
there the switch clips cannot catch.

**Per half:** 33 rings from the 120-piece Poron pack (0.5 mm), fine tweezers, small sharp scissors.

![Peeling a switch pad off its sheet, placing it round a switch, snipping it beside a standoff, and the section under the plate](assets/assembly-switch-pads.svg)

1. Wipe the front of the board with isopropyl alcohol where the rings go and let it dry: flux
   residue stops them sticking.
2. Lift a ring off the blue backing sheet with the tweezers by its outer edge, without stretching
   it. The side that was on the sheet goes down.
3. Line it up before it touches the board: its open middle round the five switch holes and the LED
   window, its two notches at the top and bottom of the opening (the switch-clip sides). Lower it
   and press it down all round.
4. On 7 positions per half, a corner of the ring meets a standoff's shim. Hold the ring over its
   place, see where it would ride up on the shim, snip that bite out just clear of the shim, then
   stick it down flat.
5. Check: no ring on a shim, a switch hole or an LED window, and no two overlapping.

Rings without adhesive are laid in place dry; the switches and plate foam hold them.

---

## Plate foam and plate

**When:** once the plates and plate foam are cut and the switch pads are on.

1. Tape the 2 mm EVA plate foam to the **underside of the switch plate** with a few strips of thin
   double-sided tissue tape. The cut file is drawn from above, as it lies under the plate: line up
   its cut-outs with the plate's switch, encoder and OLED cut-outs and its round holes with the
   standoff holes. Keep the small notches in each switch cut-out clear, or the switch latches will
   not clip in.
2. Set the plate foam side down on the standoffs, its standoff holes over the standoffs. It is not
   screwed down; the switches clip it to the PCB.

The 3.5 mm gap then holds **0.5 mm Poron on the PCB, 1.0 mm air, 2.0 mm EVA on the plate**.

---

## Switches

1. **Dry-fit one switch first.** Push one Akko switch through the plate into a socketed PCB and
   check: both housing clips catch the 1.5 mm plate, the switch bottom sits flat on the PCB, the
   centre post and two plastic pins enter their holes, and both metal contacts enter the hotswap
   socket. Plug the board in and check the key registers. The footprint has five holes per switch
   (3.9878 mm centre, two 1.75 mm locating, two 3.0 mm contacts, per the
   [Cherry MX mounting drawing](https://www.farnell.com/datasheets/1792245.pdf)); the plate has a
   14 × 14 mm opening over each.
2. Check each remaining switch's pins are straight, then press it through the plate into its
   socket, supporting the PCB behind the socket with your other hand. The pins are not soldered.
3. Turn the two tall 1.25u thumb switches per half 90°.

### Deep-sleep check

1. Build the firmware with `CONFIG_ZMK_IDLE_SLEEP_TIMEOUT=60000` in
   [`firmware/keygen.conf`](firmware/keygen.conf).
2. With USB disconnected, leave the half alone for a minute: the OLED goes dark and the lighting
   stays off. A key press wakes the half; turning the encoder does not.
3. Flash the normal firmware afterwards.

With the LED supply bypass the dark LEDs draw about 33 mA, so a meter in series with the battery
reads that, not the controller's own sleep current.

---

## Heat-set inserts

Lay the top frame deck-down and press the 8 M2 heat-set inserts into the blind holes in its
underside at about 230–245 °C, flush with the surface and no deeper (1.7 mm of frame covers each
hole). Let them cool.

---

## Floor magnets

Four 10 × 3 mm magnets per floor hold the wedge's steel disc and stack the halves floor to floor.
The two halves need opposite poles facing out:

1. Stack all eight magnets into one column. Slide them off the top one at a time and mark each
   one's top face with the paint pen.
2. With the bottom shell upside down, put a dab of hot glue into each of the four round pockets in
   the floor's underside and press a magnet in until it bottoms, 0.2 mm under the floor.
   **Left half: marked face out. Right half: marked face in.**
3. Glue them one at a time, away from the loose ones, with a low-temperature glue gun if you have
   one (heat weakens a magnet). Scrape any glue standing proud of the floor flush once it sets.
4. Hold the two bottom shells floor to floor, the left one flipped onto the right: they should pull
   together. A pocket that pushes back has its magnet the wrong way round.

Inside the shell, a low round boss closes each pocket and sits in a hole in the case foam.

---

## Battery

- Tape the pouch into the bay in the bottom shell's floor with thin double-sided tape, lead end
  towards the battery connector. With a short lead ([Bring-up](#bring-up)), first plug it into
  **BT101 / BT201**, holding the plate-and-PCB unit on its edge beside the shell, then lay the
  cell in its bay.
- Check the installed cell, protection board and tape before closing. At full gasket travel the
  2.9 mm gap allows a 6.1 mm battery stack (5.0 mm cell, 0.3 mm thickness tolerance, 0.5 mm
  swelling, 0.3 mm tape) and underside parts up to 2.0 mm tall. Excess solder or a thicker stack
  uses up that gap.

> [!WARNING]
> Never press, fold or puncture the pouch.

---

## Case foam

Lay the 5 mm EVA case foam on the floor of the bottom shell, round the battery in its bay and clear
of the controller, connector, switch, reset tube and OLED pins. Its opening by the encoder holds the
encoder's terminals, its lead and J102 / J202. It sits **below the PCB**, off the battery bay and
the solder joints.

---

## Encoder and OLED in the top frame

The encoder is fixed to the top frame; the plate and PCB have openings that clear it as they float.
Details are in [the encoder mount](docs/encoder-mount.md).

![Section through the encoder, frame, plate and PCB, with its five-wire lead](assets/encoder-mount-mockup.svg)

1. Check the shafts are cut ([When the parts arrive](#when-the-parts-arrive)) and the lead is
   soldered ([Encoder and matrix test](#encoder-and-matrix-test)).
2. Lay the top frame deck-down. From the underside, push the encoder's bushing into the 7.3 mm hole
   in the boss, its body between the boss's two cheeks, terminals up, and terminals A, C and B
   towards the thumb keys.
3. Turn the frame over. Add the washer and the M7 nut from above and tighten until the encoder
   cannot move in the boss, no further: the nut can crush printed PETG.
4. Press the bare shaft hard: the frame should not flex, and the switch should click.
5. **Mount the OLED.** Peel the film off the glass. With the frame face down, lower the module
   glass-down onto the **four pegs** round its pocket, one through each corner hole: the glass
   drops into the pocket under the lip and the board sits flat. Check from the front that the lit
   area is centred in the window.
6. **Fix it on the pegs:** melt each peg's tip with the iron (about 220 °C) for a second or two and
   press it flat into a rivet head over the board, or put a small dab of hot glue on each tip. Keep
   heat and glue off the glass and away from the flex cable round the far edge. The module must not
   move when pressed from the front.

---

## Plate-and-PCB unit

1. Put a 12 mm Poron strip on each of the 8 gasket ledges, pushed to the ledge's outer end.
2. Plug the battery lead into **BT101 / BT201**, leaving a loose loop: a tight lead holds the
   floating unit down on one side.
3. With the unit on its edge beside the shell and the top frame beside the unit, feed the encoder's
   plug through the plate's encoder cut-out and the PCB's opening and plug it into **J102 / J202**
   on the back. Feed the OLED module's plug the same way and mate it with the board-side plug,
   GND to GND. The frame and the unit are now joined by the two leads.
4. Lower the unit onto the strips: the controller end into its pocket behind the USB-C port, the
   power switch's knob into its slot in the top wall (open at the top; the top frame closes it),
   the encoder lead and the OLED plugs folded into the encoder bay in the foam.
5. Press the plate down near each tab: it should sink evenly on the strips and spring back, with
   nothing (a lead, a strip off its ledge) pressing on it or holding it.
6. Put a second strip on top of each plate tab.

---

## Top frame

1. **Fit the frame.** Lower the top frame onto the half, the OLED's wires lying flat under the
   plate's web, the encoder body dropping through the plate and PCB with both leads tucked below
   the PCB, and the frame's tongue in the power switch's slot above the knob. Slide the switch both
   ways: the knob must move freely. Check through the window that the module has not shifted.
2. Press the plate down near the encoder: it should move freely, the encoder touching neither plate
   nor PCB and neither lead pulling on it.
3. **Screw it shut.** Holding the parts together, turn the half over onto a folded cloth with the
   encoder shaft off its edge, so the half does not rest on the shaft. Drive the 8 M2 × 16 screws up
   through the floor's counterbores evenly, a little at a time: snug, not tight. The closed half
   should not rattle when shaken, and the plate should give a little when pressed in the middle. A
   rattle means a strip has fallen off its ledge.

---

## Keycaps, knob and final test

1. Fit the keycaps: per half, 26 × 1u and 7 × 1.25u (the two tall thumb caps turned 90°).
2. Push a knob onto each cut encoder shaft until the shaft stops inside it. Its underside sits
   **5.5 mm above the deck**, clearing the nut by 2.4 mm when clicked; its top stands 8.1 mm above
   the keycaps. Press it: it should click without touching the nut.
3. Turn both halves on together so they pair with each other. Then pair the host to Bluetooth
   profile 1: hold both 1.25u thumb keys (SYS) and hold `1` for half a second.
4. Test every key on every layer, both encoders, both OLEDs, the LEDs on USB, and the link between
   the halves on battery. The keymap is in [`firmware/README.md`](firmware/README.md#keymap).

---

## Feet and tenting

1. **Rubber feet.** Stick an 8 mm silicone bumper into each of the four shallow 9 mm recesses in the
   floor. The right half's sit further in than the left's, so the halves stacked floor to floor rest
   foot on floor, held by the magnets.
2. **Steel disc.** Press a 40 mm steel plate, adhesive side down, into the round pocket in the
   wedge's top face, flush.
3. **Wedges (optional).** Try the half on its wedge: each foot must drop into its 12 mm recess in
   the wedge's top face, and the floor magnets pull onto the disc. Stick four bumpers on the wedge's
   flat underside, near its corners.
4. **Tenting.** Set the half on its wedge, thick side towards the middle of the desk. Lift it off to
   lay the half flat on its feet or to reach the reset pinhole.
5. **Phone stand (optional).** For tenting on a magnetic phone stand instead, stick a spare 40 mm
   steel plate on the stand's magnetic pad. The floor magnets hold the half to it as they hold the
   wedge; the pad sits flat, nothing being within 31 mm of the magnets' centre.

![Keygen turned over, showing the underside of both bottom shells](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-bottom.jpg)

*The underside of both halves: feet recesses, magnet pockets and the reset pinhole.*

---

## Flashing

The firmware is three UF2 files, `keygen_left`, `keygen_right` and `settings_reset`, plus two
bring-up builds, `keygen_left-led-test` and `keygen_right-led-test`, which light every LED on their
own, on battery too, and save nothing.

To get them, open the
[Firmware workflow](https://github.com/milindmadhukar/keygen/actions/workflows/firmware.yml), pick
the latest successful run and download its `keygen-firmware` artifact (needs a GitHub account;
artifacts expire after 90 days), then unzip it. Or build them with `firmware/build.sh`
([`firmware/README.md`](firmware/README.md#building)).

1. Plug the half in over USB-C.
2. **Double-press the reset button** (GENERATE); in the case, through the pinhole in the floor. A
   drive called `NICENANO` appears.
3. Copy `keygen_left-nice_nano.uf2` to the left half or `keygen_right-nice_nano.uf2` to the right.
   The drive disconnects when done.

Once the firmware runs, SYS + `B` (left) or SYS + `N` (right) also enters the bootloader. If the
halves do not pair, flash `settings_reset-nice_nano.uf2` to both, then the normal firmware again.

## Troubleshooting

- **Half not detected over USB.** Try another cable and port. Check the controller is seated
  chip-out and fully in its sockets, and there is no short between the LED rail and GND. A
  double-press of reset should still bring up the bootloader.
- **Half does not run on battery.** Red wire on the **+** pad; battery above 3.0 V; slide switch
  on; Q101 / Q201 and R101 / R201 soldered.
- **One key does not work.** Switch fully seated, pins straight; diode present and the right way
  round; socket joints; continuity from the socket to the controller pin.
- **Several keys register at once.** A diode missing or reversed, or a row shorted to a column.
- **One row types on its own, or a whole row fires from one key.** On this build the left half's
  number row (row 0) did both: one press typed `=123=123…`, and phantom presses switched Bluetooth
  profiles. Pushing the controller fully home in its sockets cleared it for a while. Suspect a
  partly seated controller pin, or a leak through flux between the socket tails on the front, where
  ROW0 (U101 pad 7) runs beside the OLED's SCL (pad 6). Clean the tails with isopropyl alcohol and
  measure ROW0 against its neighbours on the 200 kΩ range with the OLED unplugged: a beep test
  cannot see a leak of tens of kΩ.
- **LEDs dark from one point on.** Check the first dark LED and the one before it for a bad joint
  or wrong orientation.
- **LEDs all dark.** SYS + `A` toggles them, and on battery SYS + `Z` must allow them. Measure the
  LED rail at C101 / C201 (the battery voltage), then check the data bypass across U103 / U203 and
  R105 / R205 to the first LED.
- **OLED blank.** Module pin order against the footprint (GND, VCC, SCL, SDA). 3.3 V on VCC,
  switched on through P0.13. SDA on P0.17, SCL on P0.20, address 0x3C. The screen blanks when
  idle: press a key. A module plugged in while the half runs stays dark until a reset.
- **Halves do not connect.** Both halves on and charged. Flash `settings_reset` to both, then the
  normal firmware. Pair the computer only with the left half: both halves advertise as Keygen, and
  a computer paired with the right half takes it from the left. Then reset both.
- **Pairing hangs on Linux.** If the computer sees Keygen but pairing stays "in progress", power
  the adapter off and on (`bluetoothctl power off`, `power on`), close Blueman, and pair again.

Common mistakes: a diode backwards, a battery plugged in reversed, the controller seated upside down,
bent switch pins, cold (dull or grainy) joints, and overtightened screws, which crack the PCB or the
screw bosses.

## Build log

What went wrong on this build, in order, and what fixed it. The fixes are already in the steps
above. The full story is in the [build log note](notes/18%20-%20build%20log.md).

| Date (2026) | What went wrong | Fix |
| :--- | :--- | :--- |
| 14 Nov | The 10 µF capacitor in the parts list was out of stock | Samwha CS3216X7R106K250NRI instead |
| 16 Nov | The foam measured 5.2–5.5 mm and 1.55 mm, not 5 and 2 mm | Case redrawn for the measured foam |
| 17 Nov | The SOT-563 boost, SOT-23-5 buffer and 0805 parts arrived far smaller than they looked on screen | Practice on a spare board; part sizes added to this guide |
| 20 Nov | The PCBs came by UPS: ₹2,147 duty and fees on delivery, for a US$34 order | Other couriers for imports |
| 21 Nov | Solder bridges round the LED boost's capacitors and inductor | Cleared with flux and wick; a bridge between two pads of one net left alone |
| 21 Nov | The "MX" hotswap sockets were Choc sockets | 80 Kailh MX sockets from Meckeys |
| 21 Nov | The reset button sits where fingers grip the battery plug to unplug it | Not fixed on this board: unplug with care |
| 24 Nov | The controller sat 4.72 mm under the PCB, not the 4.9 mm modelled | Case USB-C port moved |
| 25 Nov | The charge-boost bridge took both chargers to about 100 °C | Bridges removed; 100 mA charging |
| 25 Nov | Testing keys with tweezers across controller pins left Super held | Unplugged; test at the socket pads instead |
| 25–26 Nov | The LED boost never switched, on either half, after all three spares | Boost left out; battery rail wired to the LED rail |
| 26 Nov | The left LED buffer passed no data | Buffer lifted; its input wired to its output |
| 26 Nov | The test build lit only red: a saved lighting state overrode it | Test build sets its own effect |
| 26 Nov | Female jumpers would not grip the encoders' flat pins | Leads soldered to the encoders |
| 26 Nov | Pairing the computer with the right half broke the split link | `settings_reset` on both; pair only the left |
| 26 Nov | The right half's lighting lagged the left by about 200 ms | Faster split link updates in firmware |
| 26–29 Nov | Left number row ghosting | Controller reseated; see [Troubleshooting](#troubleshooting) |
| 6 Dec | No polycarbonate plate; the plate went to a print shop with no test strip possible | Two pairs printed in PETG, 13.9 and 14.0 mm cut-outs |
| 6 Dec | The foam cut files had wavy edges and slivers too thin to laser | Cut files redrawn |
| 10 Dec | Both OLEDs died: the header plug pressed into the display's ribbon | Headers out; a Dupont lead mated under the PCB |
| 10 Dec | The rewired right knob turned the wrong way | A and B swapped in the right half's overlay |
| 12 Dec | Pairing hung on the computer's Bluetooth adapter | Adapter powered off and on |

**Lessons.** Buy spares of anything fragile or tiny, and one more OLED than needed. Test-fit one of
every mechanical part (a switch in a socket, a plug under a module) before soldering a set.
Measure what arrives, before printing or cutting anything to fit it. Check a clone board's own
schematic and measure its charge current rather than trust a listing. Leave out what an iron cannot
fit: on rev 1 that meant the 0.5 mm-pitch boost.

