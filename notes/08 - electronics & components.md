---
created: 2026-03-09
updated: 2026-12-03T18:00
name: 08 - electronics & components
---
# Electronics & components

Each half has its own controller, battery, matrix, display and LED supply. This note covers the circuits and assembly checks; see [[12 - final design#Controller pin map]] for the pins and [[13 - bill of materials]] for sourcing.

![Back of both halves with component references](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-power.png)
*Component locations on the back of the left and right boards.*

## Parts per half

Both halves use the same quantities; references are shown left / right.

| Part | Qty | References | Mount |
|---|---:|---|---|
| nRF52840 SuperMini | 1 | U101 / U201 | Socketed underneath |
| MX switch + Kailh CPG151101S11 socket | 33 | SW101–106, 108–134 / SW201–206, 208–234 | Back sockets |
| 1N4148W, SOD-123 | 34 | D101–134 / D201–234 | Back SMD |
| SK6812MINI-E | 33 | LED1xx / LED2xx | Reverse-mount |
| 22 µF, 1206 | 2 | C101, C104 / C201, C204 | LED rail |
| 10 µF, 1206 | 2 | C103, C105 / C203, C205 | Battery rail, last LED |
| 100 nF, 0805 | 1 | C102 / C202 | LED data |
| 1 µH, 1210; 732 kΩ + 2 × 100 kΩ, 1206 | 1 + 3 | L101, R102–104 / L201, R202–204 | Boost parts, idle |
| SN74LV1T125 | 1 | U103 / U203 | LED data buffer; removed on the left |
| TPS61023 boost | — | U102 / U202 | Removed |
| Bypass wires | 1–2 | C103.1–C101.1, U103.2–U103.4 / C203.1–C201.1 | Battery rail to LED rail; left data past the buffer |
| 330 Ω, 0805 | 1 | R105 / R205 | First LED DIN |
| Optional 100 nF, 0805 | 33 footprints | C111–143 / C211–243 | Leave empty |
| KP 357090P + JST-PH S2B-PH-K-S | 1 each | BT101 / BT201 | Back connector |
| SK12D07VG5 slide switch | 1 | SW190 / SW290 | Back through-hole |
| AO3401A + 1 MΩ, 1206 | 1 each | Q101, R101 / Q201, R201 | Battery switch |
| 6 mm reset button | 1 | SW191 / SW291 | Back through-hole |
| EC11 + 17 mm knob | 1 each | ENC101, J102 / ENC201, J202 | Top frame; 1×5 header |
| SSD1306 I2C OLED, 0.96 in. | 1 | J101 / J201 | Top frame; four-wire Dupont lead |

Each half's 34 diodes serve 33 switches and the encoder push switch (D107 / D207 at row 0, column 6). See the [assembly BOM](https://github.com/milindmadhukar/keygen/blob/main/fab/BOM.md) for every reference and solder note.

## Controller and matrix

- **Controller:** nRF52840 SuperMini (nice!nano v2 clone), 24-pin Pro Micro pinout. ZMK builds it as nice!nano v2. It supplies USB-C and a TP4054 LiPo charger. Socket it on low-profile machined pins on the PCB underside, USB-C toward the top edge.
- **Charging:** about 100 mA with the unfitted 0 Ω BOOST link on the controller's back open. Bridging it puts 10 kΩ ∥ 2 kΩ on PROG, raising charge current to about 600 mA and charger temperature near 100 °C.
- **Power path:** USB powers the controller, keys, OLED and Bluetooth even without a cell; the LED rail draws from B+, including on USB. At full white, LED current can exceed the charger current.
- **Before soldering:** check B+ (pad 13), GND and VCC (pad 16) with a multimeter; confirm BOOST is open. Pin restrictions: [[15 - datasheet audit]].
- **Matrix:** 5 rows × 7 columns per half, COL2ROW. Switch to column, diode cathode (band) to row; the band faces pad 1. Solder the 1N4148W diodes on the back.

## Per-key RGB

- **LEDs:** 33 reverse-mounted SK6812MINI-E per half shine through PCB cut-outs under the switches. Data starts at P0.06 via ZMK's SPI WS2812 driver at 4 MHz, through a 330 Ω series resistor at the first LED.
- **Rail:** the LEDs (VDD 3.7–5.5 V) run on the battery rail, VBAT, 3.0–4.2 V, or the charger's output on USB, through a wire from C103 to C101. The TPS61023 boosts are removed and the left half's buffer is bridged ([[18 - build log]]). The rail is live whenever the half is on, and dark LEDs draw about 1 mA each, about 33 mA per half.
- **Current:** 12 mA per colour, about 36 mA per LED; 33 at full white draw about 1.2 A. Firmware caps PWM at 40 %.
- **Battery lighting:** off by default until enabled from the System layer; capped at half the brightness scale, halved below 20 % charge and off below 10 %.
- **Decoupling:** 10 µF at the last LED; one unpopulated 0805 100 nF footprint at every LED. Check each LED's corner mark and test the chain a column at a time: a failed joint interrupts downstream LEDs.

## OLED

- **Module:** 0.96 in., 128×64 SSD1306 I2C at 0x3C, approximately 27.5 × 28 mm, with its own regulator and pull-ups. The controller's internal pull-ups are also enabled.
- **Header:** GND, VCC, SCL, SDA, in that order. Verify the delivered module's labels before soldering; some swap GND and VCC. SDA = P0.17 (pad 5), SCL = P0.20 (pad 6). Controller VCC (pad 16) supplies switched 3.3 V; firmware holds P0.13 high.
- **Mount:** four corner pegs in the top frame, melted or glued over; glass in a pocket under a 1 mm lip, 1 mm below the top surface. Four wires with male Dupont ends on the module and four with female ends in J101 / J201 meet in a pair of glued 4-pin plugs under the PCB, in the case foam's encoder bay, the module's wires passing under the plate web and through the encoder opening. The OLED stays on the top frame, not the floating plate. See [[12 - final design#OLED]].

## Battery and switches

> [!warning] Cell protection and polarity
> Use a protected cell or a separate 1S 3 A protection board. Verify the JST-PH plug's red wire meets the PCB's marked + pad with a multimeter before plugging in; LiPo lead polarity varies.

- **Cell:** KP 357090P, 3.7 V LiPo (3.5 × 70 × 90 mm, listed 4000 mAh). Solder its leads to a JST-PH 2.0 plug; if unprotected, wire cell to B+/B− on a 1S 3 A protection board and plug to P+/P−. The bay accepts up to 70 × 96 × 5 mm including protection, sunk 1.6 mm into the case floor. A 5 mm nominal cell with 0.3 mm size tolerance, 0.5 mm swelling and 0.3 mm tape has 4.4 mm to the underside parts at rest, 2.9 mm at full 1.5 mm gasket travel; keep it at least 15 mm from the antenna. See [[14 - case & plate requirements]].
- **Battery switch:** SK12D07VG5 drives the AO3401A gate; MOSFET source to cell, drain to B+. A 1 MΩ resistor pulls the gate to source when off. Pin 3 is unconnected (the switch makes before it breaks). The 2 × 2 mm knob protrudes 4 mm and travels 2 mm. Leave the switch on to charge.
- **Charging:** each half uses its own USB-C, about 100 mA: about 40 hours from empty at 4000 mAh with lighting off. A 1-to-2 USB-C cable powers both from one source. Battery runtime has not been measured.
- **Mounting:** ten M2 mounting holes, screws and standoffs, with heat-set inserts in the printed case. See [[09 - case design]] and [[10 - assembly & build guide]].
