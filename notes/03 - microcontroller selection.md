---
created: 2026-03-09
updated: 2026-12-03T18:00
name: 03 - microcontroller selection
---

# Controller

Each half runs on an **nRF52840 SuperMini**, socketed on the underside of the PCB with its USB-C port out through the top edge of the case. This note covers the module, its power path and how its pins are used.

![Both bare boards from below, each SuperMini socketed beside the battery connector, reset button and slide switch](https://github.com/milindmadhukar/keygen/releases/download/media/render-bare-bottom.png)
*The underside of both halves: the blue SuperMini sits under the inner edge, USB-C facing the top.*

## The module

- **Compatibility:** a nice!nano v2 clone with the same 24-pin Pro Micro header and pinout. The board uses no other pads.
- **MCU:** nRF52840, ARM Cortex-M4F at 64 MHz, 1 MB flash, 256 KB RAM.
- **Radio:** Bluetooth Low Energy, for the host and for the link between the halves.
- **USB:** the module's USB-C is the keyboard's USB port.
- **Footprint:** marbastlib's `nice_nano_H_USBup`, USB toward the top edge.
- **Firmware:** ZMK, built as the nice!nano v2 (`nice_nano//zmk`). Flash by double-tapping reset and copying a UF2. See [[04 - firmware options]].
- **Mounting:** low-profile machined round-pin sockets, so a module can be swapped. It hangs 4.72 mm below the PCB; the case reserves 9.4 mm under the board for it.

## Power

- **Charger:** an on-board TP4054 at its stock current of about **100 mA**, with the **BOOST** link on the module's back (an unfitted 0 Ω link) left **open**. An empty 4000 mAh cell takes about forty hours; a day's use takes an hour or two.
- **Battery protection:** the module has no over-discharge cut-off, so the battery carries its own protection board.
- **Power path:** on USB the module runs from USB through a diode, and a P-MOSFET takes the battery off its supply. The LED supply runs from the cell rail (B+), so bright white lighting can draw more than the charger supplies. With no battery fitted, the keys, OLED and Bluetooth run from USB and the LEDs have no supply.
- **Battery level:** reads full while plugged in, since ZMK measures the module's supply (VDDH).
- **Switched VCC:** an on-board MOSFET on P0.13 switches the 3.3 V VCC output (pad 16). On Keygen it powers only the OLED, and the firmware holds P0.13 high with a gpio-hog.
- **LED supply:** P0.08 is wired to the LED boost's enable. On the built boards the boost is removed and the LEDs run from the battery rail, so P0.08 has nothing to switch. See [[08 - electronics & components#Per-key RGB]].

> [!warning] Leave BOOST open
> Bridging the BOOST link puts 10 kΩ ∥ 2 kΩ on the TP4054's PROG pin, sets about 600 mA and runs the charger near 100 °C. Before soldering, confirm the link is open and check B+ (pad 13), GND and VCC (pad 16) with a multimeter.

## Pins

The nRF52840 has 21 usable GPIO, 18 of them on the Pro Micro edge pads. Keygen uses all 18 on both halves; the three inner pads (P1.01, P1.02, P1.07) stay unused. The budget is the same on both halves.

| Function | Pins | Count |
|---|---|---:|
| Matrix, 5 rows × 7 columns | Rows and columns | 12 |
| Encoder A / B | P0.10 / P0.09 | 2 |
| LED data | P0.06 | 1 |
| LED boost enable (unused as built) | P0.08 | 1 |
| OLED SDA / SCL | P0.17 / P0.20 | 2 |
| **Total** | | **18** |

- **LED data** is on P0.06, a full-speed pin.
- **OLED I2C** is on P0.17 (pad 5) and P0.20 (pad 6), both full-speed pins.
- **Encoder** A is on P0.10 (pad 23) and B on P0.09 (pad 24), the NFC pins, set up as GPIO with `nfct-pins-as-gpios`.
- **LED supply:** P0.08 high enables the LED boost's footprint; the built boards run the LEDs from the battery rail instead.
- Pin restrictions are checked against the nRF52840 datasheet in [[15 - datasheet audit]]. Full pad-by-pad map: [[12 - final design#Controller pin map]].

## Related notes

- [[04 - firmware options]]: ZMK
- [[05 - pcb design]]: schematic and routing
- [[06 - split architecture]]: how the halves connect
- [[08 - electronics & components]]: the parts around the controller

## Resources

- [nice!nano documentation](https://nicekeyboards.com/docs/nice-nano/), the pinout the SuperMini shares
- [ZMK supported hardware](https://zmk.dev/docs/hardware)

### Video notes

- [[How To Build A Corne Keyboard - Beginners Guide]]: socketing the controller with Mill-Max pins
