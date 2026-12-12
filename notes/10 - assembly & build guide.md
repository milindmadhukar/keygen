---
created: 2026-03-09
updated: 2026-12-12T20:00
name: 10 - assembly & build guide
---

# Assembly and build guide

How Keygen goes together: the tools, the order of work in phases, and the checks that catch the
costly mistakes. Every numbered step, measurement and part reference is in the full
[build guide](https://github.com/milindmadhukar/keygen/blob/main/INSTRUCTIONS.md).

![Which side each part goes on, left half from the front and from the back](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-overview.png)
*Everything except the switches goes on the back of the PCB.*

> [!info] The full guide
> Step by step, with every part reference and a troubleshooting table:
> [INSTRUCTIONS.md](https://github.com/milindmadhukar/keygen/blob/main/INSTRUCTIONS.md). For the
> bench, print [`keygen-reference.pdf`](https://github.com/milindmadhukar/keygen/releases/download/build/keygen-reference.pdf)
> at 100 % ("Actual size") and check its 100 mm ruler. Per-half parts by reference:
> [`fab/BOM.md`](https://github.com/milindmadhukar/keygen/blob/main/fab/BOM.md).

## At a glance

- **Bare boards, hand-soldered.** One PCB per half from JLCPCB. Left half references are 1xx,
  right half 2xx (Q101 on the left is Q201 on the right).
- **Back-side parts.** The switches are on the front; everything else is on the back.
- **Socketed controller.** The nRF52840 SuperMini plugs into machined pin sockets, chip and USB-C
  facing away from the PCB.
- **Gasket mount.** The plate and PCB float on Poron strips between the bottom shell and the top
  frame. The encoder and the OLED module are held in the top frame and plug into the PCB on short
  leads. Design: [[09 - case design]].
- **Firmware.** ZMK, one UF2 per half, copied onto the controller's USB drive.
- **Pace.** Several evenings per half. Test after every step.

## Order of work

The plate waits for the OLED modules; the case waits for the controller sockets, their pins and the
OLED modules. The boards can be soldered and tested in the meantime.

| Phase | Work | Starts when |
| :--- | :--- | :--- |
| 1. Order | Fit-test print, PCBs, every part | Day one |
| 2. Plate | Cut plates and plate foam | OLED modules arrived and checked |
| 3. Case | Print case, cut case foam | Sockets, pins and OLEDs measured |
| 4. Solder | Power parts to encoder header | PCBs and electronics arrived |
| 5. Board finish | OLED lead, standoffs, switch pads | Board passes its tests |
| 6. Plate and switches | Plate foam, plate, switches | Plates cut |
| 7. Case assembly | Inserts to top frame | Case printed |
| 8. Finish | Keycaps, knobs, pairing, final test | Case closed |

Files to order, print or cut are in the
[build release](https://github.com/milindmadhukar/keygen/releases/tag/build). Take them all from the
same release so the plate, foam and case match.

## Tools and supplies

- **Soldering:** temperature-controlled iron (300–350 °C, 320 °C for the LEDs) with a 1–1.6 mm
  chisel or bevel tip; 0.5–0.6 mm flux-core solder; no-clean flux paste; desoldering wick;
  heat-shrink tubing.
- **Handling:** fine straight tweezers, flush cutters, small sharp scissors, Kapton tape, and a
  magnifier (headband loupe, or a phone camera at 2–3×).
- **Measuring:** multimeter (continuity, diode mode, voltage, current) and calipers.
- **Cleaning:** isopropyl alcohol (90 % or more) and an old toothbrush.
- **Mechanical:** 1.3 mm hex key (button heads), 1.5 mm hex key (case screws), an iron tip or
  heat-set tool for the inserts, a fine hacksaw or cutting disc with pliers and a small file for
  the encoder shafts, a craft knife and steel ruler for the foam, a keycap and switch puller.
- **Glue and tape:** superglue (jumper plugs), hot glue (floor magnets, optionally the OLED pegs),
  thin double-sided tissue tape of 0.3 mm or less (battery, plate foam), a paint pen.
- **Flashing:** a USB-C cable and a computer. A USB-A to 2 × USB-C cable charges both halves from
  one port.

Guides: [GOLEM tools](https://golem.hu/guide/tools/),
[Mill-Max sockets](https://golem.hu/guide/mill-max/),
[heat-set inserts](https://www.youtube.com/watch?v=cyof7fYFcuQ).

## Soldering the board

Per half, in this order. The right half is the same with 2xx references.

1. **Inspect.** LED cut-outs milled cleanly; no short between B+, the LED rail and GND.
2. **Battery switch.** AO3401A Q101 and its 1 MΩ R101.
3. **LED supply.** C101, C103 and C104, and a wire from C103 pad 1 (B+) to C101 pad 1 (LED_VDD):
   the LEDs run from the battery rail. The TPS61023 boost U102 stays off the board.
4. **LED data.** C102 and the 330 Ω R105 by the first LED, and a wire across the buffer's footprint
   U103 from pad 2 to pad 4; C105 by the last LED. The 100 nF footprints beside each LED stay
   empty.
5. **Through-hole parts.** JST-PH BT101, reset button SW191 (GENERATE), slide switch SW190 at the
   top edge.
6. **Controller.** U101 on its sockets (see [[#Bring-up checks]] before soldering).
7. **Bring-up.** Flash, then the battery, LED rail and charge checks.
8. **LEDs.** LED101–LED133 in number order, a few at a time, each lit by the LED test build before
   the next.
9. **Diodes.** D101–D134, band to pad 1; D107 is the encoder's. Test each with the meter.
10. **Hotswap sockets.** 33, both joints concave.
11. **Encoder header and matrix test.** 1×5 right-angle header in J102, a five-wire lead to the
    EC11, then every key and the encoder.

Small parts go on one way: flux, a blob of solder on one pad, place the part with tweezers and
reflow the blob, check alignment under the magnifier, solder the rest, then go back over the first
joint. Practise on a spare board first: the PCB order brings five per half.

<p>
<img src="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-mosfet.png" alt="MOSFET close-up" width="24%">
<img src="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-socket.png" alt="Hotswap socket close-up" width="24%">
<img src="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-led.png" alt="LED close-up" width="24%">
<img src="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-diode.png" alt="Diode close-up" width="24%">
</p>

*Part close-ups from the back: the MOSFET, a hotswap socket, the reverse-mount LED (cut corner on
pad 1, GND) and the diode (band over the bar).*

### Assembly maps

Each map shows one side of one half with every reference. The back maps are drawn as the board lies
when turned over.

<p>
<img src="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-left-back.png" alt="Left half, back" width="49%">
<img src="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-right-back.png" alt="Right half, back" width="49%">
<img src="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-left-front.png" alt="Left half, front" width="49%">
<img src="https://github.com/milindmadhukar/keygen/releases/download/media/assembly-right-front.png" alt="Right half, front" width="49%">
</p>

*Back (top row) and front (bottom row) of each half. The front maps mark the mounting holes
H101–H105 and H201–H205.*

![The power parts of both halves seen from the back, with their references](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-power.png)
*The power parts beside each controller, from the back.*

## Bring-up checks

| Check | How | Expect |
| :--- | :--- | :--- |
| SuperMini VCC | Pad 16 on USB, before soldering | 3.3 V |
| Bootloader | `INFO_UF2.TXT` on its drive | nice!nano-compatible |
| Battery polarity | Red wire against the PCB's + pad | Red on + |
| Power switch | Battery in, slide the switch | Half turns on and off |
| LED rail | Battery in, C101 to GND | The battery voltage |
| Charge current | Meter in series with the battery, on USB | About 100 mA |
| Diodes | Diode mode, red on pad 2 | 0.5–0.7 V; OL reversed |
| Lighting | Normal build, SYS + `A` | Lighting on and off |
| Deep sleep | 60 s idle timeout | OLED dark, a key press wakes it |

- **Charging.** The SuperMini charges at its stock ~100 mA with its BOOST (BI-PROG) link left
  open: about forty hours for an empty 4000 mAh cell, an hour or two for a day's use. Leave the
  slide switch on while charging.
- **LED supply.** The LED rail is the battery rail, live whenever the half is on: the 33 dark
  LEDs draw about 33 mA, so a half is switched off when not in use. With no battery fitted,
  everything runs from USB, the LEDs included.
- **LED chain.** Data runs from P0.06 to LED101, then LED to LED in number order, so one bad joint
  darkens every LED after it.

> [!warning] Hazards
> - **Reversed battery** kills the controller. JST-PH packs come wired both ways: check every pack.
>   The slide switch does not protect against it (the battery MOSFET's body diode conducts).
> - **Battery unplugged** whenever you solder.
> - **Controller chip-side down** mirrors the pinout and puts the battery on a GPIO.
> - **BOOST link bridged** on the SuperMini runs the charger near 100 °C. Leave it open.
> - **SuperMini without a 3.3 V regulator** puts about 4.7 V on VCC and overdrives the OLED lines.
> - **OLED with GND and VCC swapped** is powered backwards. The label must read GND, VCC, SCL, SDA.
> - **No soldering after the switch pads** go on: a hot iron melts the Poron rings.
> - **LiPo pouch:** never press, fold or puncture it.
> - **Look-alikes:** ceramic capacitors are unmarked. Keep each value in its labelled bag.
> - **Hotswap sockets:** Kailh's Choc socket looks like the MX one. Push a switch into one loose
>   socket before soldering any.

## Case assembly

The order after the board is soldered and tested. The section drawings and dimensions are in the
full guide.

1. **OLED lead.** Four female-ended Dupont wires soldered into J101 from the back, four
   male-ended ones on the module, each set glued into a 4-pin plug and GND marked: the last
   soldering on the board. Check the boot animation and status screen.
2. **Standoffs.** At each of the five mounting holes: a 0.5 mm shim and an M2 × 3 mm standoff on
   the front, an M2 × 5 button head up from the back, snug.
3. **Switch pads.** A 0.5 mm Poron ring round each switch on the PCB's front, notches towards the
   switch clips. Seven per half are snipped where they meet a shim.
4. **Plate.** The 2 mm EVA plate foam taped under the plate, notches clear of the switch latches.
   The plate rests on the standoffs, unscrewed.
5. **Switches.** Dry-fit one first. Press each through the plate into its socket, a hand under the
   PCB. The tall 1.25u thumb switches are turned 90°.
6. **Inserts and magnets.** Eight M2 heat-set inserts in the top frame's underside at 230–245 °C,
   flush. Four 10 × 3 mm magnets per floor in hot glue: left half marked face out, right half
   marked face in.
7. **Battery and case foam.** The pouch taped into its bay, lead end towards BT101; the 5 mm EVA
   case foam round it.
8. **Encoder and OLED.** The encoder into the top frame's boss, washer and M7 nut from above,
   tightened only until it stops moving; the OLED module melted or glued onto its four pegs.
9. **Plate-and-PCB unit.** Poron strips (12 × 4 × 3 mm) on the 8 ledges; the battery lead plugged
   in; the encoder lead and the OLED's plug fed down through the encoder opening and plugged in under
   the PCB; the unit lowered in, controller end into its pocket; a second strip on each tab.
10. **Top frame.** The frame on, the OLED wires flat under the plate's web; 8 M2 × 16 screws up
    through the floor, evenly and snug.
11. **Finish.** Keycaps (26 × 1u and 7 × 1.25u per half), knobs, an 8 mm bumper in each of the four
    floor recesses, then pair and test every key, both encoders, both OLEDs, the LEDs and the split
    link on battery.

![Standoff, shim and plate mounting](attachments/assembly-standoffs.svg)
*A shim, standoff and screw at each mounting hole, and the fitted section under the plate.*

![Switch pad placement and clearance](attachments/assembly-switch-pads.svg)
*Peeling a switch pad, placing it round a switch, snipping it beside a standoff.*

**Fits inside the case:**

| Item | Value |
| :--- | :--- |
| PCB top to plate underside | 3.5 mm |
| Gap stack, bottom up | 0.5 Poron, 1.0 air, 2.0 EVA (mm) |
| Installed battery stack | 6.1 mm |
| Battery gap at full gasket travel | 2.9 mm |
| Underside parts, tallest | 2.0 mm |
| Battery to antenna end | ≥ 15 mm |
| Battery lead run in the case | About 50 mm |

A lead shorter than about 80 mm is plugged into BT101 before the cell is taped down. Placement:
[[14 - case & plate requirements#Inside the case (under the PCB)]].

## Flashing

The firmware is built by the
[Firmware workflow](https://github.com/milindmadhukar/keygen/actions/workflows/firmware.yml)
(artifact `keygen-firmware`, kept 90 days) or by `firmware/build.sh`.

| File | Use |
| :--- | :--- |
| `keygen_left-nice_nano.uf2` | Left half, with ZMK Studio |
| `keygen_right-nice_nano.uf2` | Right half |
| `keygen_left-led-test`, `keygen_right-led-test` | Bring-up: rolling rainbow, saves nothing |
| `settings_reset-nice_nano.uf2` | Clears pairing, both halves |

1. Plug the half into USB-C.
2. Double-press the reset button (GENERATE; through the floor's pinhole once cased). A drive named
   `NICENANO` appears.
3. Copy the half's UF2 onto it. The drive disconnects when done.

With firmware running, SYS + `B` (left) or SYS + `N` (right) also enters the bootloader. If the
halves do not pair, flash `settings_reset` to both, then the normal firmware. Key testers:
[keyboard-test.space](https://keyboard-test.space),
[keyboardchecker.com](https://keyboardchecker.com).

Symptoms and fixes: [troubleshooting](https://github.com/milindmadhukar/keygen/blob/main/INSTRUCTIONS.md#troubleshooting).

## What went wrong

The mistakes and bodges of the build, and what each one taught, are in [[18 - build log]].

## Related notes

- [[12 - final design]]: the design
- [[18 - build log]]: how the build went
- [[13 - bill of materials]]: parts to buy
- [[14 - case & plate requirements]]: battery placement and case openings
- [[15 - datasheet audit]]: orientation and polarity checks
- [[09 - case design]]: the case
- [[04 - firmware options]]: ZMK

### Video notes

- [[How To Build A Corne Keyboard - Beginners Guide]]: per-side component order, LED-chain
  technique, key testing with tweezers
- [[I Built My DREAM Keyboard from Scratch - Modular]]: build order from test plates to case, and
  mistakes to avoid
