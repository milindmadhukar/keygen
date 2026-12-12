# Keygen firmware

Keygen runs [ZMK](https://zmk.dev) `main` (Zephyr 4.1), pinned to one commit in
[`west.yml`](west.yml). Each half is a nice!nano v2 (`nice_nano//zmk`) with its own build; the halves
talk over Bluetooth, with the left half as the central.

![Keygen OLED and encoder](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-oled.jpg)
*OLED and encoder on the assembled half.*

## Layout

```
firmware/
├── build.yaml                      left, right, settings-reset and LED-test builds
├── west.yml                        ZMK version
├── keygen.conf                     sleep, battery reporting, LEDs, encoders, OLED, mouse scroll
├── keygen.keymap                   four main layers, LIGHT overlay, knob bindings
├── build.sh                        local build in ZMK's Docker image
└── boards/shields/keygen/
    ├── keygen.dtsi                 5 × 7 matrix (COL2ROW), both encoders, NFC pins as GPIO
    ├── keygen-layouts.dtsi         matrix transform and physical layout, from tools/gen_zmk_layout.py
    ├── keygen_left.overlay         left encoder
    ├── keygen_right.overlay        column offset, right encoder
    ├── boards/nice_nano_nrf52840_zmk.overlay   LED chain on P0.06, the LED boost's enable on P0.08,
    │                                           OLED on I2C (P0.17/P0.20), P0.13 held on for its power
    └── Kconfig.*, keygen.zmk.yml
module/                             a ZMK module, loaded through ../zephyr/module.yml
├── CMakeLists.txt, Kconfig         KEYGEN_LIGHTING and its limits, KEYGEN_OLED_SCREENS
├── dts/bindings/behaviors/         keygen,behavior-lighting (&light), keygen,behavior-link
├── include/dt-bindings/keygen/     lighting.h: the &light commands
├── src/light.c                     the per-key lighting: settings, battery rules, &light, the menu
├── src/link.c                      the left half to the right: lighting, a shared clock, screen state
├── src/profiles.c                  one Bluetooth host at a time: a profile change drops the others
├── src/fx/                         the lighting effects: plain C, from each key's place on the board
│   ├── kg_fx.c, kg_fx.h            the effects, colours and settings
│   └── kg_fx_leds.c                every LED's key and position, from tools/gen_zmk_layout.py
├── src/display.c                   fills a kg_state from ZMK and draws src/ui on each half's OLED
├── src/ui/                         the OLED screens: plain C on a 128 × 64, 1-bit framebuffer
│   ├── kg_ui.c, kg_ui.h            status screens and the lighting menu, from one kg_state
│   ├── kg_boot.c                   the boot animation
│   ├── kg_gfx.c                    pixels, lines, boxes, dither, bitmaps, text
│   └── kg_assets.c                 fonts, icons and the logo, from tools/gen_oled_assets.py
└── sim/kg_sim.c                    the screens on a PC, through scripted scenes
```

[`keygen-layouts.dtsi`](boards/shields/keygen/keygen-layouts.dtsi) and
[`kg_fx_leds.c`](module/src/fx/kg_fx_leds.c) are generated from the same Redox layout and key table
as the PCB. Regenerate them after changing either:

```sh
python3 tools/gen_zmk_layout.py
```

## Keymap

The keycaps are blank. [`keygen.keymap`](keygen.keymap) defines the positions shown in these generated diagrams. Held layer keys appear red; blank keys fall through.

```sh
python3 tools/render_keymap.py   # assets/keymap-*.svg, with keymap-drawer through uvx
```

### Base

![Base layer](../assets/keymap-base.svg)

- `Esc`: tap for Esc, hold for Ctrl.
- `Caps Word`: capitals until the end of the word.
- The left 1u thumb keys are Ctrl and Shift. The right half's are Alt (above Backspace) and
  dictation (above Enter: Ctrl+Alt+Space, OpenWhispr's toggle); its outer bottom key is `_`.
- The right extra row is `[` `]` `-` `+`, so `-` and `+` sit side by side; `{` `}` are Shift + `[` `]`.
- The two 1.25u thumb keys hold the NAV and FN layers. Holding both gives SYS.
- Left knob (the left key marked ↻): a scroll wheel on every layer; tap its press to play/pause,
  double-tap it for a middle click. With Super held, turning it walks Hyprland's workspaces
  (Super + mouse wheel).
- Right knob: volume; press to mute. SYS + its press opens the lighting menu (LIGHT, below).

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
| `G` | Print Screen |
| `S` `D` `F` | Previous, play/pause, next track |
| Right knob, its press | Screen brightness, play/pause |

### SYS (hold both 1.25u keys)

![System layer](../assets/keymap-system.svg)

| Keys | Do |
|---|---|
| `1` … `5`, held half a second | Bluetooth profile 1 … 5; hosts on the other profiles are disconnected |
| `=`, held a second and a half | Forget the current Bluetooth profile's pairing |
| `Q` `W` `E` | Output to USB, to Bluetooth, toggle |
| Right knob press | The lighting menu on the right OLED (LIGHT, below) |
| `A` `S` `D` `F` `G` | LEDs on/off, next effect, next colour, brighter, dimmer |
| `6` `7` `8` `9` `0` `-` | The same, then lighting on battery (as `Z`) |
| `Z` | Lighting on battery: allow or forbid (saved, forbidden at first) |
| `Esc` | Unlock ZMK Studio |
| `T` / `Y` | Reset the left / right half |
| `B` / `N` | Bootloader on the left / right half |

### LIGHT (the lighting menu)

![Light layer](../assets/keymap-light.svg)

Open while the lighting menu is on the right OLED; every other key types as on the layers below.

| Keys | Do |
|---|---|
| Right knob | Change the field shown |
| Right knob press | The next field |
| `Esc` | Close the menu; it also closes after 20 s without input |

### Trainer

[`tools/gen_trainer.py`](../tools/gen_trainer.py) builds a page that drills the keys away from the
letters: symbols, their Shift forms, NAV, FN and the thumbs. It asks for a key, checks what is typed,
and after a miss shows the layer's diagram with the key and the layer or Shift key lit; Lines mode
types short code and shell lines. It favours the keys missed or slow, and keeps its scores in the
browser. `tools/regen.py` keeps it current with the keymap.

```sh
xdg-open tools/trainer/keygen-trainer.html
```

## Lighting

Keygen drives its 66 per-key LEDs itself ([`module/src/light.c`](module/src/light.c)), with the
effects in [`module/src/fx`](module/src/fx), in place of ZMK's RGB underglow. Each effect is drawn
from every key's place on the board, so waves, beams and spirals cross both halves as one picture:
the left half sends the right its settings and its clock ([`module/src/link.c`](module/src/link.c)).
`&light` sets them, from the System layer or the lighting menu; both halves save them.

| Effect | |
|---|---|
| Solid | One colour; in Spectrum, a rainbow laid across the board |
| Cycle | The whole board through the spectrum; in one colour, a slow drift round it |
| Swirl | The spectrum along each half's chain, turning |
| Wave, Rise | A wave across the board, or up it |
| Mirror | A wave from the middle out to both edges |
| Cross | A column and a row of light crossing each half |
| Beam, Sweep | A bar of light across the board, or down it row by row, a fading trail behind |
| Sine | A sine wave travelling along the rows |
| Spiral, Windmill | A spiral, or three blades, turning about each half's middle |
| Snake | A snake back and forth along the rows of both halves |
| Meteors | Meteors falling across the board, tails behind them |
| Ripples | Rings spreading from keys at random |
| Chaos | Every key twinkling in a colour of its own |
| Glow, Splash | A pressed key lights then fades, or sends a ring out across its half |

- Colour: Spectrum, red, orange, yellow, lime, green, teal, cyan, blue, purple, magenta, pink or
  white. In one colour, the rainbow effects become waves of brightness in it.
- Brightness 5-100 % in steps of 5, of the brightest the LEDs are allowed (40 % PWM); speed 1-5;
  direction forward or reverse, for the effects that move one way.
- On USB, the lighting runs as set; on battery, only if allowed (below, LEDs).

## OLED screens

[`module/src/display.c`](module/src/display.c) fills the OLED screen state from ZMK; [`module/src/ui`](module/src/ui) draws it to each SSD1306. The left half sends layer, WPM and modifier state to the right; ZMK supplies the right half's link, battery and caps-lock state. Plug in an OLED only with its half switched off. [`tools/render_oled.py`](../tools/render_oled.py) compiles the same UI on a PC to produce the linked MP4 previews.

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
  the active one lit; Shift, Ctrl, Alt and Super, lit while held; and the words per minute over
  the last 5 s, from typing keys only (letters, digits, symbols, Space, Enter, Backspace, Tab, Esc),
  so the knobs don't count.
- Right: the link and its own battery along the top, caps lock between them; the active layer in
  large type with a line on what it holds (on Base, what the LEDs show), sliding when it changes;
  and a graph of the last minute's words per minute, which turns to drifting stars after a few
  seconds idle.
- Coming back from idle, each screen opens like a CRT turning on.

### Lighting menu

On the right OLED, beside the right knob, opened with SYS + the knob's press: a live preview of
the effect across both halves' keys, then one field at a time, large: effect, colour, brightness,
speed, direction, lights on or off, and lighting on battery. Turning the knob changes the field,
pressing it moves to the next; the dots along the bottom show where the field is. On battery power
with lighting on battery forbidden, the field's name alternates with OFF ON BATTERY.

[![Right OLED lighting menu: a preview of the effect, then effect, colour, brightness, speed and direction](https://github.com/milindmadhukar/keygen/releases/download/media/oled-light-menu-poster.png)](https://github.com/milindmadhukar/keygen/releases/download/media/oled-light-menu.mp4)

## Hardware support

| Feature | Configuration |
|---|---|
| Matrix | 5 rows × 7 columns per half, COL2ROW; the right half's columns are offset by 7 |
| Encoders | EC11 on each half, A on P0.10, B on P0.09 (NFC pins as GPIO), the right half's A and B swapped in [`keygen_right.overlay`](boards/shields/keygen/keygen_right.overlay) to match its wiring; each press at row 0 / column 6 |
| OLED | 128 × 64 SSD1306; I2C at 0x3C |
| Mouse | Scroll only, for the left knob (ZMK pointing) |
| LEDs | 33 SK6812MINI-E per half on the battery rail; P0.06 data; P0.08 the LED boost's enable, which the built boards bypass |
| Host | USB-C on the left half or Bluetooth, 5 profiles, one host connected at a time ([`profiles.c`](module/src/profiles.c)); USB is used while plugged in |
| Split | Bluetooth, left half central |
| Battery | Both halves report charge level to the host |
| Sleep | Idle at 30 s; deep sleep at 1 hour |
| ZMK Studio | Live remapping over USB on the left half |

- **OLED:** 0.96-inch module mounted upside down with a 180°-rotated image; SDA P0.17, SCL P0.20. The boot and status screens blank when idle. P0.13 holds the nice!nano's 3.3 V supply on.
- **LED policy:** [`light.c`](module/src/light.c) updates at 30 fps, capped at 40 % PWM. Fresh builds start on Cycle/Spectrum at half brightness. Lighting stops on idle. On USB it follows its setting; on battery SYS + `Z` must allow it. Battery lighting is capped at half the brightness scale (20 % PWM), halves below 20 % charge and stops below 10 %, with 5 % hysteresis. Each half follows its own cell and USB state; when lighting stops, the LEDs are sent black and P0.08 goes low. On the built boards the LEDs run straight from the battery rail, so the dark LEDs still draw about 33 mA.
- **Battery reporting:** ZMK reads VDDH, so the host reports full charge while USB powers the controller.
- **Sleep:** After 30 s without key activity on either half, the LEDs and OLEDs switch off but Bluetooth stays connected. A key on the left keeps the right awake. Each half deep-sleeps after an hour of idle, except on its own USB power. A key or knob press reboots it to wake; knob rotation does not.

## Building

GitHub Actions builds left, right, settings-reset and per-half LED-test UF2s on pushes that touch `firmware/`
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

Once the firmware is running, SYS + `B` or `N` also enters the bootloader. For per-half LED bring-up, flash `keygen_left-led-test-nice_nano.uf2` or `keygen_right-led-test-nice_nano.uf2`, then restore the normal image. The test runs a swirl without saving settings; see [the build guide](../INSTRUCTIONS.md) for electrical checks.

To start pairing from scratch, flash `settings_reset-nice_nano.uf2` to both halves, then flash the
normal firmware again. Turn both halves on together so they pair with each other, then pair the
host to profile 1.
