---
created: 2026-10-20
name: 15 - datasheet audit
tags:
  - keyboards
  - pcb
updated: 2026-12-03T18:00
---
# Datasheet audit

The routed PCB is checked against component pinouts, physical pad positions and electrical limits. Run `python3 tools/check_datasheets.py` after PCB changes (`-v` lists passes); see the [operating review](https://github.com/milindmadhukar/keygen/blob/main/docs/logic-audit.md) for power and lighting limits.

![Power components and their positions on the backs of both halves](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-power.png)
*Power components on the backs of both halves.*

## Checks

1. `python3 tools/check_schematic.py`: schematic against `tools/gen_schematic.py` tables and KiCad ERC.
2. `kicad-cli pcb drc --schematic-parity`: PCB against schematic.
3. `python3 tools/check_datasheets.py`: board pads, component orientation and limits against datasheets. The audit checks all 66 switch/LED openings; it reports 131 passes, 0 failures and 11 warnings, including full-white current at 40% brightness and unpopulated per-pixel bypass capacitors. This is not a brightness or battery-life sign-off.

## Controller and pins

- **nRF52840:** GPIOs reset as disconnected inputs. P0.18 is reset; P0.00/P0.01 serve the 32 kHz crystal; SWD has dedicated pins. The nice!nano Adafruit bootloader 0.6.0 uses P0.18 for DFU and P0.19 for FRESET (unconnected). Double-tap RST within 500 ms for the bootloader; no edge pad is read at power-up.
- **Low-frequency pins:** Table 142 of the nRF52840 specification (aQFN73, p. 578) recommends ≤10 kHz for edge pads P0.02, P0.09, P0.10, P0.29, P0.31, P1.04, P1.06, P1.11, P1.13, P1.15 and inner pads P1.01, P1.02, P1.07. Matrix columns and ROW4 scan at about 1 kHz; encoder A/B use P0.10/P0.09. LED SPI data at 4 MHz uses unrestricted P0.06; P0.08 drives LED_EN; OLED SDA/SCL use P0.17/P0.20.
- **NFC GPIOs:** Zephyr 4.1 uses `&uicr { nfct-pins-as-gpios; };` to turn P0.09/P0.10 into encoder GPIOs. This UICR setting persists until erased. Opposing levels leak 1–10 µA between the pins.
- **I/O limit:** VDD + 0.3 V absolute maximum; connected signals originate within the half at 3.3 V.
- **Controller orientation:** the nRF52840 SuperMini uses the nice!nano v2 24-pin header. On the underside, mount it with chip and USB-C facing away from the PCB. Reversing it swaps columns and puts battery + on a GPIO. Verify B+ (pad 13), GND, VCC (pad 16) and the open BOOST link on each module before soldering.
- **VCC and charging:** P0.13 high keeps the v2's switched VCC on for the OLED; firmware uses a gpio-hog. The TP4054 charges at about 100 mA with BOOST open. A 4000 mAh cell takes roughly 40 hours from empty; a day's use takes an hour or two. On USB the controller's diode and P-MOSFET supply VDDH from USB, so the internal battery reading appears full. Without a battery, B+ is only the charger's output, not a proper LED-boost supply. The module has no over-discharge cutoff: use a protected cell. No VCC current limit or antenna keep-out is published; the last 6 mm of the module is clear in the board layout.

## Component limits

- **SK6812MINI-E:** datasheet pins 1 VDD, 2 DOUT, 3 GND, 4 DIN; KiCad symbol pins 1 VSS, 2 DIN, 3 VDD, 4 DOUT. The reverse-mount lens-side footprint is mirrored; the chamfer is GND. Check the fab placement preview. Supply range: 3.7–5.5 V; at 5.0 V, VIH is 3.47 V. Each colour draws 12 mA: 33 full-white LEDs draw about 1.2 A per half, and dark LEDs draw roughly 33 mA per half if powered. A 330 Ω resistor feeds the first DIN. Each LED has an unpopulated optional 100 nF footprint.
- **TPS613222A:** SOT-23-5 pins 1 SW, 2 GND, 3 NC, 4 VOUT, 5 NC (p. 3); fixed 5.0 V (4.85–5.15 V). TI true shutdown (section 8.3, figure 8-22) cuts its input with AO3401A Q2, driven by AO3400A Q3 from P0.08. With Q2 off, LED_VDD is at 0 V. Peak switch current limit 1.10–2.50 A (typically 1.8 A): about 0.5 A output at the minimum from a 3.5 V cell, roughly 0.9 A typical, versus approximately 508 mA for 33 LEDs at the firmware's 40% full-white cap. Above the limit the rail sags. Inductor range: 0.7–13 µH effective (1 µH, 4.6 A fitted); output capacitance: 4.7–100 µF effective (2 × 22 µF fitted). Table 8-6 specifies 1 µH with 3 × 10 µF for 500 mA. Its 0.95 mm pitch is the board minimum, within 0.2 mm clearance.
- **SN74LV1T125:** SOT-23-5 pins 1 OE̅ (GND), 2 A, 3 GND, 4 Y, 5 VCC. VIH 2.02–2.03 V at VCC 4.5–5 V; nRF52840 VOH ≥2.9 V. Its input tolerates 5.0 V while unpowered, without back-powering the LED rail.
- **SK12D07VG5:** three pins at 2 mm pitch, pin 2 common, mounting tabs 8.3 mm apart beneath an 8.7 × 4.4 × 4.7 mm body (p. 4). Make-before-break; pin 3 unconnected. The 2 × 2 mm knob extends 4 mm from the body, centred 2.55 mm off the board, with 2 mm travel. Rated 300 mA at 50 V DC, 130–330 gf, 5,000 cycles (pp. 2–3). It switches only the AO3401A gate.
- **EC11:** encoder terminals A C B, common in the middle; push switch on the opposite side.
- **Battery AO3401A:** SOT-23 pins 1 G, 2 S, 3 D; RDS(on) <85 mΩ at VGS −2.5 V. Source on battery, drain on B+, gate driven by the slide switch; about 43 mV drop at 500 mA. Its drain-to-source body diode blocks battery discharge with the switch off. On USB, charging through that diode while off dissipates about 0.07 W at 100 mA and may prevent full-charge termination. **Leave the switch on while charging.**
- **LED AO3401A Q2:** source B+, drain BOOST_IN, gate LED_GATE. R2 (1 MΩ) holds the gate at B+ when off; R4 (100 kΩ) pulls it down when on, leaving the gate at B+ × 100k/1.1M (about 3.4 V gate drive at 3.7 V) and slowing turn-on.
- **AO3400A Q3:** SOT-23 pins 1 G, 2 S, 3 D; VGS(th) 0.65–1.45 V, RDS(on) <48 mΩ at VGS 2.5 V. Gate LED_EN (P0.08), source GND, drain LED_DRV. R3 (100 kΩ) holds LED_EN low during boot and sleep.
- **JST PH:** the connector does not define pack polarity. Check the red lead against the `+` beside BT101/BT201 pad 1 before connecting; reverse polarity destroys the charger.

## Firmware and board checks

- Both halves set NFC pins as GPIOs and hold P0.13 high for OLED VCC. Matrix `diode-direction = "col2row"`; cathodes connect to rows.
- The Keygen module turns off the ZMK ext-power LED supply when lighting is off. Verify actual P0.08 and LED_VDD levels on battery: dark pixels alone do not establish that the rail is off.
- Ground keep-outs are present beneath both antenna ends; roughly 20 signal tracks per half cross that end.

[Datasheet index and source pages](https://github.com/milindmadhukar/keygen/blob/main/docs/datasheets/README.md) include the SK12D07VG5 drawing translation. The nRF52840 specification is v1.1.

See [[12 - final design]] for the complete design and [[16 - hardware reference]] for assembly geometry.
