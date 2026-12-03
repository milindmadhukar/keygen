---
created: 2026-03-09
updated: 2026-12-03T18:00
name: 06 - split architecture
---

# Split architecture

Keygen is **two separate halves**, each with its own nRF52840 controller and LiPo, linked over Bluetooth. This note covers what each half does, how they talk, and how each is powered.

<video src="https://github.com/milindmadhukar/keygen/releases/download/media/oled-boot-right.mp4" poster="https://github.com/milindmadhukar/keygen/releases/download/media/oled-boot-right-poster.png" autoplay loop muted playsinline width="100%"></video>
*The right half's boot animation: a serial generated and accepted between two spinning cubes.*

## The two halves

| Half | ZMK role | Talks to |
|---|---|---|
| Left | Central | Host and right half |
| Right | Peripheral | Left half only |

- **Left:** scans its keys and encoder, receives the right half's events, and talks to the host. Its OLED shows output, profiles, both batteries, layer and modifiers.
- **Right:** scans its keys and encoder and sends the events to the left. Its OLED shows its own battery and link, the layer and typing speed the left sends it, and the lighting menu.
- **Firmware:** one build per half, flashed by double-tapping that half's reset button (GENERATE) and copying its UF2.

## Links

| Link | Connection | Switching |
|---|---|---|
| Keyboard to host | Bluetooth, 5 profiles, or USB-C on the left | USB wins while plugged in |
| Left to right | Bluetooth split | Bonds on first boot |

- **Profiles and output:** on the System layer.
- **Pairing:** the halves bond to each other on first boot. The `settings_reset` build clears the bond.
- **Latency:** the right half may skip at most 3 connection events (`CONFIG_ZMK_SPLIT_BLE_PREF_LATENCY=3`, 7.5 ms each), so a command from the left, such as a lighting change, reaches it within about 30 ms.
- **Keygen's link:** the left half sends the right the lighting settings, a shared clock, and the layer, typing speed and modifiers for its screen (`firmware/module/src/link.c`).

## Power per half

![Locator picture of the SK12D07VG5 slide switch on the back of the board, knob out over the top edge](https://github.com/milindmadhukar/keygen/releases/download/media/assembly-part-slide-switch.png)
*Each half's power switch, an SK12D07VG5 at the top edge, drives a P-MOSFET that carries the battery current.*

- **Battery:** a LiPo pouch with its own protection board, on a JST-PH connector, switched by a slide switch driving a P-MOSFET. Capacity, size and placement: [[12 - final design#Power]].
- **Charging:** from that half's own USB-C through the controller's charger, at its stock ~100 mA with the BOOST link left open. An empty 4000 mAh cell takes about forty hours with the lighting off; a day's use takes an hour or two.
- **One cable for both:** a 1-to-2 USB-C cable supplies both halves from one USB source.
- **On USB:** the controller runs from USB, while the LED supply still draws from the cell rail.
- **No battery fitted:** the keys, OLED and Bluetooth run from USB; the LEDs have no supply.
- **Drain:** the right half (peripheral) uses less than the left (central).

### Lighting and the battery

The per-key LEDs are the biggest load.

- **On USB:** the lighting runs as set.
- **On battery:** off unless allowed from the System layer (a saved setting, off by default). When allowed: capped at half the brightness scale, halved below 20 % charge, off below 10 %.
- **LED supply:** P0.08 switches off the MOSFET switch ahead of the 5 V boost whenever the lighting is off, so the dark LEDs draw nothing.
- **Bring-up check:** measure the LED rail on battery as described in the [logic audit](https://github.com/milindmadhukar/keygen/blob/main/docs/logic-audit.md).

The ZMK [power profiler](https://zmk.dev/power-profiler) estimates battery life for a given setup.

## Sleep

- **Idle after 30 s** without a key on either half: OLEDs and LEDs off, Bluetooth connected. A key on the left keeps the right awake.
- **Deep sleep after 1 hour**, timed by each half on its own, never while that half has USB power.
- **Waking:** a key or knob press reboots the half out of deep sleep; turning a knob does not wake it.

The rest of the configuration (encoders, screens, lighting): [[04 - firmware options]].

## Related notes

- [[01 - overview]]: the project
- [[03 - microcontroller selection]]: the nRF52840 controller
- [[04 - firmware options]]: ZMK
- [[05 - pcb design]]: the per-half PCB
- [[08 - electronics & components]]: the per-half parts

## Resources

- [ZMK split keyboards](https://zmk.dev/docs/features/split-keyboards)
- [ZMK power profiler](https://zmk.dev/power-profiler)
- [Split keyboard database](https://yal-tools.github.io/ergo-keyboards)
- r/ErgoMechKeyboards

### Video notes

- [[How Im Designing My Dream Keyboard - Dungeon Delver]]: each half as an independent unit
- [[How To Build A Corne Keyboard - Beginners Guide]]: per-side PCBs and per-side flashing
