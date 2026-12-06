---
created: 2026-10-19
updated: 2026-12-03T18:00
name: 13 - bill of materials
tags:
  - keyboards
---
# Bill of materials

Parts and quantities for both halves. The **Buy** column includes spares; source links are a starting point for ordering.

![The populated underside of both boards](https://github.com/milindmadhukar/keygen/releases/download/media/render-bottom.png)
*Controllers, sockets, LEDs and power components on the two boards (render).*

For current orders, prices and alternatives, see the [shopping checklist](https://github.com/milindmadhukar/keygen/blob/main/bom/CHECKLIST.md). The full source table is [bom.csv](https://github.com/milindmadhukar/keygen/blob/main/bom/bom.csv).

## Electronics

| Part | Specification | Need | Buy | Source |
|---|---|---:|---:|---|
| Controller | nRF52840 SuperMini, a nice!nano v2 clone: same 24-pin Pro Micro header and pinout (ZMK board nice_nano//zmk) | 2 | 5 (pack of 5) | [AliExpress, A+A+A Store](https://www.aliexpress.com/item/1005007383270623.html) |
| Controller sockets | Machined round-pin female header, 1×12, plus machined round male pins, 1×12 | 4 + 4 strips | 10 × 1×40 female + 2 × 1×40 male | [Robu.in, machined male pins](https://robu.in/product/361019140sg107601-jiln-2-54x1-9machined-pin-header-1x40p-180-l7-65-upper-pinpoint0-46-bottom-pinpoint0-46-au1u-pps/) |
| Hotswap sockets | Kailh MX hotswap socket (CPG151101S11) | 66 | 70 (7 packs of 10) | [Meckeys, Kailh Hot-swap Socket](https://meckeys.com/shop/accessories/keyboard-accessories/key-switches/kailh-hot-swap-socket/), pack of 10 |
| Diodes | 1N4148W, SOD-123 (Diodes Incorporated 1N4148W-7-F) | 68 | 80 | [Robu.in, 1N4148W-7-F](https://robu.in/product/1n4148w-7-f-diodes-incorporated-100v-independent-type-1-25v150ma-4ns-300ma-sod-123-switching-diodes-rohs/) |
| Per-key LEDs | SK6812MINI-E (reverse mount, 3.2×2.8 mm) | 66 | 100 | LCSC (~$0.08 each) / AliExpress "SK6812MINI-E" 100-pack |
| LED boost converter | TI TPS613222ADBVR, fixed 5 V synchronous boost, SOT-23-5 (U102/U202) | 2 | 5 | [Robu.in, TPS613222ADBVR](https://robu.in/product/tps613222adbvr-texas-instruments-boost-type-fixed-5v-900mv5-5v-sot-23-5-dc-dc-converters-rohs/), SKU R216467 |
| LED boost inductor | TDK TMS322512ALM-1R0MTAA, 1 µH, 4.6 A saturation, 1210 (L101/L201) | 2 | 5 | [Robu.in, TMS322512ALM-1R0MTAA](https://robu.in/product/tms322512alm-1r0mtaa-tdk-4a-1uh-%c2%b120-4-6a-37m%cf%89-1210-inductors-smd-rohs/) |
| LED boost capacitors | 22 µF 16 V X7R, 1206 (C101/C104, C201/C204) | 4 | 10 | [Robu.in, CS3216X7R226K160NRI](https://robu.in/product/cs3216x7r226k160nri-samwha-16v-22uf-x7r-%c2%b110-1206-multilayer-ceramic-capacitors-mlcc-smd-smt-rohs/) |
| 10 µF capacitors | 10 µF 25 V X7R, 1206 (Samwha CS3216X7R106K250NRI; C103/C105, C203/C205) | 4 | 10 | [Robu.in, CS3216X7R106K250NRI](https://robu.in/product/cs3216x7r106k250nri-samwha-25v-10uf-x7r-%c2%b110-1206-multilayer-ceramic-capacitors-mlcc-smd-smt-rohs/) |
| LED switch resistors | 100 kΩ (R103/R104, R203/R204), 1206 | 4 | 10 | [Robu.in, 100 kΩ 1 %](https://robu.in/product/rc1206fr-13100kl-yageo-250mw-thick-film-resistors-%c2%b1100ppm-%e2%84%83-%c2%b11-100k%cf%89-1206-chip-resistor-surface-mount-rohs/) |
| LED data buffer | TI SN74LV1T125DBVR, single buffer, SOT-23-5 (U103/U203) | 2 | 5 | [Robu.in, SN74LV1T125DBVR](https://robu.in/product/sn74lv1t125dbvr-texas-instruments-buffer-74lv1t125-1-6-v-to-5-5-v-sot-23-5/) |
| Data resistor | 330 Ω 1 %, 0805 (R105/R205) | 2 | 10 | [Robu.in, RC0805FR-07330RL](https://robu.in/product/rc0805fr-07330rl-yageo-res-thick-film-0805-330-ohm-1-0-125w1-8w-%c2%b1100ppm-c-pad-smd-t-r/) |
| LED capacitors | 100 nF X7R, 0805 (C102/C202 at the buffer; C111–C143, C211–C243 optional, beside the LEDs) | 2 (+ 66 optional) | 20 | [Robu.in, CC0805KKX7R0BB104](https://robu.in/product/cc0805kkx7r0bb104-yageo-100v-100nf-x7r-%c2%b110-0805-multilayer-ceramic-capacitors-mlcc-smd-smt-rohs/) |
| Rotary encoder | EC11 with push switch, 20 mm D shaft (half shaft) | 2 | 2 | [Robu.in, Hongyan EC11](https://robu.in/product/hongyan-ec11h-7ce20p1zd20-rotary-encoder-with-push-button-switch-vertical-plug-in-5-pin/) |
| Encoder header | 1×5 right-angle male pin header, 2.54 mm (cut from the OLED header's 1×40 strips) | 2 | — | Covered by the OLED header strips |
| Encoder lead | Female–female jumper wires, 2.54 mm | 10 | 10 | Already owned |
| Knob | Aluminium amplifier knob, 17 mm across, 13 mm tall, for a 6 mm D shaft (AliExpress option "D halfshaft 17x13") | 2 | 2 | Robu.in / Amazon.in "potentiometer knob aluminium 6mm" |
| OLED | 0.96 in. 128×64 OLED module, SSD1306, I2C, 4-pin (GND VCC SCL SDA) | 2 | 2 | Robu.in: search "0.96 inch OLED I2C SSD1306" |
| OLED header | 1×4 right-angle male pin header, 2.54 mm (cut from a 1×40 strip) | 2 | 5 strips | [AliExpress, DQLZV Official Store](https://www.aliexpress.com/item/1005006149080284.html), option 5PCS |
| OLED lead | Female–female jumper wires, 2.54 mm | 8 | 8 | Already owned |

## Power

| Part | Specification | Need | Buy | Source |
|---|---|---:|---:|---|
| Battery | KP 357090P 3.7 V LiPo pouch, 3.5 × 70 × 90 mm, listed 4000 mAh, bare leads | 2 | 3 | [Makerbazaar, KP 357090](https://makerbazar.in/products/kp-357090-3-7v-4000mah-lithium-polymer-rechargeable-battery) |
| Battery protection board | Single-cell (1S) 3.7 V lithium protection board, 3 A over-current; B+/B− to the cell, P+/P− out | 2 if needed | 3 | [Makerbazaar, 1S 3A protection board](https://makerbazar.in/products/3-7v-bms-1s-3a-18650-lithium-battery-protection-board) |
| Battery cable | 2-pin JST-PH 2.0 plug (PHR-2 type) with pre-crimped wires, single head | 2 | 10 + 5 | [Makerbazaar, JST PH 2.0 female with wire](https://makerbazar.in/products/jst-ph-2-0mm-female-connector-with-wire-11-inch), 2-pin |
| Battery connector | JST-PH 2-pin, side-entry through-hole (S2B-PH-K-S) | 2 | 10 | Robu.in "JST PH 2.0 2 pin" |
| P-channel MOSFETs | AO3401A P-channel MOSFET, SOT-23 (Q101/Q102, Q201/Q202) | 4 | 10 | Robu.in / Lamington Road |
| LED switch driver | AO3400A N-channel MOSFET, SOT-23 (Q103/Q203) | 2 | 5 | [Robu.in, AO3400A](https://robu.in/product/1-month-warranty-414/), SKU R209179 |
| Gate resistors | 1 MΩ resistor, 1206 (R101/R102, R201/R202) | 4 | 20 | Robu.in / Lamington Road |
| Y cable | USB-A to 2 × USB-C cable, 1.8 m, black, data and charging | 1 | 1 | [AliExpress, Asia Market Choice Store](https://www.aliexpress.com/item/1005012373354214.html), option Black 1.8m |
| Power switch | Shou Han SK12D07VG5 right-angle SPDT slide switch (through-hole, 4 mm knob, 2 mm travel) | 2 | 5 | Robu.in "SK12D07VG5" |
| Reset button | 6×6 mm tactile switch, through-hole, 5 mm tall (SW_PUSH_6mm_H5mm) | 2 | 10 | Robu.in / StacksKB |

## Fabrication

| Part | Specification | Need | Buy | Source |
|---|---|---:|---:|---|
| Main PCBs | 2-layer FR4, 1.6 mm, lead-free HASL, 1 oz, black mask, left and right designs (each half ~16 × 13 cm) | 2 | 5 + 5 | [Lion Circuits](https://lioncircuits.com/) as a fallback (Bengaluru, ₹3,400 per design) |

## Switches & keycaps

| Part | Specification | Need | Buy | Source |
|---|---|---:|---:|---|
| Switches | Akko V3 Lavender Purple Pro: tactile, 5-pin, 40 gf operating / 55 gf bump, 3.8 mm travel, clear PC top, POM stem | 66 | 90 (2 × 45) | [StacksKB, pack of 45](https://stackskb.com/store/akko-v3-lavender-purple-pro-switch-pack-of-45/) |
| Keycaps | Blank DSA PBT, smoke translucent (LBlack), 52 × 1u, 14 × 1.25u, every key the same | 66 | 60 × 1u (50 + 10); 20 × 1.25u | AliExpress, SZElectronic Store, all in one order to Australia: [1u, 50pcs LBlack](https://www.aliexpress.com/item/1005008827240220.html), [1u, 10pcs LBlack](https://www.aliexpress.com/item/1005010720096151.html), [1.25u, 20pcs LBlack](https://www.aliexpress.com/item/1005008827506189.html) |

## Case

| Part | Specification | Need | Buy | Source |
|---|---|---:|---:|---|
| Case | 3D-printed PETG, gasket-mounted: a bottom shell and a top frame per half (case/bottom/stl/, case/top/stl/) | 2 + 2 | 2 + 2 | [Robu.in 3D printing service](https://robu.in/product/3d-printing-service1/), PETG black, 0.2 mm, 90 % infill |
| Switch plate | 3D-printed PETG, black, 1.5 mm, solid: one per half (case/plate/stl/keygen-{left,right}-plate-print.stl) | 2 | 2 | [Robu.in 3D printing service](https://robu.in/product/3d-printing-service1/), PETG black, 0.1 or 0.15 mm layers, 100 % infill |
| Heat-set inserts | M2 × 3 mm brass heat-set inserts, for a 3.2 mm hole | 16 | 25 | Robu.in / StacksKB |
| Case screws | M2 × 16 mm socket head (ISO 4762) | 16 | 1 pack of 50 | [AliExpress, HZYUEGOU](https://www.aliexpress.com/item/32966941844.html), option 304 stainless steel / M2 / 16mm |
| Plate standoffs | M2 × 3 mm brass hex female-female standoffs, on a 0.5 mm shim (together the MX plate-to-PCB height) | 10 | 15 | [AliExpress](https://www.aliexpress.com/item/1005008798318304.html) |
| Standoff shims | DIN 988 shim washers, M2: 2 × 5 × 0.5 mm, stainless | 10 | 15 | [AliExpress](https://www.aliexpress.com/item/1005002301164770.html) |
| Plate screws | M2 × 5 mm button head (ISO 7380), 3.5 mm head | 10 | 20 | [AliExpress](https://www.aliexpress.com/item/32967225441.html) |
| Gaskets | Poron strip, 80 × 4 × 3 mm, cut into 12 mm pieces (12 × 4 × 3 mm) | 32 pieces | 1 pack of 20 strips | [AliExpress, gasket Poron strip](https://www.aliexpress.com/item/1005004800667967.html), option 80x4x3MM |
| Switch pads | Poron ring switch pads, 0.5 mm, open middle | 66 | 1 pack of 120 | [AliExpress, Apc Accessories Store](https://www.aliexpress.com/item/1005009936259305.html), option PORON |
| Plate foam | EVA foam sheet, 2 mm, A4, black | 2 sheets | 2 (pack of 10) | [Amazon.in, pack of 10](https://www.amazon.in/dp/B0H4D6P874) |
| Case foam | EVA foam sheet, 5 mm, A4, black | 2 sheets | 2 (pack of 5) | [Amazon.in, pack of 5](https://www.amazon.in/dp/B0D2NJD4DK) |
| Steel plates | Self-adhesive round steel plates, 40 mm, about 0.6 mm thick, black (the plates sold for magnetic phone mounts) | 2, 4 with stands | 5 (pack of 5) | [Amazon.in, LIRAMARK 5 Round Plates](https://www.amazon.in/dp/B0D6N3WY1T) |
| Tenting wedges | 3D-printed PETG, optional, 13°: one per half (case/wedge/stl/) | 2 | 2 | [Robu.in 3D printing service](https://robu.in/product/3d-printing-service1/), PETG black, 0.2 mm, 20 % infill |
| Floor magnets | Neodymium disc magnets, 10 × 3 mm, N35 | 8 | 10 | [AliExpress, N35 10 × 3 mm](https://www.aliexpress.com/item/1005010134212551.html), option 10x3-10piece |
| Rubber feet | Self-adhesive silicone bumpers, clear, domed, 8 mm across, 3 mm tall | 16 | 100 (pack of 100) | [Amazon.in, HASTHIP 3x8mm](https://www.amazon.in/dp/B083DTH5HL) |
| Wrist rests | Memory foam wrist rest, black, 130 mm wide, 18 mm tall, fabric top, non-slip base | 2 | 2 | [Amazon.in, Techzere](https://www.amazon.in/dp/B08R41X5V6) |

## Tools

| Part | Specification | Need | Buy | Source |
|---|---|---:|---:|---|
| Soldering | Temperature-controlled iron, 0.5–0.6 mm solder, fine tweezers, solder wick | — | — | Robu.in / Lamington Road |
| Testing | Multimeter, IPA, thin double-sided tape for the battery and the plate foam (0.3 mm at most) | — | — | Robu.in / Amazon.in |
| Flux | No-clean 559 flux paste, 10 ml syringe | — | 1 | [Amazon.in, SCHOFIC UV-559](https://www.amazon.in/dp/B0F4RKKKX7) |
| Kapton tape | Polyimide tape, 12 mm wide, 33 m; and an 8 mm roll | — | 2 rolls | [Amazon.in, AR Kapton 12 mm](https://www.amazon.in/dp/B0DQYJ7569) |
| Puller | 2-in-1 keycap and switch puller, steel wire | — | 1 | [StacksKB Switch Puller + Keycap puller](https://stackskb.com/store/switch-puller-keycap-puller/) |
