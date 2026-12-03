# Encoder mount

![Section and top view of the encoder mount](../assets/encoder-mount-mockup.svg)

Each EC11 clamps to the top frame and connects to the PCB by a five-wire lead. The plate and PCB float clear of it; knob presses bear on the case. `tools/gen_case.py` and `tools/gen_plate.py` generate the parts. `tools/check_mechanical.py` checks clearances across 1.5 mm downward, 1 mm upward and 0.5 mm lateral gasket travel.

## Mount

The [HongYan EC11H](https://robu.in/wp-content/uploads/2025/08/DATASHEET-EC11H-7CE20P1ZD20F10-%E8%A7%84%E6%A0%BC%E4%B9%A6.pdf)
has an M7 × 0.75 bushing, a nut 10 mm across flats and 2 mm thick, and an Ø11.5 × 0.3 mm washer. Its
bushing goes through a hole in the frame from below, and the washer and nut clamp it from above,
under the knob. Heights are from the top of the PCB.

| Feature | Size (mm) | Height above PCB (mm) |
|---|---:|---:|
| Encoder body | 12 × 11.7 | 0–6.5 |
| Boss; hole | Ø15; Ø7.3 | 6.5–9.0 |
| Anti-rotation cheeks | 1.2 × 9 | down to 4.5 |
| Washer and nut | Ø11.5 × 0.3; 10 AF × 2 | 9.0–11.3 |
| Knob underside | — | 14.5; pushed: 13.7 |
| Plate opening | 18 × 18 | — |
| PCB opening | 18 × 20 | — |

The cheeks flank the body. The knob underside clears the deck by 5.5 mm at rest and the nut by 2.4 mm when fully pushed. Cut the shaft to 19 mm above the body (1 mm off the drawing's 20 mm); its 11 mm blind bore leaves 9 mm of D flat inside the knob.

The D flat begins 16.5 mm above the PCB; the hub sits 2 mm inside the knob. Measure the delivered knob before setting `KNOB_DEPTH` and `KNOB_HUB_UP` in [`tools/case_geometry.py`](../tools/case_geometry.py).

## Test coupon

Generate the 30 × 30 mm boss-and-cheeks test print with `tools/regen.py --force encoder-mockup`. Fit the delivered encoder, washer, nut and knob before cutting the shaft or printing the case. Local generated files: `case/mockup/encoder-panel-test.stl` and `case/mockup/encoder-mount-assembled.step`.

## Lead

J102/J202 is a 1×5 right-angle 2.54 mm male header on the PCB back. Its pins point away from the thumb keys. Glue five female–female jumper plug ends into a single 5-pin plug; cut the other ends 100 mm away and solder them to the encoder. Plug in with the frame laid beside the half. The plug lies under the PCB; fold excess lead into the foam bay beneath the opening.

| Pin | Encoder terminal | Net |
|---:|---|---|
| 1 (square pad, outer end) | A | `ENC_A` |
| 2 | C | `GND` |
| 3 | B | `ENC_B` |
| 4 | S1 | `COL6` |
| 5 | S2 | `K06`, to the diode D107 / D207 on the PCB |
