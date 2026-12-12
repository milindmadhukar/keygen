---
created: 2026-12-12
updated: 2026-12-12T20:00
name: 18 - build log
---
# Build log

How Keygen went from a plan to the keyboard on the desk, between October and December 2026: the
timeline, what it cost, everything that went wrong, and what each mistake taught. It was the first
soldering project of its builder, done with an iron, flux, tweezers and a multimeter, coached step
by step. The steps themselves are in the
[build guide](https://github.com/milindmadhukar/keygen/blob/main/INSTRUCTIONS.md); this note is
the story behind them.

![Keygen, both halves lit under smoke translucent caps](https://github.com/milindmadhukar/keygen/releases/download/media/render-studio-hero.jpg)
*The design as rendered before anything was built (Blender).*

## Timeline

| Date (2026) | Milestone |
|---|---|
| 19 Oct | The build plan, the layout and the first generated schematics |
| 31 Oct | The AliExpress order: 16 store orders, shipped to Australia and carried to India |
| 8 Nov | Amazon.in order |
| 14 Nov | PCBs ordered from JLCPCB (5 left + 5 right); the Robu electronics and the StacksKB switches ordered the same day |
| 16–20 Nov | Switches, foam and the Robu parcel arrive; the PCBs arrive on 20 Nov |
| 21 Nov | Soldering starts: power parts first |
| 24 Nov | The AliExpress parcel reaches India: controllers, LEDs, sockets, magnets |
| 25 Nov | First key registers, tested with tweezers on the left half |
| 26 Nov | All 66 hotswap sockets soldered; first LEDs lit, then both halves; both knobs and the first OLED working |
| 28 Nov | The keyboard works fully over USB, lighting included |
| 7–8 Dec | Case and plates printed at a local shop; foam laser-cut |
| 10 Dec | Case arrives, the halves are closed up, Keygen goes into daily use |
| 12 Dec | Keymap and firmware settled; build complete |

## What it cost

The shopping list priced the whole keyboard with spares at about ₹23,000 (October 2026 prices and
exchange rates), before printing the case and plates. The PCBs were US$33.94 for both designs with
UPS shipping, after a US$5 coupon, plus ₹2,147 paid to UPS on delivery. Every order, part and price
is in the [shopping checklist](https://github.com/milindmadhukar/keygen/blob/main/bom/CHECKLIST.md).

## What went wrong

### Ordering

- **Parts smaller than they looked.** The Robu parcel brought the LED boost (a TPS61023 in SOT-563:
  1.6 mm square, six legs 0.5 mm apart), the SOT-23-5 buffer, 0805 resistors and SOD-123 diodes. On
  screen they were "hand-solderable"; in the hand they were specks. The build guide gained a table
  of real part sizes and a practice run on a spare board.
- **A capacitor out of stock.** The 10 µF capacitor in the parts list was gone by order day; a
  Samwha part took its place.
- **A battery shop that wasn't there.** The first battery seller looked defunct on a closer look;
  the cells came from Makerbazaar instead, with protection boards fitted.
- **UPS on the PCBs.** The boards came by UPS: ₹1,014 of duty and a ₹960 + GST disbursement fee,
  ₹2,147 on delivery for a US$34 order. Imports now go by any other courier.
- **The keycap parcel.** One AliExpress parcel, the 1.25u caps among it, sat with a courier for
  eleven days after a "vehicle problem".
- **Foam thicker than listed.** The "5 mm" and "2 mm" EVA measured 5.2–5.5 mm and 1.55 mm. The
  case was redrawn for the measured foam before it was printed.

### The board

- **Choc sockets in an MX bag.** The hotswap sockets on hand were labelled CPG151101S11, the MX
  part, but were Kailh's Choc sockets, which do not take MX pins. 80 MX sockets came from Meckeys,
  and all 66 were soldered by 26 November. Lesson: push one switch into one socket before soldering
  any.
- **Solder bridges round the boost.** Bridges formed between the boost's capacitors and its
  inductor on both halves. The one between two capacitors on the same net was harmless; the one to
  the inductor came off with flux and wick. Lesson: check which neighbouring pads share a net
  before panicking.
- **The charger at 100 °C.** An early version of the guide said to bridge the SuperMini's
  charge-boost pads for about 300 mA. Bridged, they put about 1.65 kΩ on the charger's PROG pin,
  about 600 mA, and both chargers ran near 100 °C. The bridges came off; both halves charge at the
  stock 100 mA. Lesson: read the clone board's own schematic and measure its charge current.
- **The LED boost that never started.** Both TPS61023 boosts were soldered, three spares went in
  the attempts, and none switched: enable at 3.29 V, input 3.95 V, output 0.19 V, and no ground found
  under the chip. Reflowing did not help; whether it was a ground joint or heat damage was never
  settled. The fix: lift the boost off and run a wire from C103 pad 1 (the battery rail) to C101
  pad 1 (the LED rail). The LEDs have run straight off the battery since, at 3.0–4.2 V, inside their
  3.7–5.5 V rating for most of the charge.
- **The buffer that passed nothing.** With the rail live, the left half's LED data buffer still sent
  no data to the first LED. It was lifted too, and a wire across its footprint (pad 2 to pad 4)
  takes the data straight from the controller; at battery voltage the controller's 3.3 V data is
  high enough for the LEDs. Minutes later, every LED on the left half lit; the right half got the
  same two wires and followed within the hour.
- **The cost of the bypass.** The controller can no longer cut the LED supply, so 33 dark LEDs draw
  about 33 mA per half whenever it is on, and the slide switch turns a half off only on battery. A
  half is switched off when not in use, or used on USB.
- **A stuck Super key.** Testing keys by bridging controller pins with tweezers caught several
  pins at once and lost a key release. Lesson: test at the socket pads.
- **The ghosting number row.** On the left half, holding one key of the number row reported the
  rest of the row, then one press typed `=123=123…`, switched Bluetooth profiles and wiped a
  pairing. Pulling a switch did not help; reseating the controller cleared it only for a while.
  The suspects were a partly seated socket pin, or a leak through flux between the socket tails
  where ROW0 runs beside the OLED's clock line. It is fixed now. Along the way the Bluetooth
  profile keys were changed to need a hold, so a phantom press cannot switch hosts.

### Firmware and pairing

- **LEDs only red.** The LED test build lit everything red: a saved lighting state from the normal
  firmware overrode its effect. The test build now sets its own.
- **A dark OLED that wasn't broken.** The firmware sets the screen up only at boot, so a module
  plugged into a running half stays dark until a reset.
- **Pairing the wrong half.** Both halves advertise as "Keygen"; pairing the computer with the
  right half took it away from the left. Both halves got `settings_reset`, and only the left half
  is ever paired with a computer.
- **Lighting lag.** The right half's lighting trailed the left by about 200 ms until the split
  link's updates were made faster.
- **A knob that turned backwards.** After its lead was rewired, the right knob turned the volume the
  wrong way; A and B were swapped in its firmware overlay.
- **A pairing that hung.** On 12 December the computer saw Keygen but every pairing stayed "in
  progress"; powering the Bluetooth adapter off and on cleared it.

### The case

- **No polycarbonate plate.** The plates were planned in 1.5 mm polycarbonate, cut by a router,
  but no 1.5 mm sheet could be found. They were 3D-printed in black PETG instead, at a local shop,
  with no printer at hand for a test strip, so two pairs were printed with 13.9 mm and 14.0 mm switch cut-outs, to keep the pair that
  holds the switches best.
- **Foam files not fit for a laser.** The first cut files had wavy outlines and slivers too thin to
  cut; they were redrawn before the foam went to the laser.
- **Encoder shafts that needed no cut.** The knobs were measured against the case and the shafts
  were to be cut to 19 mm; they arrived at 19 mm.
- **Both OLEDs dead.** The board was drawn for a right-angle header under each OLED, with a jumper
  plug on it. In the closed case the plug had about 0.2 mm under the module, pressed into the
  display's ribbon fold and cracked it: both screens died soon after the case was closed. The
  headers came out. The next plan was a Dupont lead plugged together under the PCB, but the
  replacement modules did not suit it, so they are soldered straight to the board with four wires
  each.

## Lessons

1. **Buy spares of anything tiny or fragile.** The order had exactly two OLEDs and three spare
   boosts; both ran out.
2. **Test-fit one of every mechanical part before soldering a set:** a switch in a socket, a plug
   under a module, a knob on a shaft.
3. **Measure what arrives before printing or cutting anything to fit it:** foam, controller sockets,
   cells, OLED modules.
4. **Trust a clone board's schematic and a multimeter, not its listing.**
5. **Design for the iron you have.** Anything at 0.5 mm pitch was beyond a first board; everything
   at SOT-23 and up went on first time.
6. **Leave room for bodges.** The bypass worked because the board kept its LED rail and battery
   rail on large, reachable capacitor pads.

## Photos to take

The pictures a write-up needs, saved in `assets/photos/` and uploaded to the repository's `photos`
release with `tools/publish.py photos`:

- Both halves on the desk, lit (`photo-hero.jpg`, `photo-desk.jpg`)
- An OLED and its knob close up (`photo-oled.jpg`)
- The back of a soldered board, with the bypass wire (`photo-board-back.jpg`)
- Inside the case: plate, foam and the floating PCB (`photo-inside.jpg`)
- The parts on arrival, the first lit LED, the dead OLED's cracked ribbon

## Related notes

- [[01 - overview]]: what Keygen is
- [[10 - assembly & build guide]]: the order of work
- [[12 - final design]]: the design as built
- [[13 - bill of materials]]: what was bought
