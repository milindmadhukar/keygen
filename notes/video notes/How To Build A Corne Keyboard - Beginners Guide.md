---
created: 2026-06-16
name: How To Build A Corne Keyboard - Beginners Guide
source: https://www.youtube.com/watch?v=vzDTdLaAzXc
type: video-note
updated: 2026-12-03T18:00
---
# How to Build a Corne Keyboard

A Cherry Corne v3 kit assembly walkthrough covering hand-soldered SMD parts, hotswap sockets, socketed controllers, OLEDs, QMK flashing and a printed case. Use its soldering demonstrations alongside [[10 - assembly & build guide|Keygen's build guide]].

[![Corne keyboard assembly tutorial](https://img.youtube.com/vi/vzDTdLaAzXc/hqdefault.jpg)](https://www.youtube.com/watch?v=vzDTdLaAzXc)
*Watch the Corne soldering and assembly demonstration.*

## Assembly shown

1. Prepare an adjustable iron (350–370 °C for the video's lead-free solder), no-clean flux, wick, tweezers and ventilation. Tin the tip; tack one SMD pad, position the component, then solder the remaining pads.
2. Solder 42 diodes, 6 underglow and 21 per-key LEDs per side, observing the marked diode stripe and LED corner. Check the chain as you go: an open data connection stops later LEDs.
3. Seat and solder 21 Kailh MX sockets per side, then the TRRS jack, reset switch and OLED socket. Socket the Elite-C on Mill-Max pins; mount the OLED using trimmed diode legs.
4. Flash QMK via Configurator and Toolbox, test each socket, then install the case, switches and keycaps. The printed case supports adjustable tenting legs.

## Watch points

| Time | Topic |
|---|---|
| [05:38](https://www.youtube.com/watch?v=vzDTdLaAzXc&t=338s) | Soldering tools |
| [08:20](https://www.youtube.com/watch?v=vzDTdLaAzXc&t=500s) | Diode polarity |
| [09:38](https://www.youtube.com/watch?v=vzDTdLaAzXc&t=578s) | LED orientation |
| [12:33](https://www.youtube.com/watch?v=vzDTdLaAzXc&t=753s) | Hotswap sockets |
| [14:30](https://www.youtube.com/watch?v=vzDTdLaAzXc&t=870s) | Controller sockets |
| [17:39](https://www.youtube.com/watch?v=vzDTdLaAzXc&t=1059s) | QMK flashing |
| [21:47](https://www.youtube.com/watch?v=vzDTdLaAzXc&t=1307s) | Socket testing |

## Keygen

Keygen's diodes, reverse-mount SK6812MINI-E LEDs and Kailh sockets are also hand-soldered. Check the actual Keygen LED footprint and polarity marks before powering the strip; the Corne's orientation is not a substitute. Keygen uses ZMK and a wireless split, so follow [[10 - assembly & build guide]] and [the firmware instructions](https://github.com/milindmadhukar/keygen/blob/main/firmware/README.md) for flashing and testing.
