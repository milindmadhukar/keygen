# Keygen firmware

Keygen runs [ZMK](https://zmk.dev) `main` (Zephyr 4.1), pinned to one commit in
[`west.yml`](west.yml). Each half is a nice!nano v2 (`nice_nano//zmk`) with its own build; the halves
talk over Bluetooth, with the left half as the central. The config builds; it has not yet run on
the boards.

## Layout

```
firmware/
├── build.yaml                      builds: keygen_left (with ZMK Studio), keygen_right, settings_reset
├── west.yml                        ZMK version
├── keygen.conf                     sleep, battery reporting, LEDs, encoders, OLED, mouse scroll
├── keygen.keymap                   the four layers below and the knob bindings
├── build.sh                        local build in ZMK's Docker image
└── boards/shields/keygen/
    ├── keygen.dtsi                 5 × 7 matrix (COL2ROW), both encoders, NFC pins as GPIO
    ├── keygen-layouts.dtsi         matrix transform and physical layout, from tools/gen_zmk_layout.py
    ├── keygen_left.overlay         left encoder
    ├── keygen_right.overlay        column offset, right encoder
    ├── boards/nice_nano_nrf52840_zmk.overlay   LED chain on P0.06 and its boost's enable on P0.08,
    │                                           OLED on I2C (P0.17/P0.20), P0.13 held on for its power
    └── Kconfig.*, keygen.zmk.yml
module/                             a ZMK module, loaded through ../zephyr/module.yml
├── CMakeLists.txt, Kconfig         KEYGEN_BATTERY_LIGHTING and its limits, KEYGEN_OLED_SCREENS
├── dts/bindings/behaviors/         keygen,behavior-battery-lighting (&kg_bl)
├── src/power/battery_lighting.c    the lighting on battery, built into both halves
├── src/display.c                   fills a kg_state from ZMK and draws src/ui on each half's OLED
├── src/ui/                         the OLED screens: plain C on a 128 × 64, 1-bit framebuffer
│   ├── kg_ui.c, kg_ui.h            status screens and the lighting menu, from one kg_state
│   ├── kg_boot.c                   the boot animation
│   ├── kg_gfx.c                    pixels, lines, boxes, dither, bitmaps, text
│   └── kg_assets.c                 fonts, icons and the logo, from tools/gen_oled_assets.py
└── sim/kg_sim.c                    the screens on a PC, through scripted scenes
```

[`keygen-layouts.dtsi`](boards/shields/keygen/keygen-layouts.dtsi) is generated from the same Redox
layout and key table as the PCB. Regenerate it after changing either:

```sh
python3 tools/gen_zmk_layout.py
```

## Keymap

The keycaps are blank. Key positions follow [`keygen.keymap`](keygen.keymap); the pictures are
drawn from it and from the physical layout, so the thumb keys and the knobs sit where they are on
the board. A held layer key is shown in red; blank keys fall through to the layer below.

```sh
python3 tools/render_keymap.py   # assets/keymap-*.svg, with keymap-drawer through uvx
```

### Base

![Base layer](../assets/keymap-base.svg)

- `Esc`: tap for Esc, hold for Ctrl.
- `Caps Word`: capitals until the end of the word.
- Shift, Ctrl and Alt are on the left half only. The right half's 1u thumb keys are `:` (above
  Backspace) and dictation (above Enter: Ctrl+Alt+Space, OpenWhispr's toggle); its outer bottom key is
  `_`.
- The two 1.25u thumb keys hold the NAV and FN layers. Holding both gives SYS.
- Left knob (the left key marked ↻): a scroll wheel on every layer; press for a middle click. With
  Super held, turning it walks Hyprland's workspaces (Super + mouse wheel).
- Right knob: volume; press to mute.

### NAV (hold the left 1.25u)

![Nav layer](../assets/keymap-nav.svg)

| Keys | Do |
|---|---|
| `H` `J` `K` `L` | ← ↓ ↑ → |
| `Y` `U` `I` `O` | Home, Page Down, Page Up, End |
| `A` `S` `D` `F` | Super, Alt, Ctrl, Shift |
| Right knob | Page Down / Page Up |

### FN (hold the right 1.25u)

![Fn layer](../assets/keymap-fn.svg)

| Keys | Do |
|---|---|
| `1` … `0`, `=`, `-` | F1 … F10, F11, F12 |
| `U` `I` `O` / `J` `K` `L` / `M` `,` `.` | Numpad 7 8 9 / 4 5 6 / 1 2 3 |
| `[` `]` | 0 and `.` |
| `Space` (left thumb) | Delete |
| `Caps Word` | Caps Lock |
| `Q` `W` | Print Screen, Insert |
| `S` `D` `F` | Previous, play/pause, next track |
| Right knob, its press | Screen brightness, play/pause |

### SYS (hold both 1.25u keys)

![System layer](../assets/keymap-system.svg)

| Keys | Do |
|---|---|
| `1` … `5`, held half a second | Bluetooth profile 1 … 5 |
| `=`, held a second and a half | Forget the current Bluetooth profile's pairing |
| `Q` `W` `E` | Output to USB, to Bluetooth, toggle |
| `A` `S` `D` `F` `G` | LEDs on/off, effect, hue, brighter, dimmer |
| `6` `7` `8` `9` `0` `-` | The same, then lighting on battery (as `Z`) |
| `Z` | Lighting on battery: allow or forbid (saved, forbidden at first; shown in ZMK Studio as Battery Lighting) |
| `Esc` | Unlock ZMK Studio |
| `T` / `Y` | Reset the left / right half |
| `B` / `N` | Bootloader on the left / right half |

## OLED screens

Each half's OLED runs the screens in [`module/src/ui`](module/src/ui) in place of ZMK's status
screen: [`module/src/display.c`](module/src/display.c) fills their state from ZMK and writes each
frame to the SSD1306. The right half is a split peripheral: ZMK gives it the link, its battery and
caps lock, but not the layer or the typing speed, so it shows BASE and an empty words-per-minute
graph. The firmware sets the OLED up at power-on, so plug a module in with the half switched off.
[`tools/render_oled.py`](../tools/render_oled.py) compiles the same screens on the PC and plays
scripted scenes through them; the videos below (MP4, linked from each picture) are its output,
pixel for pixel, at the panel's 2:1 with square pixels.

```sh
python3 tools/gen_oled_assets.py   # module/src/ui/kg_assets.{c,h}: fonts, icons and logo
python3 tools/render_oled.py       # assets/oled-*.mp4 and oled-{left,right}.svg (needs gcc, Pillow and ffmpeg)
```

### Boot

Stacked program windows with boxed title bars. On the left, star dust, a crescent moon and the
KEYGEN logo in outline, drawn in by a scan line; on the right, a serial that churns out of noise
and locks when the GENERATE button between the two spinning cubes presses itself. It runs 5 s on
each half, then dissolves into the status screen; a key press skips it.

| Left | Right |
|---|---|
| [![Left OLED boot: the KEYGEN logo drawn in over star dust and a crescent moon](https://github.com/milindmadhukar/keygen/releases/download/media/oled-boot-left-poster.png)](https://github.com/milindmadhukar/keygen/releases/download/media/oled-boot-left.mp4) | [![Right OLED boot: a serial generated and accepted between two spinning cubes](https://github.com/milindmadhukar/keygen/releases/download/media/oled-boot-right-poster.png)](https://github.com/milindmadhukar/keygen/releases/download/media/oled-boot-right.mp4) |

### Status

| Left | Right |
|---|---|
| [![Left OLED status: output, profiles, batteries, layers, modifiers and WPM](https://github.com/milindmadhukar/keygen/releases/download/media/oled-left-poster.png)](https://github.com/milindmadhukar/keygen/releases/download/media/oled-left.mp4) | [![Right OLED status: link, battery, the layer and a WPM graph](https://github.com/milindmadhukar/keygen/releases/download/media/oled-right-poster.png)](https://github.com/milindmadhukar/keygen/releases/download/media/oled-right.mp4) |

- Left: the output (USB, or the Bluetooth profile with ✓ when connected), the link to the right
  half and caps lock along the top; the five profiles (lit when active, outlined when paired,
  dotted when open) and the connection state; both batteries, with a bolt on USB power; the layers,
  the active one lit; Shift, Ctrl, Alt and Super, lit while held; and the words per minute.
- Right: the link and its own battery along the top, caps lock between them; the active layer in
  large type with a line on what it holds, sliding when it changes; and a graph of the last minute's
  words per minute, which turns to drifting stars after a few seconds idle.
- Coming back from idle, each screen opens like a CRT turning on.

### Lighting menu

Drawn for the right OLED, beside the right knob: power, effect (Solid, Breathe, Spectrum, Swirl),
hue, saturation, brightness and speed, with a note on battery power that the LEDs light only on USB
power. Nothing in the keymap opens it yet; the right knob sets the volume.

[![Right OLED lighting menu: power, effect, hue, saturation, brightness and speed](https://github.com/milindmadhukar/keygen/releases/download/media/oled-light-menu-poster.png)](https://github.com/milindmadhukar/keygen/releases/download/media/oled-light-menu.mp4)

## Hardware support

| | |
|---|---|
| Matrix | 5 rows × 7 columns per half, COL2ROW; the right half's columns are offset by 7 |
| Encoders | EC11 on each half, A on P0.10, B on P0.09 (NFC pins as GPIO); each press at row 0 / column 6 |
| OLED | 0.96 in. 128 × 64 SSD1306 per half on I2C (SDA P0.17, SCL P0.20, address 0x3C), mounted upside down so the image is turned 180°. Keygen's own screens ([`display.c`](module/src/display.c)): a boot animation, then the status (above). Blanks when idle. Powered from the nice!nano's 3.3 V output, which P0.13 keeps on |
| Mouse | Scroll only, for the left knob (ZMK pointing) |
| LEDs | 33 SK6812MINI-E per half on P0.06. ZMK's addressable RGB driver (`CONFIG_ZMK_RGB_UNDERGLOW`, `&rgb_ug`) runs them as one strip. The output is capped at 40 % (fresh-build initial PWM is about 16 % because ZMK scales its 40 % start value by that cap), and P0.08 (ext-power) enables the 5 V LED boost. The Keygen module ([`battery_lighting.c`](module/src/power/battery_lighting.c)) alone turns the lighting on and off, and saves what you set (on or off, brightness, lighting on battery): off when idle; on USB as you set it; on battery off unless SYS + `Z` allows it, and when allowed capped at half the brightness scale (20 % PWM), halved below 20 % charge and off below 10 %, each with 5 % of hysteresis. Each half follows its own USB and cell, so the halves can differ. Whenever the lighting is off, the module turns the boost off too. Check the rail voltage and current during bring-up ([logic audit](../docs/logic-audit.md)) |
| Host | USB-C on the left half or Bluetooth, 5 profiles; USB is used while plugged in |
| Split | Bluetooth, left half central |
| Battery | Both halves report their level to the host. On USB the level reads full: ZMK measures the controller's supply (VDDH), which then runs from USB |
| Sleep | Idle after 30 s: OLEDs and LEDs off, Bluetooth connected. Deep sleep after 1 hour idle, per half, never on that half's USB power. A key or knob press wakes a half from deep sleep by rebooting it; turning a knob does not |
| ZMK Studio | Live remapping over USB on the left half |

## Building

GitHub Actions builds every push that touches `firmware/`
([`.github/workflows/firmware.yml`](../.github/workflows/firmware.yml)); the UF2 files are in the
run's `keygen-firmware` artifact.

To build locally with Docker:

```sh
firmware/build.sh          # UF2s in firmware/out/
```

The first run downloads ZMK and Zephyr (several GB) into `~/.cache/keygen-zmk`. Both builds load
the Keygen module from the repository root's [`zephyr/module.yml`](../zephyr/module.yml): CI through
ZMK's workflow, `build.sh` through `-DZMK_EXTRA_MODULES`.

## Flashing

1. Plug the half in over USB-C and double-press its reset button (GENERATE). A drive called
   `NICENANO` appears.
2. Copy `keygen_left-nice_nano.uf2` to the left half, or `keygen_right-nice_nano.uf2` to the right.
   The drive disconnects when it is done.

Once the firmware is running, SYS + `B` or `N` also enters the bootloader.

To start pairing from scratch, flash `settings_reset-nice_nano.uf2` to both halves, then flash the
normal firmware again. Turn both halves on together so they pair with each other, then pair the
host to profile 1.
