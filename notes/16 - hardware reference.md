---
created: 2026-10-22
name: 16 - hardware reference
tags:
  - keyboards
  - pcb
  - case
updated: 2026-12-03T18:00
---
# Hardware reference

The electronics, PCB, plate, case and silkscreen of both halves. See [[12 - final design]] for the full specification and the [build instructions](https://github.com/milindmadhukar/keygen/blob/main/INSTRUCTIONS.md) for assembly.

![Exploded view of both case halves](https://github.com/milindmadhukar/keygen/releases/download/media/render-case-exploded.png)
*Top frames, plates, foam, PCBs and bottom shells.*

## Electronics

- **Matrix:** 5 rows × 7 columns per half, COL2ROW, with a 1N4148W diode (SOD-123, on the back) per key. Each half's
  encoder push switch sits in its matrix at row 0 / column 6.
- **Controller pins:** both halves use the same pin map, with every edge pin in use. LED data is on
  P0.06 and the LED supply switch on P0.08. The OLED's I2C is on P0.17 (SDA) and P0.20 (SCL), both
  full-speed pins. The encoder is on P0.10 and P0.09, the NFC pins, set up as GPIOs in firmware.
  The full pin table is in the build plan (`plan/index.html`).
- **OLED:** a generic 0.96 in. SSD1306 module per half, held in the top frame on four pegs and
  plugged into a right-angle header in the board's 1×4 footprint (pin order GND, VCC, SCL, SDA),
  over a window in the plate. It sits over the controller's
  lower end with its header along its bottom edge, and the firmware turns the image 180°. It runs
  from the controller's switched 3.3 V output (VCC), which the firmware keeps on through P0.13.
- **Power and charging:** each half has its own LiPo and charges through its own controller's
  USB-C at about 100 mA (TP4054, its stock current, with the controller's BOOST link left open),
  about forty hours for an empty 4000 mAh cell and an hour or two for a day's use; a 1-to-2 USB-C
  cable charges both from one charger. On USB the controller and the
  OLED run from USB through the module's diode and P-MOSFET; the LED supply runs from B+, so bright
  white lighting can still draw more from the cell than the charger replaces. The battery level
  reads full while plugged in. With no battery fitted, the keys, OLED and Bluetooth run from USB
  and the lighting has no supply. Battery life has not been measured (see
  [logic audit](https://github.com/milindmadhukar/keygen/blob/main/docs/logic-audit.md)).
- **Battery switch:** the SK12D07VG5 right-angle slide switch drives the gate of an AO3401A
  P-MOSFET, which carries the battery current: source on the battery, drain on B+. A 1 MΩ resistor
  holds the gate at the source when the switch is off; the switch's pin 3 is unconnected. Leave the
  switch on while charging.
- **Battery:** a KP 357090P LiPo pouch (3.5 × 70 × 90 mm, listed 4000 mAh) with a protection board, as
  the controller has no over-discharge cut-off. It lies in a bay sunk 1.6 mm into the case floor,
  which takes up to a 70 × 96 mm cell and board with a 6.1 mm installed height envelope, under the outer
  and middle key columns, its lead end towards
  the battery connector. With a 6.1 mm installed battery stack, it clears assumed 2 mm underside
  parts by 4.4 mm at rest and 2.9 mm at full gasket travel, and stays at least 15 mm from the
  controller's antenna end.
- **LED power:** a MOSFET switch feeding a TI TPS613222A boost (SOT-23-5, fixed 5.0 V,
  4.85–5.15 V) turns B+ into the LED rail (LED_VDD), inside the SK6812MINI-E's 3.7–5.5 V over the
  whole charge. It is TI's own true-shutdown circuit (TPS61322 datasheet, section 8.3, figure 8-22):
  an AO3401A P-MOSFET from B+ to the boost's input, its gate held at B+ by 1 MΩ, pulled down
  through 100 kΩ by an AO3400A N-MOSFET whose gate is on P0.08 (ZMK's ext-power, high = LEDs on).
  On, the P-MOSFET's gate sits at B+ × 100k/1.1M, about 3.4 V of gate drive at 3.7 V, and the
  turn-on is slowed. A 100 kΩ resistor holds P0.08's line low while the controller boots or
  sleeps. With the switch off the boost has no supply, the rail sits at 0 V and the dark LEDs draw
  nothing. A 1 µH, 1210 inductor (TDK TMS322512ALM-1R0MTAA), 10 µF at the input and 2 × 22 µF at
  the output complete it, the datasheet's 500 mA parts. Its peak current limit is 1.10–2.50 A
  (1.8 A typical): roughly 0.5 A out from a 3.5 V cell at the minimum, about 0.9 A at the typical,
  against about 508 mA for full white at the firmware's 40 % cap. Above its limit the rail sags
  rather than shutting down.
- **LED data:** P0.06 drives an SN74LV1T125 single buffer beside the first LED, powered from the
  LED rail; its input threshold is 2.03 V at 5 V, so the controller's 3.3 V data drives the chain
  at 5 V, through a 330 Ω resistor into the first LED's DIN. Its inputs take 5.5 V with no supply,
  so the controller can't back-power the dark rail.
- **LED decoupling:** a 10 µF capacitor sits beside the last LED. Every LED has an optional 0805
  100 nF footprint beside it, left empty.
- **Antenna:** each controller's antenna end is kept clear of the ground fill, and the case is
  plastic.

## Parts per half

Quantities are the same on each half. See [assembly BOM](https://github.com/milindmadhukar/keygen/blob/main/fab/BOM.md) for references and soldering notes.

| Part | Per half |
|---|---:|
| nRF52840 controller (socketed, underside) | 1 |
| Akko V3 Lavender Purple Pro switch + Kailh hotswap socket | 33 |
| 1N4148W diode (SOD-123) | 34 |
| SK6812MINI-E RGB LED | 33 |
| AO3401A P-MOSFET + AO3400A N-MOSFET, SOT-23 (LED supply switch) | 1 + 1 |
| 1 MΩ + 2 × 100 kΩ resistors, 1206 (LED switch gate, LED_EN pull-down) | 1 + 2 |
| TPS613222A boost (SOT-23-5), 1 µH inductor (1210) | 1 + 1 |
| 22 µF capacitors, 1206 (boost output) | 2 |
| 10 µF capacitors, 1206 (boost input, last LED) | 2 |
| SN74LV1T125 buffer (SOT-23-5), 330 Ω resistor (0805) | 1 + 1 |
| 100 nF capacitor, 0805 (buffer; 33 optional beside the LEDs) | 1 |
| KP 357090P LiPo battery + JST-PH connector | 1 |
| SK12D07VG5 power slide switch | 1 |
| AO3401A P-MOSFET + 1 MΩ gate resistor, 1206 (battery switch) | 1 + 1 |
| 6 mm reset button | 1 |
| EC11 encoder (20 mm D shaft) + knob | 1 |
| 0.96 in. SSD1306 OLED module, I2C | 1 |

## PCB

- **Validation:** DRC with schematic parity shows 0 errors, 0 warnings, 0 unconnected items and 0 parity issues.
- **Rules:** 0.25 mm signal traces; the battery and LED supply traces 0.4–0.6 mm (0.6 mm for most of
  them) wherever clearance allows. 0.2 mm clearance, 0.15 mm minimum track, 0.2 mm
  copper-to-edge; the smallest SMD pitch is 0.95 mm (SOT-23, SOT-23-5). That is within JLCPCB's 2-layer capability.
- **Mounting holes:** no copper, tracks, vias or ground fill within 3 mm of each M2 hole on either
  face, where the shim, the brass standoff and the screw head bear on the board.
- **Routing:** Freerouting and a grid maze router lay signal tracks, straightened to 0/45/90° runs.
- **Hand soldering:** the LED supply's SMD parts keep 0.5 mm to other parts' pads and 1 mm to
  through-hole and hotswap pads; the data buffer keeps 1 mm all round. No via sits in their pads. Ground is a fill on both
  layers, joined to every pad through thermal spokes so a hand iron heats the pad rather than the
  plane. Two spokes per pad at least, one on the LED, buffer and capacitor ground pads with room
  for only one (`pcb/keygen.kicad_dru`). [`pcb-routing.png`](https://github.com/milindmadhukar/keygen/releases/download/media/pcb-routing.png) shows both copper layers.
- **Datasheet audit:** `tools/check_datasheets.py` checks the routed
  board against each part's datasheet: pinouts, orientations, nRF52840 pin restrictions, the battery
  path, antenna clearance and the current budget. The datasheets are in
  [datasheet index](https://github.com/milindmadhukar/keygen/blob/main/docs/datasheets/README.md).

## Plate and case

![Both switch plates and their cut-outs](https://github.com/milindmadhukar/keygen/releases/download/media/render-plate.png)
*Polycarbonate plates with switch, encoder and OLED openings.*

- **Gasket mount:** the plate and PCB are held together by the switches, spaced by M2 × 3 mm standoffs on
  0.5 mm shims, and touch the case only through Poron strips (12 × 4 × 3 mm, cut from 80 × 4 × 3 mm strips), one above and
  one below each of the plate's 8 tabs per half. Closing the case squeezes each strip by 1.0 mm, a third of it.
- **Plate:** clear polycarbonate, 1.5 mm, CNC-routed from sheet. 14 × 14 mm cut-outs following each key's
  rotation, an 18 × 18 mm encoder cut-out and a 29.5 × 29.8 mm OLED window per half, and the PCB's M2
  holes. Each standoff is screwed to the PCB from below with an M2 × 5 button head; nothing
  screws into it from above, and its top bears on the plate.
- **Case:** the bottom shell and top frame are screwed together from below with 8 M2 × 16 screws
  per half, up through the walls into heat-set inserts in blind holes in the top frame's underside,
  none within 15 mm of the controller's antenna end. The heads sit 4 mm up in counterbores in the
  floor; the top frame has no holes on top. The PCB top sits 15.5 mm
  above the desk and the plate top 20.5 mm.
- **Top frame deck:** level with the frame's rim, 4.0 mm above the plate top, covering the plate
  everywhere but the keycaps (1.2 mm clear of each, the windows chamfered 0.4 mm at the deck top),
  the OLED window and the encoder. The OLED window opens out towards the thumbs; the glass sits
  1.0 mm below the deck top, in a pocket under a 1.0 mm lip; the module sits on a boss under the
  deck, on four pegs through its holes, 0.5 mm clear of the floating plate's window. The encoder is fixed to the frame: its bushing passes through a
  7.3 mm hole in a Ø15 mm boss, 2.5 mm thick, two cheeks hold its body square, and its washer and M7
  nut clamp it from above. The shaft is cut 1.0 mm short so the knob's underside sits 5.5 mm above
  the deck, 2.4 mm over the nut when pushed, and its top 8.1 mm above the keycap tops.
- **Foam:** per half, the switch pads and two foam layers, the layers cut from the files in
  `case/foam/` (DXF or SVG).
  - Poron ring switch pads, 0.5 mm, ready-made: a square ring about 18 mm across with a 14.2 mm
    open middle, notched on the clip sides, one stuck on the PCB round each switch. Seven rings
    per half have a corner snipped off round a standoff.
  - EVA plate foam, sold as 2 mm and measured 1.55–1.9 mm, taped to the plate's underside, 1.1 mm
    or more above the switch pads, with the
    plate's switch, encoder and OLED cut-outs (switches 14.4 mm, notched for the switch latches)
    and holes for the pads and standoffs. Up to 3.0 mm fits.
  - EVA case foam, sold as 5 mm and measured 5.2–5.5 mm, on the case floor round the battery bay, the controller, the
    battery connector, the slide switch, the reset tube, the OLED pins and a bay for the encoder's terminals, lead and header. It sits
    2.5 mm or more below the parts under the PCB at rest and 1.0 mm at full gasket travel.
- **Openings:** a 14.2 × 9.8 mm rounded USB-C port, in front of a pocket inside the wall for the
  controller's end, and a 9 × 5.3 mm slot on the top edge for the power switch's knob, closed above
  the knob by a tongue on the top frame, with the wall thinned outside them, and a 2 mm reset pinhole in the floor with a guide
  tube up to the button.
- **Fit check:** `tools/gen_case.py` checks every case part against the PCB, the plate, the
  controller, the reset button, the battery, the OLED, the encoder, the knob
  and the keycaps at the bottom of their travel (an 18.4 mm skirt, a recessed stem and the plate
  shifted 0.5 mm in its pockets); each foam layer against the parts beside it; and a 5.5 mm cell and
  the case foam against the parts under the PCB with the stack pressed 1.5 mm down onto its gaskets.
  It finds no overlaps.

- **Printed parts:** the bottom shells have the battery bays, the gasket ledges, the counterbored
  screw holes, the USB-C and power switch openings and the reset guide tube; the top frames have the
  matching gasket pockets, blind heat-set insert holes in their underside, and a deck round the
  keycaps with an OLED window and a hole for the encoder. The floor is flat, with the reset pinhole
  and the screw counterbores.

## Silkscreen artwork

The silkscreen uses the window, KEYGEN logo, starfield, moon, serial number, GENERATE button and STMPD emblems from the cover of Martin Garrix's *Keygen*.

| Face | Artwork |
|---|---|
| Top, left | Window, KEYGEN, moon, serial |
| Top, right | Moon and STMPD emblem |
| Underside, both | STMPD, GENERATE and reset label |
| Underside, left | KEYGEN and repository address |
| Underside, right | KEYGEN REV 0.1 and designer credit |
| Both faces | Scattered stars |

The left window includes a title bar, a stacked frame and serial `5233-5131-4927-406`. Under each reset button, the label reads “press twice to flash”; double-tapping reset enters the bootloader. The left underside prints `github.com/milindmadhukar/keygen`; the right reads “DESIGNED BY MILIND MADHUKAR”.

![Silkscreen on the tops of both PCBs](https://github.com/milindmadhukar/keygen/releases/download/media/render-bare-top.png)
*The top-side artwork on both halves.*

![Silkscreen on the undersides of both PCBs](https://github.com/milindmadhukar/keygen/releases/download/media/render-bare-bottom.png)
*The underside artwork and reset labels.*

`tools/silkscreen_art.py` draws all of it, keeping it 0.25 mm clear
of pads and holes and 0.5 mm inside the board edge, and writes the board stackup (black mask,
white silkscreen, HASL). The letters use a stroke font defined in the script. The STMPD emblem remains the label's mark.

## Related notes

- [[12 - final design]]: the design as a whole
- [[05 - pcb design]]: the PCB
- [[09 - case design]]: the case
- [[14 - case & plate requirements]]: what the case and plate must fit
- [[15 - datasheet audit]]: the PCB checked against each datasheet
- [[17 - building from source]]: the scripts that generate all of it
