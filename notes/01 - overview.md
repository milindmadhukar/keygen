---
created: 2026-03-09
updated: 2026-12-03T18:00
name: 01 - overview
---
# Overview

Keygen is a one-off, flat, wireless split keyboard on the Redox layout, built across the whole stack: the PCB in KiCad, the ZMK firmware and a 3D-printed case. This note lists what it has and where the build stands; the full specification is [[12 - final design]].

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

## Status

As of 2026-12-03.

| Item | State |
|---|---|
| Layout, schematic, keymap | Done |
| PCB | Done, DRC clean |
| Datasheet audit | Done ([[15 - datasheet audit]]) |
| Manufacturing files | Done |
| Rev 1 boards | Ordered 2026-11-14, built |
| Firmware | Running on rev 1 |
| Rev 2 PCB | Designed, not ordered |
| Switch plate and case | Designed ([[09 - case design]]), fit-checked |
| Case print | Not printed yet |

- **Rev 1:** both halves are assembled on the bench. Keys, knobs, OLED screens and per-key lighting work, running Keygen's own OLED screens and lighting in ZMK.
- **Rev 2:** a switched 5 V LED supply, and the reset button moved clear of the battery connector.
