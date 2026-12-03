---
created: 2026-06-16
name: Designing Keyboard PCBs with KiCad
source: https://www.youtube.com/watch?v=8WXpGTIbxlQ
type: video-note
updated: 2026-12-03T18:00
---
# Designing Keyboard PCBs with KiCad

Scotto's 3 × 3 Pro Micro macropad demonstrates the schematic-to-fabrication workflow in KiCad. The matrix, footprints, routing and fabrication steps also apply to [[05 - pcb design|Keygen's PCB]].

[![KiCad keyboard PCB tutorial](https://img.youtube.com/vi/8WXpGTIbxlQ/hqdefault.jpg)](https://www.youtube.com/watch?v=8WXpGTIbxlQ)
*Watch the KiCad PCB walkthrough.*

## Workflow

1. Install the keyboard symbol and footprint libraries; configure their 3D-model path in KiCad Preferences. The video uses Scotto KiCad.
2. Place one switch and diode, replicate the pair into a matrix, wire diode cathodes into rows and switches into columns. Global labels connect rows and columns to free controller pins without long schematic wires.
3. Assign footprints to symbols: SOD-123 for SMD diodes; use the socket footprint that matches the physical socket. Update PCB from Schematic after each schematic change.
4. Place switches on a 19.05 mm MX grid. Quarter- and eighth-unit grids (4.7625 and 2.38125 mm) help position nearby parts. Use Move with Reference and the 3D Viewer to check placement and side.
5. Route the two copper layers; a via switches layers during routing. Check the unrouted count, draw a closed outline on Edge.Cuts, fill copper zones with `b`, then run DRC.
6. Export fabrication files and inspect the resulting zip before ordering.

## Watch points

| Time | Topic |
|---|---|
| [00:54](https://www.youtube.com/watch?v=8WXpGTIbxlQ&t=54s) | Libraries and 3D model paths |
| [02:56](https://www.youtube.com/watch?v=8WXpGTIbxlQ&t=176s) | Switch–diode schematic |
| [05:44](https://www.youtube.com/watch?v=8WXpGTIbxlQ&t=344s) | Global net labels |
| [07:42](https://www.youtube.com/watch?v=8WXpGTIbxlQ&t=462s) | Footprint assignment |
| [09:16](https://www.youtube.com/watch?v=8WXpGTIbxlQ&t=556s) | MX placement grid |
| [13:56](https://www.youtube.com/watch?v=8WXpGTIbxlQ&t=836s) | Two-layer routing |
| [16:46](https://www.youtube.com/watch?v=8WXpGTIbxlQ&t=1006s) | Outline, DRC and copper zones |
| [18:45](https://www.youtube.com/watch?v=8WXpGTIbxlQ&t=1125s) | Fabrication export |

## Keygen

Keygen has two distinct board outlines, one per half, in a single KiCad project. Its 33 switch–diode pairs per half use Kailh MX hotswap sockets; the 33 SK6812MINI-E LEDs per half form a separate data chain. The encoder, OLED, battery and LED supply add nets beyond the video's macropad. See [[12 - final design]] for the pin map and [[10 - assembly & build guide]] for build checks.
