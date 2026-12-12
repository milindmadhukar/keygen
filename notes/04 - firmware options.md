---
created: 2026-03-09
updated: 2026-12-03T18:00
name: 04 - firmware options
---

# Firmware

Keygen runs **ZMK** with a Keygen module for the per-key lighting and the OLED screens. This note covers what the firmware does and how it is built and flashed; the keymap and full hardware table are in the repo's [firmware README](https://github.com/milindmadhukar/keygen/blob/main/firmware/README.md).

<video src="https://github.com/milindmadhukar/keygen/releases/download/media/oled-boot-left.mp4" poster="https://github.com/milindmadhukar/keygen/releases/download/media/oled-boot-left-poster.png" autoplay loop muted playsinline width="100%"></video>
*The left OLED's boot animation: the KEYGEN logo drawn in over star dust and a crescent moon.*

## ZMK

- **Version:** ZMK `main` on Zephyr 4.1, pinned to one commit in `firmware/west.yml`.
- **Board:** each half builds as the nice!nano v2 (`nice_nano//zmk`).
- **Language:** C on Zephyr RTOS, MIT licence.
- **Docs:** [zmk.dev/docs](https://zmk.dev/docs).

## What the firmware does

- **Split:** the left half is the Bluetooth central, the right half the peripheral. One build per half. See [[06 - split architecture]].
- **Host:** USB-C on the left half, or Bluetooth with up to 5 paired hosts. USB is the output while plugged in.
- **Power:** idle after 30 s, deep sleep after an hour without USB power.
- **LED supply:** ZMK's external power control drives P0.08, the LED boost's enable, and the module turns it off whenever the lighting is off. On the built boards the LEDs run from the battery rail, so the lighting is turned off by sending them black.
- **Encoders:** both are defined in the shared `.dtsi`; the right one runs on the peripheral. The left knob scrolls through ZMK's mouse emulation (`CONFIG_ZMK_POINTING`); the right sends volume, page and brightness keys. Mapping: [[12 - final design#Knobs]].
- **Displays:** Keygen's own screens on each half's SSD1306 OLED (`firmware/module/src/display.c`): a 5 s boot animation, then the status. They blank when the keyboard goes idle. A gpio-hog holds P0.13 high so the OLED keeps its 3.3 V supply.
- **ZMK Studio:** live keymap changes over USB on the left half, no reflash needed.

### OLED screens

| Half | Shows |
|---|---|
| Left | Output, profiles, both batteries, link, layer, modifiers, WPM |
| Right | Link, own battery, layer, WPM graph |

- **Caps lock** shows on both halves.
- **Right half:** the left sends it the layer, typing speed and modifiers over Keygen's link (`firmware/module/src/link.c`).
- **Lighting menu:** on the right OLED, opened with SYS + the right knob's press.

### Per-key lighting

Keygen's module (`firmware/module/src/light.c`, effects in `firmware/module/src/fx`) drives the 33 SK6812MINI-E per half in place of ZMK's RGB underglow, over SPI (`ws2812-spi`) from P0.06.

- **Effects:** 18, computed from each key's place on the board. The left half sends the right its settings and clock, so effects cross both halves as one picture.
- **Colour:** Spectrum or one of 12 colours, with brightness, speed and direction.
- **Controls:** the System layer, or the lighting menu on the right OLED.
- **On battery:** off unless allowed (a saved setting, off by default). When allowed: capped at half the brightness scale, halved below 20 % charge, off below 10 %.

Effects and settings: [[12 - final design#Per-key lighting]].

## Building and flashing

1. **Config:** `firmware/` holds the keymap, `keygen.conf` and the shield under `firmware/boards/`; the Keygen module is `firmware/module/`.
2. **Build:** a push to GitHub runs the firmware workflow, which produces a UF2 per half. `firmware/build.sh` builds the same locally in ZMK's Docker image.
3. **Flash:** double-tap the half's reset button (GENERATE) and copy its UF2 to the `NICENANO` drive that appears.

Build details: [[12 - final design#Firmware: ZMK]] and [[17 - building from source]].

## Related notes

- [[03 - microcontroller selection]]: the nRF52840 SuperMini
- [[06 - split architecture]]: how the halves connect
- [[10 - assembly & build guide]]: flashing during the build

## Resources

- [ZMK documentation](https://zmk.dev/docs)
- [ZMK split keyboards](https://zmk.dev/docs/features/split-keyboards)
- [ZMK hardware support](https://zmk.dev/docs/hardware)
- [ZMK power profiler](https://zmk.dev/power-profiler)
- [ZMK Discord](https://zmk.dev/community/discord/invite)
- [r/ErgoMechKeyboards](https://www.reddit.com/r/ErgoMechKeyboards/)
