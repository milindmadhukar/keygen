---
created: 2026-10-19
name: 12 - final design
tags:
  - keyboards
updated: 2026-12-03T18:00
---
# Final design

Keygen is a wireless Redox-based split keyboard with two self-contained halves. This note specifies its layout, electronics, firmware, board and case.

![Keygen from above with lit keys and both OLEDs](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-top.jpg)
*Both halves with per-key lighting and status screens.*

## Summary

**Keygen** has:

- **66 keys**, QWERTY, on Redox key positions, six columns per hand
- **Redox thumb cluster**: a 2×2 block (two 1u over two 1.25u, rotated 30°) plus one 1.25u key per hand
- **Two rotary encoders (knobs)**, one on each half's inner edge, mirrored
- **An OLED status screen on each half** (0.96 in., 128×64), plus **per-key RGB** that also shows status
- **Two nRF52840 controllers**, hidden under the PCB, USB-C through the case
- **Bluetooth or USB-C** to the computer, **Bluetooth** between halves
- **ZMK** firmware
- **Custom PCB** designed in KiCad 10, 3D-printed closed case and optional printed tenting wedge

## Layout

Based on [mattdibi/redox-keyboard](https://github.com/mattdibi/redox-keyboard) (MIT, © 2018 Mattia Dal Ben). Key coordinates come from its `img/redox-layout.json`.

Keygen uses Redox's six main columns per hand. The space beside T/G and Y/H holds a knob on each half, with an OLED above it.

### Base layer

| Row | Left half | Right half |
|---|---|---|
| Number | `=` `1` `2` `3` `4` `5` | `6` `7` `8` `9` `0` `-` |
| Top | `Tab` `Q` `W` `E` `R` `T` | `Y` `U` `I` `O` `P` `\` |
| Home | `Esc`/`Ctrl` `A` `S` `D` `F` `G` | `H` `J` `K` `L` `;` `'` |
| Bottom | `Shift` `Z` `X` `C` `V` `B` | `N` `M` `,` `.` `/` `_` |
| Extra | `` ` `` `CapsWord` `(` `)` | `[` `]` `-` `+` |

The outer columns are 1.25u. The number row has 14 positions including the knob presses (left at 6, right at 7), for 68 keymap positions total.

**Keymap:** Esc is tap Esc / hold Ctrl (balanced, 200 ms). The extra row has `` ` `` Caps Word `(` `)` on the left and `[` `]` `-` `+` on the right; `{` `}` are Shift + `[` `]`. Caps Lock and the numpad are on Fn; arrows are on HJKL in Nav. The number row sends Super+1…0 for Hyprland workspaces. See [the keymap](https://github.com/milindmadhukar/keygen/blob/main/firmware/keygen.keymap).

![Base keymap](attachments/keymap-base.svg)
*Base layer and thumb clusters.*

### Thumbs

| Key | Left | Right |
|---|---|---|
| 1.25u, hand side (rest) | `Space` | `Backspace` |
| 1.25u, centre side | `Super` | `Enter` |
| 1u, over the rest key | `Ctrl` | `Alt` |
| 1u, over the centre key | `Shift` | Dictate (`Ctrl`+`Alt`+`Space`) |
| 1.25u, toward the palm | hold `Nav` | hold `Fn` |

Super + number row selects Hyprland workspaces; Super + HJKL changes focus. Dictate sends `Ctrl`+`Alt`+`Space` for OpenWhispr. Del is Fn + left Space. Holding Nav and Fn together activates System.
The upper two thumb keys are 1u and the lower two are 1.25u.

### Nav, Fn and System layers

- **Nav** (hold left 1.25u): **arrows on `H` `J` `K` `L`** (← ↓ ↑ →), vim-style; `Y` `U` `I` `O` = Home, PgDn, PgUp, End; `A` `S` `D` `F` = plain Super, Alt, Ctrl, Shift so modified arrows need one hand. Nav is on the opposite thumb to HJKL so Shift + arrow selection is comfortable.
- **Fn** (hold right 1.25u): F1–F12 on the number row; numpad `7 8 9 / 4 5 6 / 1 2 3` on `U I O / J K L / M , .`, with `0` and `.` on `[` `]`; Del on the left thumb's Space, Caps Lock, PrtSc (on `Q`, and on `G` beside the media keys), Ins, media keys `S` `D` `F`.
- **System** (hold both): Bluetooth profiles 1–5 on the number keys, USB/Bluetooth output, LED controls, ZMK Studio unlock, reset and bootloader per half.

### Knobs

Each half has an EC11 encoder (push switch, 20 mm D shaft) with a 17 × 13 mm knurled aluminium knob (a "D halfshaft 17x13" amplifier knob) on its inner edge, fixed to the top frame and wired to a pin header on the PCB through a five-wire jumper lead, mirrored: the right shaft is at (256.5, 134.5) and the left at (167.0, 134.5) in board coordinates (KiCad mm). On both halves the knob's edge sits 10 mm below the OLED, 5.7 mm from the thumb cluster's top key and 9.1 mm from the G/H column, close enough to reach with the thumb.

| Layer | Left knob | Right knob |
|---|---|---|
| Base | scroll wheel; press: play/pause, double tap: middle click | volume; press: mute |
| Nav | scroll wheel | Page Down / Page Up |
| Fn | scroll wheel | screen brightness; press: play/pause |

- **Left knob:** a scroll wheel on every layer, through ZMK's mouse emulation (`CONFIG_ZMK_POINTING`). With Super held it walks Hyprland's workspaces through the existing Super + mouse-wheel bind (`workspace e+1 / e-1`).
- Both encoders are defined in the shared `.dtsi` and enabled in their respective half's overlay.

## Status display

Each half has a 0.96 in. OLED running Keygen's own screens (`firmware/module/src/display.c` drawing `src/ui`), the main status display. Each starts with a 5 s boot animation, then shows:

- **Left (central):** output (USB/BLE), the five Bluetooth profiles, both batteries, the link to the right half, caps lock, layer, modifiers and words per minute
- **Right:** the link, its own battery and caps lock, the layer large (on Base, with the lighting effect) and a words-per-minute graph. The left half sends it the layer, typing speed and modifiers over Keygen's link (`firmware/module/src/link.c`), and keeps it awake while the left half is typed on
- **Lighting menu (right):** SYS + the right knob's press opens it: a live preview of the effect across both halves, then effect, colour, brightness, speed, direction, on/off and lighting on battery, one at a time; turn the knob to change, press for the next
- It blanks when the keyboard goes idle (`CONFIG_ZMK_DISPLAY_BLANK_ON_IDLE`).

## Per-key lighting

Keygen drives the 33 SK6812MINI-E per half with its own module (`firmware/module/src/light.c`, effects in `firmware/module/src/fx`) in place of ZMK's RGB underglow. Every effect is computed from each key's place on the board (`kg_fx_leds.c`, generated by `tools/gen_zmk_layout.py` from the PCB's key table), and the left half sends the right its settings and its clock, so waves cross both halves as one picture.

- 18 effects: Solid, Cycle, Swirl, Wave, Rise, Mirror, Cross, Beam, Sweep, Sine, Spiral, Windmill, Snake, Meteors, Ripples, Chaos, and two that answer key presses, Glow and Splash
- Spectrum or one of 12 colours; in one colour the rainbow effects become waves of brightness
- Brightness in steps of 5 % up to the 40 % PWM cap, speed 1-5, direction
- Battery lighting is optional, dimmer and off on a low cell. The boost's supply switches off with lighting; verify battery-only rail-off behavior with the [logic audit](https://github.com/milindmadhukar/keygen/blob/main/docs/logic-audit.md). Powered dark SK6812s draw about 33 mA per half.

## Electronics

### Controllers

- **One per half: an nRF52840 SuperMini**, a nice!nano v2 clone with the same 24-pin Pro Micro header and pinout, built in ZMK as the nice!nano v2. It charges at about 100 mA (TP4054, its stock current, with the BOOST link left open): about forty hours for an empty 4000 mAh cell with lighting off, an hour or two for a day's use. On USB the controller runs from USB; the LEDs still draw from the cell rail when lit. Before soldering, check B+ (pad 13), GND and VCC (pad 16) with a multimeter, and confirm the BOOST link is open.
- **Hidden:** mounted on the PCB underside near the inner edge, socketed on machined round pins. USB-C faces the top edge and reaches out through a slot in the case.
- Each half has its own battery and radio. Controller details: [[03 - microcontroller selection]].

### Controller pin map

Identical on both halves. Every one of the 18 edge pins is used. The pad numbers follow marbastlib's `nice_nano_H_USBup` footprint: pads 1–12 run down the left edge and 13–24 down the right, with USB at the top.

Both halves have the same assignments.

| Pad | Pin | Function |
|---:|---|---|
| 1 | P0.06 | LED data |
| 2 | P0.08 | LED supply switch (LED_EN) |
| 5 | P0.17 | OLED SDA (full speed) |
| 6 | P0.20 | OLED SCL (full speed) |
| 7–11 | P0.22, P0.24, P1.00, P0.11, P1.04 | ROW0–ROW4 |
| 12, 22, 21, 20, 19, 18, 17 | P1.06, P1.11, P1.13, P1.15, P0.02, P0.29, P0.31 | COL0–COL6 |
| 23 | P0.10 (NFC) | Encoder A (`nfct-pins-as-gpios`) |
| 24 | P0.09 (NFC) | Encoder B (`nfct-pins-as-gpios`) |
| 13 / 14 / 15 / 16 | B+ / GND / RST / VCC | Battery via switch / ground / reset / OLED 3.3 V |

The three inner pads (P1.01, P1.02, P1.07) are unused.

### Matrix

The matrix is COL2ROW: each switch connects to its column, and the diode cathode connects to its row. There are 5 rows and 7 columns (column 0 is the outer edge on both halves).

- **Column 6** holds Shift (row 2), Ctrl (row 3) and the 1.25u centre-side thumb key (row 4).
- **Row 4** holds the extra bottom row and the thumbs.
- **Both halves:** each encoder's push switch sits at row 0 / column 6, with its own 1N4148W (D107 left, D207 right, on the back beside the encoder's opening).
- **Left references:** the left keys are SW101–SW106 and SW108–SW134, with diodes D101–D106 and D108–D134.

### OLED

- **Module:** a generic 0.96 in. 128×64 **SSD1306 I2C** module per half (address 0x3C), J101 / J201. Its own pull-ups and regulator are used, with the controller's internal pull-ups on as well. The firmware gives the I2C (TWIM) driver a 1025-byte buffer so a whole 1024-byte frame goes out in one transfer, as the SSD1306 needs.
- **Footprint:** a 1×4 2.54 mm header footprint, pin order **GND, VCC, SCL, SDA**, with a right-angle header the module's lead plugs onto. Check the module's printed order before soldering; some swap GND and VCC.
- **Wiring:** SDA on P0.17 (pad 5), SCL on P0.20 (pad 6), both full-speed pins. Power comes from the controller's VCC (pad 16), its switched 3.3 V output, which P0.13 turns on. The firmware holds P0.13 high with a gpio-hog, so the OLED stays powered on battery.
- **Mounting:** the module (27.5 × 27.8 mm) sits in the top frame on four pegs through its Ø 2 mm corner holes, their tips melted over (or glued) on its back. Its glass sits in a pocket under a 1.0 mm lip, 1.0 mm below the top surface, and its board on a boss that thickens the deck down to it, relieved over its solder joints and the glass's flex cable. A 45 mm lead of four jumper wires soldered to it, their plugs glued into one 4-pin plug, plugs onto a right-angle header in J101/J201, lying flat under the module (2.8 mm tall) in the plate's 29.5 × 29.8 mm OLED window, which clears the module by 0.5 mm all round with the plate floated sideways. The module stays with the case while the plate and PCB float, and the top frame comes off by unplugging it.
- **Position:** over the lower (antenna) end of each controller, in the free area above the knob. Right module x 242–269.5, y 88–116; left x 154–181.5, y 88–116 (board coordinates). The module is 4.6 mm from the nearest keycaps on either half; the nearby M2 holes sit below the reset switches. The header runs along the module's bottom edge, so the firmware draws the text turned 180°. Sitting over the antenna end costs some Bluetooth range, as with a display over a nice!nano on a Corne.

### Schematic

Everything lives in **one KiCad project**, `pcb/keygen.kicad_pro`:

- **Schematic:** a top sheet with `left` and `right` sub-sheets. References are 1xx on the left and 2xx on the right, and each half keeps its own nets.
- **PCB:** both halves in one board file as two separate outlines, exported and ordered as two designs, 5 of each.
- **Generated:** the schematics are generated by `tools/gen_schematic.py`, so edit its tables rather than the files.
- **Checked:** `tools/check_schematic.py` runs ERC and compares KiCad's netlist with the tables.
- **PDF:** [`keygen-schematic.pdf`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-schematic.pdf).
- **Datasheet audit:** `tools/check_datasheets.py` checks the routed PCB against each part's datasheet (`docs/datasheets/`). Operating limits: [logic audit](https://github.com/milindmadhukar/keygen/blob/main/docs/logic-audit.md); component checks: [[15 - datasheet audit]].

> [!note] LED supply
> The LEDs run from a 5.0 V rail (LED_VDD, 4.85–5.15 V), made from the battery (B+, 3.0–4.2 V) by a **TI TPS613222A** fixed-output boost (U2, SOT-23-5; pins 1 SW, 2 GND, 3 NC, 4 VOUT, 5 NC), inside the SK6812MINI-E's **VDD 3.7–5.5 V** over the whole charge. The boost has no enable pin of its own, so a MOSFET switch feeds it, TI's own true-shutdown circuit (TPS61322 datasheet SLVSDY5E, section 8.3, figure 8-22): an **AO3401A P-MOSFET** (Q2) with its source on B+ and its drain on the boost's input (BOOST_IN), its gate (LED_GATE) held at B+ by 1 MΩ (R2) so it is off, and an **AO3400A N-MOSFET** (Q3) with its gate on P0.08 (LED_EN, high = LEDs on), its source on GND and its drain (LED_DRV) on the gate through 100 kΩ (R4). On, the gate sits at B+ × 100k/1.1M, about 3.4 V of gate drive at 3.7 V (RDS(on) under 85 mΩ at 2.5 V), and the 100 kΩ slows the turn-on. A 100 kΩ resistor (R3) holds LED_EN low while the controller boots or sleeps. With Q2 off the boost has no supply, the rail sits at 0 V and the 33 dark LEDs draw nothing. A 1 µH inductor (L1, BOOST_IN to LED_SW), 10 µF at the input (C3) and 2 × 22 µF at the output (C1, C4) are the datasheet's 500 mA parts (table 8-6). Its peak current limit is 1.10–2.50 A (1.8 A typical). P0.06 drives the chain through an **SN74LV1T125** buffer (U3) on the LED rail, with 100 nF (C2) at its supply, and a 330 Ω resistor (R5), all beside the first LED. A 10 µF capacitor (C5) sits beside the last LED, and every LED has an optional 0805 100 nF footprint beside it, left empty. The controller's switched 3.3 V VCC output powers only the OLED. The resistors and capacitors are 1206 and 0805, for hand soldering.

### Connectivity

| Link | Connection | Switching |
|---|---|---|
| Keyboard ↔ computer | Bluetooth (5 profiles) or USB-C on the left half | Live: one key, and USB takes priority when plugged in |
| Left ↔ right | Bluetooth split | One firmware build per half |

The left half is the ZMK central. Plugging USB-C into it is the wired mode, and it charges that half while the halves stay on Bluetooth. Both halves run on battery, so the keyboard works away from the desk too; at the desk a 1-to-2 USB-C cable to the computer lights and charges both halves.


### Power

- **LiPo pouch per half: KP 357090P (3.5 × 70 × 90 mm), listed 4000 mAh**, its bare leads soldered to a JST-PH 2.0 plug, with a protection board. The controller has no over-discharge cut-off, so a cell without its own protection board gets a separate 1S 3 A board on its lead end. The bay takes a cell up to 5 mm thick and 70 × 96 mm including the protection board; a thicker cell would raise the case.
  - **Where:** in a bay sunk 1.6 mm into the case floor, under the outer and middle key columns (1–4, Q–R, A–F on the left; mirrored on the right), long side across the board, held with double-sided tape. Its lead end faces the JST-PH connector, about 40 mm away. The cell keeps at least 15 mm from the controller's antenna end and 10 mm from the controller, connector, buttons, encoder and OLED pins. `tools/case_geometry.py` places it and `tools/gen_case.py` checks it. Positions: [[14 - case & plate requirements]].
  - **Height:** the case reserves 9.4 mm below the PCB for the socketed controller plus 1.5 mm of float travel, so the case floor is 10.9 mm below the PCB's underside and the bay 12.5 mm. A 5 mm nominal cell, plus 0.3 mm size tolerance, 0.5 mm swelling and 0.3 mm mounting tape, leaves 4.4 mm to the sockets and diodes above it, and 2.9 mm with the floating stack pressed 1.5 mm down. In the case: PCB top 15.5 mm above the desk, plate top 20.5 mm, keycap tops about 35 mm before tenting.
- **Charging:** each half charges from its own USB-C at about 100 mA, about forty hours from empty for the 4000 mAh cell with lighting off and an hour or two for a day's use; a 1-to-2 USB-C cable supplies both from one USB source. Battery life has not been measured. On USB the controller and OLED run from USB, while the LED supply on B+ can draw more from the cell than the charger replaces at full white. With no battery fitted, the keys, OLED and Bluetooth run from USB and the lighting has no supply. Confirm LED_VDD is off on battery before estimating runtime (see [logic audit](https://github.com/milindmadhukar/keygen/blob/main/docs/logic-audit.md)).
- **Battery switch** (SK12D07VG5): the slide switch only drives the gate of an **AO3401A P-MOSFET** that carries the battery current, so charging and LED current never pass through its contacts. Source on the battery, drain on B+, so the body diode blocks the battery when off. A 1 MΩ resistor holds the gate at the source when the switch is off; the switch's pin 3 is unconnected, since it makes before it breaks. Its knob runs through a slot in the case's top wall. Leave the switch on while charging: switched off with USB in, charge current can cross the body diode and the MOSFET warms (~0.07 W at 100 mA), but full-charge termination is not assured. The controller has a charger but no switch.
- **LEDs on a 5 V boost** (U2, behind a MOSFET switch turned on from P0.08; see [[#Schematic]]). Each SK6812 draws about 1 mA even when dark, about 33 mA per half, so the boost's supply is switched off with the lighting. On battery the lighting is optional: a System-layer key allows it (saved, off by default), it is capped at half the brightness scale, halved below 20 % charge and off below 10 %. Brightness is capped at 40 % PWM, still about 508 mA per half at the datasheet's typical full-white current reference; that exceeds the 100 mA charge rate while USB is connected. The TPS613222A delivers roughly 0.5 A from a 3.5 V cell at its minimum 1.1 A current limit (about 0.9 A at the typical 1.8 A); above its limit the rail sags rather than shutting down. See the [logic audit](https://github.com/milindmadhukar/keygen/blob/main/docs/logic-audit.md).
- Confirm battery-only LED rail-off behavior with the [logic audit](https://github.com/milindmadhukar/keygen/blob/main/docs/logic-audit.md).

### Parts per half

The quantities below are per half, on both sides.

| Part | Qty | Mount |
|---|---:|---|
| nRF52840 module (socketed, underside) | 1 | header |
| MX switch + Kailh MX hotswap socket | 33 | hand-solder |
| 1N4148W diode (SOD-123) | 34 | SMD |
| SK6812MINI-E (per-key) | 33 | SMD (hand-solder or JLC assembly) |
| KP 357090P LiPo + JST-PH 2-pin | 1 | TH |
| SK12D07VG5 slide switch | 1 | TH |
| AO3401A P-MOSFET + 1 MΩ resistor, 1206 (battery switch) | 1 + 1 | SMD |
| AO3401A + AO3400A MOSFETs (SOT-23), 1 MΩ + 2 × 100 kΩ, 1206 (LED supply switch) | 2 + 3 | SMD |
| TPS613222A boost (SOT-23-5), 1 µH inductor (1210), 2 × 22 µF + 10 µF, 1206 (LED boost) | 1 + 1 + 3 | SMD |
| SN74LV1T125 buffer (SOT-23-5), 100 nF + 330 Ω, 0805 (LED data) | 1 + 2 | SMD |
| 10 µF, 1206 (last LED); 100 nF, 0805, optional beside every LED | 1 | SMD |
| 6 mm reset button (pinhole in case) | 1 | TH |
| EC11 encoder (D shaft) + 17 mm knob | 1 | Top frame |
| 1×5 right-angle pin header + jumper lead | 1 | TH |
| 0.96 in. SSD1306 I2C OLED module, 128×64 (J101 / J201) | 1 | TH (right-angle header; the module plugs in) |

Each half has 34 diodes: 33 for the keys and one for its encoder's push switch, which sits in the key matrix. 3D models of the knob and the OLED module (`pcb/lib/keygen.3dshapes/Knob_17mm.step`, `OLED_096_I2C.step`) are made by `tools/gen_models.py`. Keygen is a single build. JLCPCB's minimum is 5 per design, so order **5 left + 5 right** boards and keep the rest as spares. Full shopping list: [[13 - bill of materials]].

### Keycaps

**14 × 1.25u** (8 outer column, 2 thumb, 4 tall thumb), **52 × 1u**. Nothing is wider than 1.25u, so **no stabilizers** are needed. Uniform-profile caps are easiest because the thumb keys are rotated.

- **Keycaps:** blank **DSA PBT in smoke translucent**; per-key status LEDs show through. All sizes from one AliExpress seller (SZElectronic Store) in its translucent black, every key the same.
- **Switches:** **Akko V3 Lavender Purple Pro**, a light tactile with a clear top.
- Parts list: [[07 - switch & keycap selection]], [[13 - bill of materials]].

### Pin budget (nRF52840, 21 usable)

Both halves use the same GPIO budget.

| Function | Pins per half |
|---|---:|
| Matrix (5 rows × 7 columns) | 12 |
| Encoder A/B | 2 |
| RGB data | 1 |
| LED supply switch | 1 |
| OLED SDA/SCL | 2 |
| **Total** | **18** |

These use all 18 GPIO along the standard Pro Micro edge pads on both halves: 12 matrix, LED data (P0.06), LED supply switch (P0.08), OLED (P0.17, P0.20) and encoder (P0.10, P0.09). The encoder lines are on the two NFC pins, which work as GPIO once `nfct-pins-as-gpios` is set on both halves; they are slow inputs. The three inner pads (P1.01, P1.02, P1.07) stay unused. They're "low-frequency" pins, fine for matrix lines but not for LED data or UART.

## Firmware: ZMK

ZMK brings:

- Bluetooth split
- USB plus 5 Bluetooth profiles
- Encoders on both halves, including the peripheral
- A status screen on each half's OLED
- Mouse emulation, for the left knob's scroll
- ZMK Studio for live remapping, which the [Dactyl CC](https://www.reddit.com/r/ErgoMechKeyboards/comments/1tp0r9s/) builder calls a must-have
- External power control for the LED supply switch

Per-key lighting is Keygen's own module, not a community one. See [[04 - firmware options]].

### Firmware configuration

- **ZMK `main`** at `4dd95d78` (Zephyr 4.1), board `nice_nano//zmk`.
- **Zephyr configuration:** NFC pins as GPIO use `&uicr { nfct-pins-as-gpios; };`; EC11 uses `CONFIG_EC11_TRIGGER_GLOBAL_THREAD=y`.
- **Configuration:** `firmware/`, with `config_path: firmware` and the shield under `firmware/boards/`.
- The physical layout for ZMK Studio is generated from the PCB's KLE by `tools/gen_zmk_layout.py`.
- Both halves set `&uicr { nfct-pins-as-gpios; };` for the encoder lines. ZMK's ext-power drives only the LED supply switch (P0.08); a gpio-hog holds P0.13 high so the OLED keeps its power. `CONFIG_ZMK_DISPLAY` with `CONFIG_ZMK_DISPLAY_STATUS_SCREEN_CUSTOM` runs Keygen's screens, and `CONFIG_ZMK_POINTING` the left knob's scroll.

## PCB

- **Redox geometry, Keygen's own copper.** Key positions come from Redox; the schematic, placement and most of the routing are generated in KiCad 10 by the scripts in the repo's `tools/`, with footprints from marbastlib and Keebio-Parts.
- **Separate left and right layouts**, each with every part on its own side. Both sit in one PCB file as two outlines.
- Keep **ground pour away from the controller's antenna end**.
- Fabricate at **JLCPCB** with a lead-free **HASL** finish and no order-number mark.

See [[05 - pcb design]].


### Routing and fabrication

**Fully routed.** KiCad DRC shows 0 unconnected, 0 errors and 0 schematic-parity issues. The only remaining warnings are cosmetic silkscreen ones.

- **Placement:**
  - Generated from Redox's KLE.
  - The tall 1.25u thumb keys are turned 90°.
  - Both halves sit on one A3 sheet in one KiCad project.
  - The bottom edge runs flat along the bottom row, then along the thumb keys at 30° (`tools/trim_outline.py`).
- **Look:** black soldermask with white silkscreen artwork from the *Keygen* cover (`tools/silkscreen_art.py`): the keygen.exe window on the left half, moon and STMPD emblem by the right half's encoder, GENERATE under each reset button, stars on free board area.
- **Routing:**
  - **Freerouting** did about 85% of the signal routing, with ground left to the fill.
  - A **custom grid maze router** (`tools/finish_route.py`) finished the rest.
  - Ground is a fill on both layers per half. About 280 stitching vias plus a few targeted ones join the front and back fill pieces.
  - The ground fill is kept out from under each controller's antenna end.
- **Rules:**
  - Signal 0.25 mm, power 0.4 mm, 0.2 mm clearance.
  - Minimum track 0.15 mm and hole-to-hole 0.25 mm, within JLCPCB's 2-layer capability.
  - Copper-to-edge 0.2 mm, because the reverse-mount LED pads sit 0.25 mm from their light cut-out; check this in JLCPCB's DFM.
- **Fabrication files:** made by `tools/export_fab.py` into `fab/`; the Gerber zips are downloaded from the [build release](https://github.com/milindmadhukar/keygen/releases/tag/build):
  - **`keygen-left-gerbers.zip` and `keygen-right-gerbers.zip`: order these, as two orders of 5.** Per half is how they are ordered.
  - `keygen-gerbers.zip`: both halves in one design, kept in case another fab prices that better.
  - `BOM.md`, `BOM-left.csv`, `BOM-right.csv`: the **assembly BOM** from the schematic, giving every part's references per half, quantities for 1 and 2 keyboards, and soldering notes. Made by `tools/export_bom.py`.
  - `ORDER.md`: the order-form settings. Bare boards, 2 layers, 1.6 mm, HASL lead-free, no assembly, no stencil. You solder everything yourself.

## Case

- **3D-printed PETG, closed, gasket-mounted**: a bottom shell and a top frame per half, 175.4 × 143.7 × 24.5 mm. The top frame's deck, level with its rim, covers the plate everywhere but the keycaps, the OLED and the knob, and carries the encoder. Plastic all round keeps the Bluetooth antenna clear.
- **Switch plate: 1.5 mm black PETG**, 3D-printed flat and solid, printed in two pairs, with 13.9 and 14.0 mm switch cut-outs, and the better fit kept. It rests on M2 × 3 mm standoffs on 0.5 mm shims, screwed to the PCB from below, and the switches hold it to the PCB; and its 8 tabs per half float between Poron strips clamped by the case. Each half's plate has a 15 × 15 mm encoder cut-out and a 29.5 × 29.8 mm OLED window.
- A rounded **USB-C port**, sized for a plug carried by the floating stack, and a **power switch slot** on the top edge, with the wall thinned outside them by a recess under the top frame, so the top edge stays straight, and a guided **reset pinhole** in the floor. The reset buttons sit on the back above the battery connectors, between them and the power switches, and mirror between the halves (left origin at x 183.65); so do the pinholes, which follow the buttons.
- 9.4 mm under the PCB for the socketed controller, plus 1.5 mm to float; the ≤ 5 mm nominal battery fits with thickness and tape allowances.
- Foam for a thocky sound: a 0.5 mm Poron ring switch pad under each switch, 2 mm EVA plate foam taped under the plate and 5 mm EVA case foam.
- **Tenting** with an optional printed 13° wedge per half, held by four magnets in the floor to a steel plate in the wedge, or on a magnetic phone stand with a steel plate on its pad; the same magnets hold the halves stacked floor to floor, keys out. Four rubber feet for flat use.

The case and plate are generated from the PCB by `tools/gen_case.py` and `tools/gen_plate.py`. See [[09 - case design]].

## Assembly and checks

See [[10 - assembly & build guide]] and [INSTRUCTIONS.md](https://github.com/milindmadhukar/keygen/blob/main/INSTRUCTIONS.md) for the build order. Print the [plate fit template](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-plate-print.pdf) at 1:1 and check thumb and knob positions. Verify the controller footprint's inner pads, USB-C case opening, antenna keep-out, battery connector polarity and LED chain column by column before final assembly.

Related: [[02 - layout design]], [[06 - split architecture]], [[08 - electronics & components]], [[09 - case design]] and [[13 - bill of materials]].
