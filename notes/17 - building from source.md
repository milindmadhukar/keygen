---
created: 2026-10-22
name: 17 - building from source
tags:
  - keyboards
  - pcb
  - tooling
updated: 2026-12-03T18:00
---
# Building from source

The scripts in [`tools/`](https://github.com/milindmadhukar/keygen/tree/main/tools) generate the schematic, PCB layout and routing, plate, case, fabrication files and media. Run the PCB pipeline in order, then `tools/regen.py` for derived outputs.

![Routing on both copper layers](https://github.com/milindmadhukar/keygen/releases/download/media/pcb-routing.png)
*Routed copper layers on both halves.*

## Requirements

- [KiCad 10](https://www.kicad.org), including its `pcbnew` Python module and `kicad-cli`
- Python 3 with `numpy` and `pycairo`
- The [GitHub CLI](https://cli.github.com), logged in, to publish the generated files (below)
- Java 17 or newer and [Freerouting 2.5.0](https://github.com/freerouting/freerouting/releases),
  saved as `tools/freerouting-2.5.0.jar` (not checked in)
- For the case: [build123d](https://build123d.readthedocs.io/) and
  [shapely](https://shapely.readthedocs.io/) in a virtual environment that can also see KiCad's
  `pcbnew`:

  ```sh
  uv venv ~/.venvs/keygen-cad --python /usr/bin/python3 --system-site-packages
  uv pip install --python ~/.venvs/keygen-cad/bin/python build123d shapely
  ```
- For the keycap models: an [OpenSCAD development snapshot](https://openscad.org/downloads.html#snapshots)
  (2025 or later; the 2021.01 release cannot run KeyV2), as `openscad` or `$KEYGEN_OPENSCAD`
- For the Blender scene: [Blender](https://www.blender.org) 5.2, as `blender` or `$KEYGEN_BLENDER`
- For the OLED screens: `gcc` and Python's `Pillow`
- For the case print project: [Bambu Studio](https://bambulab.com/en/download/studio) as `bambu-studio`, opened once so its presets are installed

```sh
git clone --recursive https://github.com/milindmadhukar/keygen.git
```

## Schematic

The schematics are generated, so edit the tables in
`tools/gen_schematic.py` rather than the KiCad files:

```sh
python3 tools/gen_schematic.py     # write pcb/*.kicad_sch
python3 tools/check_schematic.py   # KiCad ERC plus a netlist check against the tables
```

## PCB pipeline

Run these in order. Each step is a script in `tools/`.

| Step | Script | What it does |
|---|---|---|
| 1 | `gen_pcb.py` | Place footprints, outline and mounting holes |
| 2 | `trim_outline.py` | Shape bottom edge around thumb keys |
| 3 | `route_pcb.py` | Freerouting signal tracks |
| 4 | `finish_route.py` | Finish remaining tracks with grid router |
| 5 | `smooth_route.py` | Straighten to 0/45/90° tracks |
| 5b | `widen_power.py` | Widen power tracks to 0.4–0.6 mm |
| 6 | `stitch_gnd.py`, `cleanup_pcb.py` | Stitch ground; remove dangling copper |
| 7 | `sync_pcb.py` | Relink and refresh library footprints |
| 8 | `silkscreen_art.py` | Set stackup and draw silkscreen |

If trimming a routed board, reroute cut tracks. `finish_route.py` accepts `--include-gnd` and `--pads-to-ground REF.PAD`; run `widen_power.py` in the keygen-cad venv (shapely). `sync_pcb.py` refreshes changed `keygen` footprint graphics. `silkscreen_art.py` is rerunnable and takes about two minutes. Check with an absolute board path:

```sh
kicad-cli pcb drc --schematic-parity --units mm "$PWD/pcb/keygen.kicad_pcb"
python3 tools/check_datasheets.py      # exits 1 on any FAIL; -v lists the passes
```

## Regenerating everything else

`tools/regen.py` hashes generator inputs and runs stale steps in dependency order:

```sh
python3 tools/regen.py            # run the stale steps, in order
python3 tools/regen.py --blender  # the same, with the Blender parts file and studio renders
python3 tools/regen.py --check    # list the stale steps; exit 1 if any
python3 tools/regen.py --force    # rerun every step (or name steps: --force case keymap)
```

Inputs include each script, its imported `tools/` modules and data such as the PCB, keymap and `bom/bom.csv`. Commit `tools/regen.lock` and regenerated text with source changes. Blender uses the ignored `tools/regen.local.lock`.

- **Claude Code** runs it at the end of every turn (the Stop hook in `.claude/settings.json`), and
  a failing step comes back as feedback to fix.
- **Git** refuses a commit while anything is stale (`.githooks/pre-commit`; turn the hooks on with
  `git config core.hooksPath .githooks`).

Concurrent runs wait on the lock; the Stop hook skips if another run holds it.

The plate and case share `tools/case_geometry.py`. Generator commands:

```sh
python3 tools/gen_keycaps.py                        # keycaps: pcb/lib/keygen.3dshapes/Keycap_*: DSA 1u and 1.25u from KeyV2
python3 tools/gen_schematic.py                      # schematic: pcb/*.kicad_sch, pcb/lib/
python3 tools/gen_plate.py                          # plate: pcb/plate/, case/plate/{gerber,dxf}/, case/plate/PLATE.md
~/.venvs/keygen-cad/bin/python tools/gen_case.py    # case: case/{bottom,top}/, case/plate/{stl,step}/, case/foam/, case/hardware/, the fit check
~/.venvs/keygen-cad/bin/python tools/check_mechanical.py  # pairwise and tolerance clearances, plus the 3D fit check
python3 tools/gen_print3mf.py                      # print-3mf: case/3mf/keygen-case.3mf, the Bambu Studio project for the case
python3 tools/render_case.py                        # case-renders: assets/render-case*.png, assets/render-plate.png
~/.venvs/keygen-cad/bin/python tools/gen_models.py  # models: pcb/lib/keygen.3dshapes/: the knob and OLED 3D models
```

Additional generators:

```sh
python3 tools/export_fab.py      # fab/: Gerbers, drill files, ORDER.md
python3 tools/export_bom.py      # fab/: assembly BOMs from the schematic
python3 tools/render_bom.py      # plan/bom.html and notes/13 from bom/bom.csv
python3 tools/plate_print.py     # case/plate/pdf/keygen-plate-print.pdf
kicad-cli sch export pdf -o pcb/keygen-schematic.pdf pcb/keygen.kicad_sch
python3 tools/render_board.py    # assets/render-{hero,top,bottom}.png, and render-bare*.png without parts
python3 tools/render_routing.py  # assets/pcb-routing.png
python3 tools/render_assembly.py # assets/assembly-*.png: maps, the which-side overview and part close-ups
python3 tools/draw_assembly.py   # assets/assembly-{standoffs,switch-pads}.svg: fitting the standoffs and switch pads
python3 tools/render_keymap.py   # assets/keymap-*.svg: one picture per keymap layer
python3 tools/gen_trainer.py     # tools/trainer/keygen-trainer.html: the keymap trainer (local)
~/.venvs/keygen-cad/bin/python tools/print_reference.py # docs/keygen-reference.pdf: the printed A4 reference
python3 tools/gen_oled_assets.py # firmware/module/src/ui/kg_assets.{c,h}: the OLED fonts, icons and logo
python3 tools/render_oled.py     # assets/oled-*.mp4, oled-{left,right}.svg: the OLED screens (gcc, Pillow, ffmpeg)
python3 tools/gen_zmk_layout.py  # firmware/boards/shields/keygen/keygen-layouts.dtsi
python3 tools/gen_blend.py       # blender/keygen-parts.blend (local, see below)
python3 tools/render_blender.py  # assets/render-studio-*: the Blender stills and videos
```

## Blender scene

`blender/` holds the DSA caps, lavender switches, PETG case and plate and PCB as a lit studio model.

- `blender/keygen-parts.blend` holds every part with its material in one collection, `Keygen`.
  `tools/gen_blend.py` builds it:
  - the board and its parts come from KiCad as GLB;
  - the case, the plate and the caps come from their STLs;
  - the LEDs are placed from the PCB;
  - each OLED shows its status screen from `assets/oled-*.svg`, lit pixel by pixel.

  It is gitignored. `regen.py --blender` rebuilds it when the board, the case or the caps have
  changed: the `blender` step is a *local* step, with its hash in the ignored
  `tools/regen.local.lock`. Run `regen.py --blender` to update it and `studio-renders`; a plain run, hooks and `--check` skip both.
- `blender/keygen.blend` is the studio file: camera, lights, floor, Cycles and a bloom compositor.
  It **links** the `Keygen` collection, so it always shows the current design, and is edited by
  hand. Open it and press F12 for a Cycles render; the viewport shows an EEVEE preview. After a
  rebuild, reopen the file, or reload the library from the Outliner's Blender File view.
  `python3 tools/gen_blend.py --reset-studio` writes it afresh.
- `tools/blend_scene.py` defines materials and `LED_SCHEME` (`gradient`, `lavender`, `white`, `rainbow`).
- `tools/render_blender.py` produces `assets/render-studio-{hero,top,thumbs,oled,side,bottom}.jpg`
  with Cycles at 1920 × 1080, and `render-studio-{film,leds,turntable,bootup}.mp4` with EEVEE
  at 1920 × 1080, 30 fps, 16 samples on the discrete GPU (`DRI_PRIME=1`). Each light casts shadows.
  `tools/thermal.py` pauses on high GPU temperature; frames in `$TMPDIR/keygen-studio/` resume on
  the next run. `film` is a 16.5 s OLED-boot, LED-sweep and camera-glide shot; its camera path is
  the `shots` table in `film()`. `bootup` shows both OLEDs using firmware-simulator frames.
  Each video has a `render-studio-<video>-poster.jpg` linked to its MP4 in the README.
  The bottom view has LEDs off; the hero and film end share the studio camera. Other views use
  `tools/blend_render.py`. Render a single asset with `python3 tools/render_blender.py bootup`;
  `--preview` writes a small contact sheet to `$TMPDIR/keygen-preview/`.

## Generated files

Generated binaries (renders, Gerber zips, case, plate, foam, schematic PDF and 3D models) are gitignored. On a `main` push, `.githooks/pre-push` checks staleness and `tools/publish.py` uploads changes to fixed-tag releases:

- [`media`](https://github.com/milindmadhukar/keygen/releases/tag/media): the renders and videos the README and these notes show;
- [`build`](https://github.com/milindmadhukar/keygen/releases/tag/build): everything to order, print or cut, and the schematic PDF.

The part datasheets are a third release, [`datasheets`](https://github.com/milindmadhukar/keygen/releases/tag/datasheets).
Photographs of the built keyboard are a fourth, `photos`: put them in `assets/photos/` (ignored by git) and run
`python3 tools/publish.py photos`. Like the datasheets, photos are only ever added, never deleted by a push.
`python3 tools/publish.py --fetch` downloads `media` and `datasheets` (`--fetch photos` the photos); `tools/regen.py` produces `build` assets. A fresh clone runs all steps on its first regeneration.

| File | What it is | Made by |
|---|---|---|
| `fab/keygen-{left,right}-gerbers.zip` | Gerbers and drills per half | `export_fab.py` |
| `fab/ORDER.md` | Order-form settings for the PCBs | `export_fab.py` |
| `fab/BOM.md`, `fab/BOM-*.csv` | Assembly BOMs per half | `export_bom.py` |
| `pcb/plate/keygen-plate.kicad_pcb` | The switch plate as a KiCad board, both halves | `gen_plate.py` |
| `case/` | Case, plate and foam files | `gen_case.py`, `gen_plate.py`, `plate_print.py` |
| `pcb/keygen-schematic.pdf` | Printable schematic | `kicad-cli sch export pdf` |
| `docs/keygen-reference.pdf` | A4 printable assembly reference | `print_reference.py` |
| `pcb/lib/keygen.3dshapes/` | KiCad and Blender part models | `gen_models.py`, `gen_keycaps.py`, `gen_schematic.py` |
| `assets/render-*.png` | The board (assembled and bare), case and plate renders | `render_board.py`, `render_case.py` |
| `assets/render-studio-*` | The Blender stills, videos and posters | `render_blender.py`, `blend_render.py` |
| `assets/pcb-routing.png` | Both copper layers | `render_routing.py` |
| `assets/assembly-*.png` | Assembly maps and part orientation close-ups | `render_assembly.py` |
| `assets/assembly-{standoffs,switch-pads}.svg` | Standoff and switch pad diagrams | `draw_assembly.py` |
| `assets/keymap-*.svg` | One picture per keymap layer | `render_keymap.py` |
| `tools/trainer/keygen-trainer.html` | The keymap trainer (gitignored) | `gen_trainer.py` |
| `assets/oled-*` | Screen clips, posters and status SVGs | `render_oled.py` |
| `firmware/module/src/ui/kg_assets.{c,h}` | The OLED fonts, icons and logo | `gen_oled_assets.py` |
| `firmware/boards/shields/keygen/keygen-layouts.dtsi` | ZMK matrix transform and physical layout | `gen_zmk_layout.py` |
| `tools/regen.lock` | The input hashes each step last ran with | `regen.py` |
| `blender/keygen-parts.blend` | The Blender parts and materials (gitignored) | `gen_blend.py`, `blend_scene.py` |

The `case/` folder, after `tools/regen.py` has run (only `PLATE.md` and `keygen-print.json` are in git):

```
case/
├── keygen-case.step                    every part in place, for CAD
├── bottom/  stl/  step/                bottom shells (print the STL)
├── top/     stl/  step/                top frames (print the STL)
├── 3mf/     keygen-case.3mf            Bambu Studio project: the four case parts on four plates, sliced
│            keygen-print.json          its printer, filament and settings (in git): X1E, 0.4 mm nozzle, Generic PLA, textured PEI
├── plate/   gerber/  dxf/  stl/  step/  pdf/  switch plates: Gerbers to order, CNC/laser cut files, meshes, solids, 1:1 paper print
│   └── PLATE.md                        plate order-form settings
├── foam/    dxf/  svg/  step/          plate and case foam: 1:1 cut files, solids; switch pads and
│                                       gasket strips: solids
└── hardware/  step/                    the shims and standoffs on the PCB, and the screws under it: solids
```

Part files use `keygen-{left,right}-<part>` (foam: `keygen-{left,right}-{plate,case}-foam`,
the pads and strips `keygen-{left,right}-{switch-pads,lower-gaskets,upper-gaskets}`, the hardware
`keygen-{left,right}-{standoffs,screws}`, the plate
Gerbers `keygen-plate-{left,right}-gerbers.zip`).

## Related notes

- [[16 - hardware reference]]: what the scripts produce
- [[05 - pcb design]]: the PCB
- [[15 - datasheet audit]]: `tools/check_datasheets.py`
