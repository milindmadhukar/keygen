---
created: 2026-03-09
updated: 2026-10-22T17:00
name: 08 - electronics & components
---

> [!success] Decision (2026-10-19)
> Each half carries an nRF52840 SuperMini (a nice!nano v2 clone), 33 MX switches in Kailh hotswap sockets, 1N4148W SMD diodes, 33 per-key **SK6812MINI-E** LEDs, a LiPo on a JST-PH connector, an SK12D07VG5 slide switch driving an AO3401A P-MOSFET battery switch, a reset button, an EC11 encoder (D shaft) with a 17 mm knob, and a 0.96 in. SSD1306 I2C OLED module. USB-C comes from the controller module, the LEDs run from a 5 V TPS613222A boost on the battery behind a MOSFET switch, and an SN74LV1T125 buffer drives their data at 5 V. The per-half table is in [[12 - final design#Parts per half]]; the shopping list is [[13 - bill of materials]].

## Parts per half

| Part | Left | Right | References | Notes |
|---|---|---|---|---|
| nRF52840 SuperMini (nice!nano v2 clone) | 1 | 1 | U101 / U201 | Underside, socketed on low-profile machined pins |
| MX switch + Kailh MX hotswap socket (CPG151101S11) | 33 | 33 | SW1xx / SW2xx | Sockets on the back; SW101–SW106 and SW108–SW134, the same numbers in 2xx on the right |
| 1N4148W diode, SOD-123 | 34 | 34 | D1xx / D2xx | SMD, back side; left D101–D134, right D201–D234 |
| SK6812MINI-E RGB LED | 33 | 33 | LED1xx / LED2xx | Reverse-mount on the back, shining through a PCB cut-out |
| TPS613222A boost (SOT-23-5) + 1 µH inductor (1210, TDK TMS322512ALM-1R0MTAA) | 1 + 1 | 1 + 1 | U102, L101 / U202, L201 | LED rail, 5.0 V; back side beside the battery connector, below the reset button |
| AO3401A P-MOSFET + AO3400A N-MOSFET, SOT-23 | 1 + 1 | 1 + 1 | Q102, Q103 / Q202, Q203 | LED supply switch (Q2) and its driver (Q3) |
| 22 µF capacitors, 1206 | 2 | 2 | C101, C104 / C201, C204 | Boost output |
| 10 µF capacitors, 1206 | 2 | 2 | C103, C105 / C203, C205 | Boost input; beside the last LED |
| 1 MΩ + 2 × 100 kΩ resistors, 1206 | 1 + 2 | 1 + 2 | R102, R103, R104 / R202, R203, R204 | Switch gate pull-up (R2); LED_EN pull-down (R3); gate drive (R4) |
| SN74LV1T125 buffer (SOT-23-5) + 100 nF, 0805 | 1 + 1 | 1 + 1 | U103, C102 / U203, C202 | LED data buffer, beside the first LED |
| 330 Ω resistor, 0805 | 1 | 1 | R105 / R205 | Beside the first LED's DIN |
| 100 nF capacitors, 0805 | 0 (33 optional) | 0 (33 optional) | C111–C143 / C211–C243 | One footprint beside every LED, left empty |
| KP 357090P LiPo pouch + JST-PH 2-pin side-entry connector (S2B-PH-K-S) | 1 | 1 | BT101 / BT201 | Connector on the back |
| SK12D07VG5 right-angle slide switch | 1 | 1 | SW190 / SW290 | Through-hole, back side at the top edge, knob out |
| AO3401A P-MOSFET, SOT-23 + 1 MΩ resistor, 1206 | 1 + 1 | 1 + 1 | Q101, R101 / Q201, R201 | Battery switch |
| 6 mm reset button | 1 | 1 | SW191 / SW291 | Through-hole, back side above the battery connector; double-tap for the bootloader |
| EC11 rotary encoder (push switch, 20 mm D shaft) + 17 mm knurled aluminium knob | 1 | 1 | ENC101 / ENC201 | Fixed to the top frame by its M7 nut; five-wire jumper lead to a 1×5 pin header, J102 / J202; push switch diode D107 / D207 |
| 0.96 in. 128×64 SSD1306 I2C OLED module | 1 | 1 | J101 / J201 | In the top frame, plugged into a right-angle header in a 1×4 2.54 mm footprint |

Each half has 34 diodes: 33 for the keys and one for its encoder's push switch, which sits in the key matrix. The generated assembly BOM with every reference and solder note is `fab/BOM.md` in the repo.

## Controller

- **nRF52840 SuperMini**, one per half: a nice!nano v2 clone with the same 24-pin Pro Micro header and pinout, built in ZMK as the nice!nano v2. It provides the nRF52840, the USB-C port and the LiPo charger.
- **Charging** at the TP4054's stock current of about 100 mA, with the BOOST link on the controller's back (an unfitted 0 Ω link) left open. Bridged, it puts 10 kΩ ∥ 2 kΩ on the PROG pin, sets about 600 mA and runs the charger near 100 °C.
- **Power path:** on USB the controller runs from USB; the LED supply runs from B+ and at full white can draw more from the cell than the charge current replaces. With no battery fitted, the keys, OLED and Bluetooth run from USB and the lighting has no supply.
- **Check before soldering:** B+ (pad 13), GND and VCC (pad 16) with a multimeter, and that the BOOST link is open.
- **Socketed** on the PCB underside with USB-C facing the top edge, so a controller can be swapped.
- Pin map and pin budget: [[12 - final design#Controller pin map]]. Pin restrictions were checked in [[15 - datasheet audit]].

## Matrix

- 5 rows × 7 columns per half, COL2ROW: each switch connects to its column, and each diode's cathode (the band) faces its row.
- 1N4148W SMD diodes on the back; the band goes toward pad 1.
- Each encoder's push switch sits at row 0 / column 6 in its half's matrix.

## Per-key RGB

- **SK6812MINI-E**, reverse-mount: the LED sits on the back and shines up through a cut-out under each switch, which suits the translucent caps ([[07 - switch & keycap selection]]).
- One data chain per half from P0.06 (full-speed pin), driven by ZMK's SPI WS2812 driver at 4 MHz through an SN74LV1T125 buffer on the 5 V rail and a 330 Ω resistor at the first LED.
- **Current:** 12 mA per colour, about 36 mA per LED at full white, so 33 LEDs reach about 1.2 A per half at full white. Brightness is capped in firmware at 40 % PWM: about 508 mA at 5 V for full white. The TPS613222A delivers roughly 0.5 A from a 3.5 V cell at its minimum 1.1 A current limit (about 0.9 A at the typical 1.8 A); above that the rail sags rather than shutting down.
- **Idle drain:** about 1 mA per LED even when dark. ZMK's external power control (P0.08) turns off the MOSFET switch ahead of the boost when the LEDs are off: the boost has no supply, the rail sits at 0 V and the dark LEDs draw nothing.
- On battery the lighting is optional: off unless a System-layer key allows it, then capped at half the brightness scale, halved below 20 % charge and off below 10 %.
- **Supply voltage:** the datasheet asks for VDD 3.7–5.5 V; the boost holds the rail at 5.0 V (4.85–5.15 V) over the whole charge. See [[12 - final design#Schematic]].
- **Decoupling:** 10 µF beside the last LED, and an optional 0805 100 nF footprint beside every LED, left empty.
- **Soldering:** mind the corner mark on each LED, and test the chain one column at a time, since one bad joint stops every LED after it.

## OLED

- **Module:** a generic 0.96 in. 128×64 SSD1306 I2C module (address 0x3C), 27.5 × 28 mm, using its own pull-ups and regulator. The controller's internal pull-ups are on as well, so the bus still works on a module without them.
- **Pins:** footprint order GND, VCC, SCL, SDA. Check the module's printed order; some swap GND and VCC.
- **Wiring:** SDA on P0.17 (pad 5), SCL on P0.20 (pad 6), power from the controller's switched 3.3 V VCC (pad 16), which the firmware keeps on by holding P0.13 high.
- **Mounting:** held in the top frame on four pegs through its corner holes, melted or glued over, its glass in a pocket under a 1 mm lip, 1 mm below the top surface. A lead of four jumper wires, glued into one 4-pin plug, soldered to it plugs onto a right-angle header in the board's 1×4 footprint, so the top frame comes off; the floating plate never carries the module. Position: [[12 - final design#OLED]].

## Power

- **Battery:** 3.7 V KP 357090P LiPo pouch (3.5 × 70 × 90 mm, listed 4000 mAh), its bare leads soldered to a JST-PH 2.0 plug. The controller has no over-discharge cut-off, so the cell needs a protection board: a cell without its own gets a separate 1S 3 A board on its lead end. The bay takes the cell and board up to 70 × 96 mm. It lies in a bay sunk 1.6 mm into the case floor. With a 6.1 mm installed battery stack and assumed 2 mm underside parts, clearance is 2.5 mm at rest and 1.0 mm at full gasket travel; it stays at least 15 mm from the antenna end. Placement: [[12 - final design#Power]] and [[14 - case & plate requirements]].
- **Polarity:** LiPo packs come wired both ways. Check that the red wire lands on the + pad marked on the silkscreen before plugging in.
- **Battery switch:** the SK12D07VG5 only drives the gate of the AO3401A, which carries the battery current, so charging and LED current never pass through the switch contacts. Source to the battery, drain to B+; the 1 MΩ resistor holds the gate at the source when the switch is off, and the switch's pin 3 is unconnected, since it makes before it breaks. The knob, 2 × 2 mm, stands 4 mm out of the body and slides 2 mm. Leave the switch on while charging.
- **Charging:** through each half's own USB-C, at about 100 mA: about forty hours for an empty 4000 mAh cell with lighting off, an hour or two for a day's use. A 1-to-2 USB-C cable supplies both halves from one source. Runtime needs measurement after the LED rail is proven off on battery (see [`docs/logic-audit.md`](../docs/logic-audit.md)).

## Mounting and case hardware

- M2 screws and standoffs for the 10 mounting holes, with M2 heat-set inserts in the 3D-printed case. Case details: [[09 - case design]], [[14 - case & plate requirements]].

## Status

- Schematic generated and ERC clean; PCB routed and DRC clean with schematic parity.
- Datasheet audit: 0 failures ([[15 - datasheet audit]]).
- Assembly BOM generated from the schematic (`fab/BOM.md`); shopping list in [[13 - bill of materials]].
- Parts not yet ordered.

## Related Notes
- [[12 - final design]] for the full design
- [[05 - pcb design]] for the board
- [[06 - split architecture]] for how the halves connect
- [[07 - switch & keycap selection]] for switches and keycaps
- [[10 - assembly & build guide]] for assembly order

### Video Notes
- [[How To Build A Corne Keyboard - Beginners Guide]]: a per-side parts list with Kailh MX sockets and SK6812-style RGB, and hand-soldering technique
- [[Designing Keyboard PCBs with KiCad]]: placing the physical parts the PCB carries (diodes, switch footprints, encoder)
- [[I Built My DREAM Keyboard from Scratch - Modular]]: MCU pin suitability for LEDs, and SMD soldering tools
