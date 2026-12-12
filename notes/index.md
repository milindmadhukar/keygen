---
created: 2026-03-09T19:08
updated: 2026-12-12T20:00
title: Keygen Custom Keyboard
name: Keygen Custom Keyboard
---
# Keygen Custom Keyboard

**Keygen** is a wireless split ergonomic keyboard built from scratch: 66 QWERTY keys on the Redox layout, a knob and an OLED screen on each half, and per-key RGB under smoke translucent caps. Each half has an nRF52840 controller running ZMK, a LiPo battery and a two-layer PCB designed in KiCad 10, in a gasket-mounted 3D-printed PETG case. It reaches the computer over Bluetooth or USB-C. Built and in daily use since December 2026; the story is in [[18 - build log]]. Repository: [milindmadhukar/keygen](https://github.com/milindmadhukar/keygen).

<video src="https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-turntable.mp4" poster="https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-turntable-poster.jpg" controls preload="none" playsinline width="100%"></video>
*Both halves on a turntable, lit through the switches and caps (Blender render).*

## Notes

| Note | Covers |
|---|---|
| [[01 - overview]] | What Keygen is, and its status |
| [[02 - layout design]] | Key layout, thumb cluster, layers |
| [[03 - microcontroller selection]] | The nRF52840 SuperMini controller |
| [[04 - firmware options]] | ZMK |
| [[05 - pcb design]] | PCB design and fabrication |
| [[06 - split architecture]] | The two halves and their link |
| [[07 - switch & keycap selection]] | Switches, keycaps, sound |
| [[08 - electronics & components]] | Parts on the board |
| [[09 - case design]] | The gasket-mounted case |
| [[10 - assembly & build guide]] | Soldering, bring-up, flashing |
| [[11 - learning resources & references]] | Sources and references |
| [[12 - final design]] | The whole design (source of truth) |
| [[13 - bill of materials]] | Shopping list |
| [[14 - case & plate requirements]] | What the case and plate must fit |
| [[15 - datasheet audit]] | The PCB checked against each datasheet |
| [[16 - hardware reference]] | Electronics, PCB rules, plate, case, foam, artwork |
| [[17 - building from source]] | Scripts that generate the design and outputs |
| [[18 - build log]] | How the build went: timeline, cost, mistakes and lessons |

## Video notes

Notes distilled from saved build videos, in the [[video notes]] subfolder.

| Video | Used for |
|---|---|
| [[How To Build A Corne Keyboard - Beginners Guide]] | Soldering, LEDs, flashing |
| [[Designing Keyboard PCBs with KiCad]] | KiCad workflow, schematic to Gerbers |
| [[How Im Designing My Dream Keyboard - Dungeon Delver]] | Split design process |
| [[I Built a Ridiculous Keyboard by Hand - Dactyl-Manuform]] | Hand-wired split build |
| [[I Built My DREAM Keyboard from Scratch - Modular]] | From-scratch build, PCB mistakes |
