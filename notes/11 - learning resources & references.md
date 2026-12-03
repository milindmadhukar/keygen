---
created: 2026-03-09
updated: 2026-12-03T18:00
name: 11 - learning resources & references
---

# Learning resources and references

The documentation, tools, shops and community builds behind Keygen, grouped by topic. The project itself lives at [milindmadhukar/keygen](https://github.com/milindmadhukar/keygen); [[12 - final design]] describes the finished board.

![[Pasted image 20260426015004.png]]
*A community split with OLEDs, per-key RGB and an encoder on each half.*

## Layout

| Resource | Use |
| --- | --- |
| [mattdibi/redox-keyboard](https://github.com/mattdibi/redox-keyboard) | Base layout (MIT); key coordinates in `img/redox-layout.json` |
| [Keyboard Layout Editor](http://www.keyboard-layout-editor.com/) | View and edit the Redox KLE file |
| [Hand anatomy vs. 15 keyboard geometries](https://www.reddit.com/r/ErgoMechKeyboards/comments/1x48qa5/i_modeled_15_keyboard_geometries_and_human_hand/) | Reach and stagger compared across layouts |

## Firmware: ZMK

| Resource | Use |
| --- | --- |
| [ZMK documentation](https://zmk.dev/docs) | Configuration, behaviours, keymaps |
| [Split keyboards](https://zmk.dev/docs/features/split-keyboards) | Central and peripheral halves |
| [Encoders on the peripheral](https://zmk.dev/blog/2023/10/05/zmk-sotf-6) | Encoder on the peripheral half |
| [Lighting](https://zmk.dev/docs/features/lighting) | ZMK's LED lighting features |
| [Displays](https://zmk.dev/docs/features/displays) | OLED status screens |
| [Power profiler](https://zmk.dev/power-profiler) | Battery-life estimates |
| [ZMK Studio](https://zmk.dev/docs/features/studio) | Live remapping without flashing |
| [ZMK Discord](https://zmk.dev/community/discord/invite) | Help and debugging |

## Controller

- **[nice!nano v2](https://nicekeyboards.com/nice-nano/)**: docs and pinout. The nRF52840 SuperMini on each half shares both.
- **[GOLEM: Pro Micro pinout](https://golem.hu/article/pro-micro-pinout/)**: the footprint format the controller uses.

## PCB

| Resource | Use |
| --- | --- |
| [KiCad](https://www.kicad.org/) 10 | Schematic and PCB editor |
| [marbastlib](https://github.com/ebastler/marbastlib) | Footprint library (CERN-OHL-P v2), git submodule |
| [Keebio-Parts](https://github.com/keebio/Keebio-Parts.pretty) | Footprint library (MIT), git submodule |
| [kiswitch](https://github.com/kiswitch/kiswitch) | MX switch 3D model |
| [Freerouting](https://github.com/freerouting/freerouting) | Autorouter for the signal traces |
| [JLCPCB](https://jlcpcb.com/) | PCB fab |
| [Ruiqi Mao's keyboard PCB guide](https://github.com/ruiqimao/keyboard-pcb-guide) | KiCad keyboard PCB tutorial |
| [ai03 PCB designer guide](https://wiki.ai03.me/books/pcb-design/chapter/pcb-designer-guide) | KiCad keyboard PCB tutorial |
| [GOLEM: keyboard matrix](https://golem.hu/guide/keyboard-matrix/) | Rows, columns and diodes |
| [GOLEM: rotary encoders](https://golem.hu/guide/rotary-encoder-programming/) | Encoder signals and decoding |

## Parts and shops

Every part, with prices and links, is in [[13 - bill of materials]].

| Shop | Parts |
| --- | --- |
| [A+A+A Store](https://www.aliexpress.com/item/1005007383270623.html) (AliExpress) | nRF52840 SuperMini controllers |
| [Robu.in](https://robu.in/product/hongyan-ec11h-7ce20p1zd20-rotary-encoder-with-push-button-switch-vertical-plug-in-5-pin/) | Hongyan EC11 encoders |
| Robu.in | JST-PH, MOSFETs, passives, slide switches |
| [SZElectronic Store](https://www.aliexpress.com/item/1005008827240220.html) (AliExpress) | Blank DSA keycaps, every size |
| AliExpress | Poron switch pads, gasket strips |
| Amazon.in | EVA foam |

## Building and testing

- **[GOLEM guides](https://golem.hu/guide/)**: keyboard building basics, including [tools](https://golem.hu/guide/tools/) and [Mill-Max sockets](https://golem.hu/guide/mill-max/).
- **[build123d](https://build123d.readthedocs.io/)**: the Python CAD library the case is written in.
- **Key testers**: [keyboard-test.space](https://keyboard-test.space), [keyboardchecker.com](https://keyboardchecker.com).
- **Typing practice**: [keybr.com](https://www.keybr.com/), [Monkeytype](https://monkeytype.com/).

## Community builds

From r/ErgoMechKeyboards and GitHub.

| Build | Useful for |
| --- | --- |
| [Third Redox, First Wireless](https://www.reddit.com/r/ErgoMechKeyboards/comments/1fpv3d7/) | Wireless Redox build |
| [DIY Wireless Redox](https://www.reddit.com/r/ErgoMechKeyboards/comments/wafgyf/) | Redox on nice!nano |
| [The Wolf](https://www.reddit.com/r/ErgoMechKeyboards/comments/1x8d8sb/introducing_the_wolf_keyboard/) | Wireless ZMK; column stagger, weight |
| [Dactyl CC](https://www.reddit.com/r/ErgoMechKeyboards/comments/1tp0r9s/dactyl_cc_heavy_balanced_and_uncompromising_split/) | Wireless ZMK with ZMK Studio |
| [Elora Hyper Case](https://www.reddit.com/r/ErgoMechKeyboards/comments/1ls6857/) | Aggressive stagger for small hands |
| [Harite](https://github.com/dlip/harite) | Open-source BLE and USB split |

- **The Wolf**: about 4.76 mm of column stagger; its builder wished it were heavier.

![[Pasted image 20260426015030.png]]
*A sculpted split with wooden palm rests.*

![[Pasted image 20260426015052.png]]
*A sculpted split with separate thumb clusters and blank keycaps.*

## Build videos

Each video has a takeaways note in [[video notes]].

| Video | Covers |
| --- | --- |
| [[How To Build A Corne Keyboard - Beginners Guide\|Build a Corne]] | Soldering, LED chain, part order |
| [[Designing Keyboard PCBs with KiCad\|Keyboard PCBs in KiCad]] | Schematic to Gerbers |
| [[How Im Designing My Dream Keyboard - Dungeon Delver\|Dungeon Delver]] | Independent split halves, prototyping |
| [[I Built My DREAM Keyboard from Scratch - Modular\|Project Mode]] | From-scratch workflow, PCB mistakes |
| [[I Built a Ridiculous Keyboard by Hand - Dactyl-Manuform\|Dactyl-Manuform]] | Hand-wiring, heavy base |
