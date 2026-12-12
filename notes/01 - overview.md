---
created: 2026-03-09
updated: 2026-12-12T20:00
name: 01 - overview
---
# Overview

Keygen is a one-off, flat, wireless split keyboard on the Redox layout, built across the whole stack: the PCB in KiCad, the ZMK firmware and a 3D-printed case. This note lists what it has; the full specification is [[12 - final design]], and the story of the build is [[18 - build log]].

![Keygen, both halves lit under smoke translucent caps](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-hero.jpg)
*Both halves in their black PETG case, each with its knob and OLED on the inner edge (Blender render).*

## What Keygen has

### Layout

- **Two separate halves**, each placed independently on the desk.
- **66 keys**, QWERTY, column-staggered: six columns per hand plus an extra bottom row.
- **Thumb cluster** per hand: a 2×2 block (two 1u over two 1.25u, rotated 30°) plus one 1.25u key.
- **Hotswap sockets** (Kailh MX): switches change without soldering.

Details: [[02 - layout design]].

### Electronics

- **Controller:** an nRF52840 SuperMini per half, hidden under the PCB, running ZMK.
- **Connectivity:** USB-C on each half through the case; Bluetooth to the host (5 profiles) and between the halves.
- **Power:** a LiPo battery per half.
- **OLED screen** (0.96 in., 128×64) per half. After a boot animation the left shows output, Bluetooth profiles, both batteries, layer, modifiers and words per minute; the right shows its own battery, the link, the layer, typing speed and the lighting menu.
- **Per-key RGB** (SK6812MINI-E) with Keygen's own lighting effects.
- **Rotary encoder** on each half's inner edge: the left scrolls (press: play/pause, double tap: middle click), the right sets the volume (press: mute).

### Sound

- **Creamy and quiet:** light tactile switches and foam layers in the case. See [[07 - switch & keycap selection]].

## Built

Keygen is finished and in daily use since 10 December 2026: both halves soldered, flashed, cased
and typing, with every key, both knobs, both OLEDs and the per-key lighting working.

| Stage | Done |
|---|---|
| Layout, schematic and PCB | October–November 2026; DRC clean, [[15 - datasheet audit]] |
| PCBs ordered (JLCPCB) | 14 November 2026, arrived 20 November |
| Boards soldered and running ZMK | 25–28 November 2026 |
| Case and plates printed, foam laser-cut | 7–8 December 2026 |
| Closed up and in daily use | 10 December 2026 |

As built, the LEDs run straight from each half's battery rail: the board's 5 V boost was removed
after it would not start, and the OLEDs connect through a Dupont lead under the PCB. Both stories,
and the rest of what went wrong, are in [[18 - build log]].
