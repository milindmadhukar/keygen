#!/usr/bin/env python3
"""The 3D-printed case: a bottom shell and a top frame per half, gasket-mounted.

case/bottom/{stl,step}/keygen-{left,right}-bottom.*   floor, battery bay, walls, gasket ledges, counterbored
                                                      screw holes
case/top/{stl,step}/keygen-{left,right}-top.*         frame round the plate and a deck over it, gasket
                                                      pockets, insert holes
case/plate/{stl,step}/keygen-{left,right}-plate.*     the plate, for the fit check and the Blender scene (it is
                                                      made from the Gerbers)
case/foam/{dxf,svg}/keygen-{left,right}-{plate,case}-foam.*   the two foam layers, to cut
case/foam/step/keygen-{left,right}-*-foam.step        the same layers as solids, in place
case/foam/step/keygen-{left,right}-switch-pads.step   the switch pads, one ring per switch, in place
case/foam/step/keygen-{left,right}-{lower,upper}-gaskets.step   the gasket strips under and over the
                                                      plate tabs, in place and squeezed as when closed
case/hardware/step/keygen-{left,right}-{standoffs,screws}.step   the shim and brass standoff on the
                                                      PCB at each mounting hole, and the M2 x 5 button head
                                                      under it, in place
case/wedge/{stl,step}/keygen-{left,right}-wedge.*     the optional tenting wedge: the STEP in place under the
                                                      floor, the STL turned top face down, as it prints
case/keygen-case.step                                 all six parts in place

The plate and PCB, held together by the switches and spaced by standoffs, float on the plate's
gasket tabs. Each tab sits
between two Poron strips: one on a ledge in the bottom shell, one under the top frame. The two
parts are screwed together from below, up through the walls (M2 x 16 into M2 heat-set inserts in
blind holes in the top frame's underside), so the top has no holes and the screw heads sit in
counterbores, below the flat underside. The bottom shell
has a rounded USB-C port, sized for a cable's plug wherever the floating stack carries it, in front of a
pocket inside the wall for the controller's end; a slot for the power switch's knob, open up to the
split and closed above the knob by a tongue on the top frame; outside both, a recess thins the wall, up
to just over them, its roof sloped at 45 degrees, under the top frame's full wall, so the top edge runs
straight; and a guided pinhole under the reset button. The LiPo lies in a bay sunk into the
floor, clear of the solder joints above it. The underside is flat.

The top frame's deck is level with its rim and covers the plate everywhere but the keycaps, the
OLED and the encoder (a hole round its bushing, under the knob). The OLED module is held in the top
frame and plugs into the PCB: its glass sits in a pocket under a thin lip round the window, which
opens towards the thumbs, and its board on a boss that thickens the deck down to it, with four pegs
through its corner holes to melt or glue over. Where keycap windows leave a narrow notch of deck
between them it is cut away, and every edge of the deck is straight.

The foam, from the top: EVA plate foam taped to the plate's underside, cut round the switches
(notched for their latches), the encoder, the OLED and the standoffs, 1 mm above the Poron ring
switch pads stuck on the PCB round each switch (the 0.5 mm PE_Z layer: a square ring round each switch, its corner clipped where it meets a
standoff; they come ready-made, so they have a STEP but no cut file); and EVA case foam on the floor
round the battery bay, the controller, the tall parts under the PCB and the reset tube. They are
written as 1:1 DXF and SVG, seen from above.

Geometry and the stack come from case_geometry.py, so rerun this after any PCB change. Needs
build123d next to KiCad's pcbnew; see the README:

    ~/.venvs/keygen-cad/bin/python tools/gen_case.py
"""
import math, sys
from pathlib import Path

from build123d import (Align, Axis, Box, Circle, Color, Compound, Cone, Cylinder, ExportDXF, ExportSVG, Face, Kind, Polygon, Pos,
                       Plane, Rectangle, RectangleRounded, Rot, Text, Unit, Wire, export_step, export_stl, extrude, fillet, loft,
                       offset)

from shapely import Point, Polygon as SPoly, box, oriented_envelope, unary_union
from shapely.geometry.polygon import orient
from shapely.affinity import rotate

sys.path.insert(0, str(Path(__file__).parent))
import case_geometry as C
from gen_plate import outline_with_tabs

OUT = C.ROOT / "case"


def out_path(part, ext, side, name=None):
    """case/<part>/<ext>/keygen-<side>-<name or part>.<ext>, its folder made."""
    p = OUT / part / ext / f"keygen-{side}-{name or part}.{ext}"
    p.parent.mkdir(parents=True, exist_ok=True)
    return p
INSERT_D, INSERT_L = 3.2, 3.0          # M2 x 3 heat-set insert and its hole, in the top frame's underside
INSERT_DEPTH = INSERT_L + 0.8          # blind, with room for the melt; the rest of the frame stays solid above it
SCREW_D = 2.4                          # M2 clearance
SCREW_L = 16.0                         # M2 x 16 socket head (ISO 4762), from below
CBORE_D, HEAD_H = 4.4, 2.0             # its counterbore in the floor, and its head height
CBORE_CHAMFER = 0.6
PRINT_WALL = 0.8                       # thinnest wall printed: two beads of a 0.4 mm nozzle
CBORE_TOP = C.SPLIT_Z + INSERT_L - SCREW_L   # the head's seat: the screw ends level with the insert's top
NANO_POCKET_W = C.NANO_W + 2.0         # the controller's end, which overhangs the slanted edge, floating sideways
RESET_HOLE_D, RESET_TUBE_D = 2.0, 5.0  # paperclip hole, and the guide tube round it
RESET_BUTTON_H = 5.0                   # 6 mm tact switch, 5 mm tall, on the PCB underside
EPS = 0.01
RECESS_ROOF = 1.0                      # the port recess's roof over the USB-C port and the lever slot
NOTCH_FILL = 8.0                       # deck notches between keycap windows narrower than this are cut away
CASE_COLOUR = Color(0x2E2E33)
PLATE_COLOUR = Color(0x1A1A1A)                # black PETG, printed
FOAM_COLOURS = {"plate": Color(0x3A3B40), "case": Color(0x4A4C52)}   # both black EVA, two greys to tell them apart
PAD_COLOUR = Color(0x6A6C73)                                          # black Poron rings, lighter to show on the PCB
BRASS_COLOUR = Color(0xC9A24A)                                        # the shims and brass standoffs
SCREW_COLOUR = Color(0x9AA0A8)                                        # the M2 button heads
BUTTON_HEAD = (3.5, 1.1)                                              # ISO 7380 M2: head diameter and height

xy = lambda p: (p[0], -p[1])           # KiCad y points down; the CAD model's y points up
Z = (Align.CENTER, Align.CENTER, Align.MIN)
UP = (0, 0, 1)                         # the outline winds clockwise once y is flipped, so say which way


def face(pts):
    return Polygon(*[xy(p) for p in pts], align=None)


def edge_box(e, s0, s1, out0, out1, z0, z1):
    """A box on edge e: from s0 to s1 along it, out0 to out1 mm outward, z0 to z1."""
    s, o = (s0 + s1) / 2, (out0 + out1) / 2
    cx, cy = xy(e.at(s, o))
    ang = math.degrees(math.atan2(-e.d[1], e.d[0]))
    return Pos(cx, cy, z0) * Rot(0, 0, ang) * Box(s1 - s0, out1 - out0, z1 - z0, align=Z)


def edge_prism(e, s0, s1, profile):
    """A prism on edge e from s0 to s1 along it, its cross-section `profile` [(out, z)]: mm outward, z."""
    n, d = xy(e.n), xy(e.d)
    up = d[0] * n[1] - d[1] * n[0] > 0                # the section plane's y (= z_dir x x_dir) must point up
    o = xy(e.at(s0 if up else s1))
    along = (d[0], d[1], 0) if up else (-d[0], -d[1], 0)
    plane = Plane(origin=(o[0], o[1], 0), x_dir=(n[0], n[1], 0), z_dir=along)
    return extrude(plane * Polygon(*profile, align=None), s1 - s0, dir=along)   # along, whichever way it winds


def dir_box(p, u, along0, along1, width, z0, z1):
    """A box from along0 to along1 mm along the unit direction u from p, `width` wide."""
    a = (along0 + along1) / 2
    cx, cy = xy((p[0] + u[0] * a, p[1] + u[1] * a))
    ang = math.degrees(math.atan2(-u[1], u[0]))
    return Pos(cx, cy, z0) * Rot(0, 0, ang) * Box(along1 - along0, width, z1 - z0, align=Z)


def dir_port(p, u, along0, along1, width, z0, z1, r):
    """dir_box with its four edges along u rounded to r: a port through a wall."""
    a = (along0 + along1) / 2
    cx, cy = xy((p[0] + u[0] * a, p[1] + u[1] * a))
    ang = math.degrees(math.atan2(-u[1], u[0]))
    b = Box(along1 - along0, width, z1 - z0)
    return Pos(cx, cy, (z0 + z1) / 2) * Rot(0, 0, ang) * fillet(b.edges().filter_by(Axis.X), r)


def rect(r):
    x0, y0, x1, y1 = r
    return face([(x0, y0), (x1, y0), (x1, y1), (x0, y1)])


def wedge(h):
    """The tenting wedge under the floor, on the case's axes: the floor's outline, its top face just
    under the floor and its flat underside tilted WEDGE_ANGLE, so the walls carry on from the case's.
    The rubber feet stand in recesses in the top face, and the steel disc lies flush in a pocket in
    it, under the floor magnets."""
    top = C.BOTTOM_Z - C.WEDGE_GAP
    sign = 1 if h["side"] == "left" else -1
    tall = C.WEDGE_EDGE + 300 * math.tan(math.radians(C.WEDGE_ANGLE))
    body = Pos(0, 0, top - tall) * extrude(face(C.floor_outline(h)), tall, dir=UP)
    body -= port_cuts(h, top - tall - 1)[1]
    body -= Pos(C.outer_x(h), 0, top - C.WEDGE_EDGE) * Rot(0, sign * C.WEDGE_ANGLE, 0) * Box(1000, 1000, 400, align=(Align.CENTER, Align.CENTER, Align.MAX))
    for p in C.feet(h):
        body -= cylinder(p, C.FOOT_RECESS_D, C.BOTTOM_Z - C.FOOT_PROUD, top + 1)
    body -= cylinder(C.steel_disc(h), C.STEEL_POCKET_D, top - C.STEEL_POCKET_DEPTH, top + 1)
    return body


# ---------------------------------------------------------------- plan view, in shapely (board mm, y down)
def sq(p, size, rot=0.0, w=None):
    """A size x size square (or w x size), turned rot degrees clockwise like a key, centred on p."""
    return rotate(box(p[0] - (w or size) / 2, p[1] - size / 2, p[0] + (w or size) / 2, p[1] + size / 2), rot, origin=p)


def circ(p, d):
    return Point(p).buffer(d / 2, quad_segs=16)


def opened(g, r):
    """The piece of g that holds its outer edge, less any part narrower than 2r."""
    g = g.buffer(-r, join_style="mitre").buffer(r, join_style="mitre")
    return max(getattr(g, "geoms", [g]), key=lambda p: p.area)


def to_face(g):
    """A shapely polygon as a build123d face, y flipped like xy()."""
    ring = lambda c: Wire.make_polygon([(x, -y) for x, y in list(c.coords)[:-1]], close=True)
    f = Face(ring(g.exterior), [ring(i) for i in g.interiors])
    return f if f.normal_at().Z > 0 else -f


def cylinder(p, d, z0, z1):
    x, y = xy(p)
    return Pos(x, y, z0) * Cylinder(d / 2, z1 - z0, align=Z)


def usb_axis(h):
    """The unit direction the controller's USB-C faces, from its antenna end."""
    ax0, ay0, ax1, ay1 = h["antenna"]
    u = (h["usb"][0] - (ax0 + ax1) / 2, h["usb"][1] - (ay0 + ay1) / 2)
    n = math.hypot(*u)
    return u[0] / n, u[1] / n


def nano_pocket(h):
    """The pocket inside the wall that the controller's end sits in, as (along0, along1, width) on
    usb_axis from the USB-C end, and the four corners of its outer face, in board mm."""
    u = usb_axis(h)
    along1 = C.POCKET_CLEAR + C.NANO_POCKET_CLEAR
    c = (h["usb"][0] + u[0] * along1, h["usb"][1] + u[1] * along1)
    side = (-u[1] * NANO_POCKET_W / 2, u[0] * NANO_POCKET_W / 2)
    return (-3.0, along1, NANO_POCKET_W), [(c[0] + side[0], c[1] + side[1]), (c[0] - side[0], c[1] - side[1])]


def cbore_chamfer(h, p):
    """The chamfer on case screw p's counterbore mouth: CBORE_CHAMFER, less where that would leave
    under PRINT_WALL of floor between it and the case's outer face."""
    outer = SPoly(h["outline"]).buffer(C.WALL_OUT, join_style="mitre", mitre_limit=10)
    room = outer.exterior.distance(Point(p)) - CBORE_D / 2 - PRINT_WALL
    return max(0.0, min(CBORE_CHAMFER, room))


def recess_roof():
    """z of the port recess's roof at its inner face: RECESS_ROOF over the USB-C port and the lever slot."""
    return max(C.usb_port()[2], C.LEVER_SLOT_Z[1]) + RECESS_ROOF


def recess(e, s0, s1, out0, z0):
    """The recess in the outer wall on edge e, from s0 to s1: from out0 outward and z0 up to the roof,
    which slopes up outward at 45 degrees, so the bottom shell prints without support under it."""
    far, roof = C.WALL_OUT + 3.0, recess_roof()
    if roof + far - out0 <= C.SPLIT_Z:
        return edge_prism(e, s0, s1, [(out0, z0), (out0, roof), (far, roof + far - out0), (far, z0)])
    return edge_prism(e, s0, s1, [(out0, z0), (out0, roof), (out0 + C.SPLIT_Z - roof, C.SPLIT_Z), (far, C.SPLIT_Z), (far, z0)])


def port_cuts(h, z0=C.BOTTOM_Z - 1):
    """The thinned wall outside the USB-C and the switch lever, a recess in the outer face of the bottom
    shell (and of the wedge under it): PORT_WALL in front of the controller's pocket, and PORT_WALL past
    the inner wall round the lever. It stops under the split, so the top frame keeps its full wall and
    the case's top edge runs straight."""
    e = h["port_edge"]
    s_usb, s_lev = e.s_of(h["usb"]), e.s_of(h["lever"])
    lo, hi = min(s_usb, s_lev) - 10.0, max(s_usb, s_lev) + 8.0
    if lo < 10.0: lo = -(C.WALL_OUT + 2.0)          # run the recess off the corner
    if hi > e.len - 10.0: hi = e.len + C.WALL_OUT + 2.0
    _, corners = nano_pocket(h)
    out = lambda p: (p[0] - e.a[0]) * e.n[0] + (p[1] - e.a[1]) * e.n[1]
    deep = max(out(p) for p in corners) + C.PORT_WALL
    ps = sorted(e.s_of(p) for p in corners)
    if s_lev > s_usb:
        boxes = [(lo, ps[1] + C.PORT_WALL, deep), (ps[1] + C.PORT_WALL, hi, C.WALL_IN + C.PORT_WALL)]
    else:
        boxes = [(lo, ps[0] - C.PORT_WALL, C.WALL_IN + C.PORT_WALL), (ps[0] - C.PORT_WALL, hi, deep)]
    cuts = [recess(e, s0, s1, out0, z0) for s0, s1, out0 in boxes]
    return e, cuts[0] + cuts[1], s_lev, deep


def build(h):
    outline = face(h["outline"])
    inner = offset(outline, C.WALL_IN, kind=Kind.INTERSECTION)
    outer = offset(outline, C.WALL_OUT, kind=Kind.INTERSECTION)
    tab_list = C.tabs(h)
    screws = C.case_screws(h, tab_list)
    e, notch, s_lev, _ = port_cuts(h)

    # bottom shell: floor + walls up to the split
    bottom = Pos(0, 0, C.BOTTOM_Z) * extrude(outer, C.SPLIT_Z - C.BOTTOM_Z, dir=UP)
    bottom -= Pos(0, 0, C.CAVITY_Z) * extrude(inner, C.SPLIT_Z - C.CAVITY_Z + 1, dir=UP)
    cuts = [notch]
    for t in tab_list:                               # ledge for the lower gasket strip
        cuts.append(edge_box(t["edge"], t["s"] - C.TAB_W / 2 - C.POCKET_CLEAR, t["s"] + C.TAB_W / 2 + C.POCKET_CLEAR,
                             -2.0, C.TAB_D + C.POCKET_CLEAR, C.LEDGE_Z, C.SPLIT_Z + 1))
    for p in screws:
        cuts.append(cylinder(p, SCREW_D, C.BOTTOM_Z - 1, C.SPLIT_Z + 1))
        cuts.append(cylinder(p, CBORE_D, C.BOTTOM_Z - 1, CBORE_TOP))
    # USB-C: the controller's end in a pocket inside the wall, open at the top so the stack drops in
    # straight, and a rounded port through the wall in front of it
    u = usb_axis(h)
    (a0, a1, w), _ = nano_pocket(h)
    cuts.append(dir_box(h["usb"], u, a0, a1, w, C.CAVITY_Z, C.SPLIT_Z + 1))
    pw, pz0, pz1 = C.usb_port()
    cuts.append(dir_port(h["usb"], u, -3.0, C.WALL_OUT + 5.0, pw, pz0, pz1, C.PORT_R))
    # power switch knob: its slot, open up to the split so the stack drops in with the knob through the wall
    cuts.append(edge_box(e, s_lev - C.LEVER_SLOT_W / 2, s_lev + C.LEVER_SLOT_W / 2, -2.0, C.WALL_OUT + 3.0,
                         C.LEVER_SLOT_Z[0], C.SPLIT_Z + 1))
    bx0, by0, bx1, by1 = C.battery(h)["bay"]          # battery bay, sunk into the floor
    (bcx, bcy) = xy(((bx0 + bx1) / 2, (by0 + by1) / 2))
    cuts.append(Pos(bcx, bcy, C.CAVITY_Z - C.BAY_DEPTH) * Box(bx1 - bx0, by1 - by0, C.BAY_DEPTH + 1, align=Z))
    for c in cuts:
        bottom -= c
    for p in screws:                                 # chamfer the counterbores' mouths, like the reset pinhole's,
        x, y = xy(p)                                 # less where a screw sits near the outer face
        ch = cbore_chamfer(h, p)
        if ch > 0.1:
            bottom -= Pos(x, y, C.BOTTOM_Z - EPS) * Cone(CBORE_D / 2 + ch, CBORE_D / 2, ch + EPS, align=Z)
    # reset: a guide tube from the floor up to just under the button, and the pinhole through both
    tube_top = -C.PCB_T - RESET_BUTTON_H - C.FLOAT_GAP - 0.5   # clear of the button with the stack pressed down
    bottom += cylinder(h["reset"], RESET_TUBE_D, C.CAVITY_Z - EPS, tube_top)
    bottom -= cylinder(h["reset"], RESET_HOLE_D, C.BOTTOM_Z - 1, tube_top + 1)
    rx, ry = xy(h["reset"])
    bottom -= Pos(rx, ry, C.BOTTOM_Z - EPS) * Cone(RESET_HOLE_D, RESET_HOLE_D / 2, 1.0, align=Z)
    # the four magnets, hot-glued into pockets in the floor's underside, each under a boss on the floor
    # inside: they hold the wedge's steel disc, and the other half's magnets when the halves are
    # stacked floor to floor
    for p in C.magnets(h):
        bottom += cylinder(p, C.MAGNET_BOSS_D, C.CAVITY_Z - EPS, C.BOTTOM_Z + C.MAGNET_BOSS_TOP)
        bottom -= cylinder(p, C.MAGNET_POCKET_D, C.BOTTOM_Z - 1, C.BOTTOM_Z + C.MAGNET_RECESS + C.MAGNET_T)
    # a shallow round recess under each rubber foot, which places it
    for p in C.feet(h):
        bottom -= cylinder(p, C.FOOT_MARK_D, C.BOTTOM_Z - 1, C.BOTTOM_Z + C.FOOT_MARK_DEPTH)

    # top frame: the ring round the plate from the split up to the gasket ceiling, then the deck over
    # the plate, level with the rim, with windows for the keycaps and the OLED and a hole for the encoder
    top = Pos(0, 0, C.SPLIT_Z) * extrude(outer - inner, C.CEIL_Z - C.SPLIT_Z, dir=UP)
    top += Pos(0, 0, C.CEIL_Z) * extrude(deck(h), C.TOP_Z - C.CEIL_Z, dir=UP)
    # The encoder is fixed to this frame: the washer and M7 nut clamp its bushing through a
    # 2.5 mm thick local boss, and two cheeks hold its body square so it can't turn with the knob.
    # The gasket-mounted PCB and plate have independent openings.
    for p in h["enc"]:
        x, y = xy(p)
        top += cylinder(p, C.ENC_BOSS_D, C.ENC_BOSS_BOTTOM, C.CEIL_Z + EPS)
        cheek_t, cheek_l, cheek_z = C.ENC_CHEEK
        for sign in (-1, 1):
            top += Pos(x + sign * (C.ENC_BODY + cheek_t) / 2, y, cheek_z) * Box(cheek_t, cheek_l, C.CEIL_Z + EPS - cheek_z, align=Z)
        top -= cylinder(p, C.ENC_HOLE_D, C.ENC_BOSS_BOTTOM - EPS, C.TOP_Z + EPS)
    top += oled_mount(h)
    top -= oled_pockets(h)
    z0, z1 = C.OLED_Z[1] - 0.1, C.TOP_Z + 0.1
    top -= loft([Pos(0, 0, z0) * rect(C.oled_window(h, z0)), Pos(0, 0, z1) * rect(C.oled_window(h, z1))], ruled=True)
    # chamfer each keycap window's mouth on the deck top, the face printed on the bed
    z0, z1 = C.TOP_Z - C.CAP_CHAMFER, C.TOP_Z + 0.1
    for k in h["keys"]:
        top -= loft([Pos(0, 0, z0) * to_face(key_window(k)), Pos(0, 0, z1) * to_face(key_window(k, z1 - z0))], ruled=True)
    cuts = []
    for t in tab_list:                               # pocket for the tab and the upper gasket strip
        cuts.append(edge_box(t["edge"], t["s"] - C.TAB_W / 2 - C.POCKET_CLEAR, t["s"] + C.TAB_W / 2 + C.POCKET_CLEAR,
                             -2.0, C.TAB_D + C.POCKET_CLEAR, C.SPLIT_Z - 1, C.CEIL_Z))
    for p in screws:
        cuts.append(cylinder(p, INSERT_D, C.SPLIT_Z - 1, C.SPLIT_Z + INSERT_DEPTH))
    for c in cuts:
        top -= c
    top += lever_tongue(h)
    return bottom, top, plate(h, tab_list), tab_list, screws


def lever_tongue(h):
    """The top frame's tongue down into the bottom shell's lever slot: in the wall, down to just over
    the knob, and past it out to the case's outer face, down to the port recess's roof."""
    e, s, t = h["port_edge"], h["port_edge"].s_of(h["lever"]), C.LEVER_SLOT_W / 2 - C.LEVER_TONGUE_CLEAR
    inner = edge_box(e, s - t, s + t, C.WALL_IN, C.WALL_IN + C.PORT_WALL, C.LEVER_SLOT_Z[1], C.SPLIT_Z + EPS)
    outer = edge_box(e, s - t, s + t, C.WALL_IN + C.PORT_WALL - EPS, C.WALL_OUT, recess_roof() - 1.0, C.SPLIT_Z + EPS)
    return inner + (outer - recess(e, s - t - 1.0, s + t + 1.0, C.WALL_IN + C.PORT_WALL, recess_roof() - 2.0))


def oled_mount(h):
    """The boss that thickens the deck down to the OLED module's top, OLED_BOSS round the module,
    clear of the keycap windows and the encoder, and four pegs from it through the module's holes,
    long enough to melt over (or glue) on its back."""
    x0, y0, x1, y1 = h["oled"]
    b = C.OLED_BOSS
    plan = box(x0 - b, y0 - b, x1 + b, y1 + b).difference(
        unary_union([key_window(k) for k in h["keys"]] + [circ(p, C.ENC_CUTOUT * 1.5) for p in h["enc"]]))
    z0 = C.OLED_Z[0] + C.OLED_BOARD_T
    mount = Pos(0, 0, z0) * extrude(to_face(opened(plan, 0.5)), C.CEIL_Z - z0 + EPS, dir=UP)
    for p in C.oled_holes(h):
        mount += cylinder(p, C.OLED_PEG_D, C.OLED_Z[0] - C.OLED_PEG_PROUD, z0 + EPS)
    return mount


def oled_pockets(h):
    """Cut up into the boss and deck: the glass's pocket under the lip, a relief over the module's
    four solder joints, and one over its far edge where the glass's flex cable wraps round it."""
    (gx0, gy0, gx1, gy1), _ = C.oled_glass(h)
    c, z0 = C.OLED_POCKET_CLEAR, C.OLED_Z[0] + C.OLED_BOARD_T - EPS
    pocket = Pos(0, 0, z0) * extrude(rect((gx0 - c, gy0 - c, gx1 + c, gy1 + c)), C.OLED_Z[1] - z0, dir=UP)
    hx0, hy0, hx1, hy1 = h["header"]
    g, d = C.OLED_JOINT_RELIEF
    x0, y0, x1, y1 = h["oled"]
    cx, w = (x0 + x1) / 2, C.OLED_FPC_W
    joints = (hx0 - g, hy0 - g, hx1 + g, hy1 + g)
    fpc = (cx - w / 2, y0 - 1.0, cx + w / 2, gy0)
    for r in (joints, fpc):
        pocket += Pos(0, 0, z0) * extrude(rect(r), d + EPS, dir=UP)
    # both reliefs end within a nozzle's width or two of the boss's edge: open them out through its
    # side, under the deck, so no sliver of boss too thin to print is left standing past them
    b = C.OLED_BOSS + 0.5
    for r in ((joints[0], joints[1], joints[2], y1 + b), (fpc[0], y0 - b, fpc[2], fpc[3])):
        pocket += Pos(0, 0, z0) * extrude(rect(r), C.CEIL_Z - z0, dir=UP)
    return pocket


def key_window(k, grow=0.0):
    """The deck's window round keycap k, CAP_CLEAR all round, grown by `grow` on each side."""
    m = 2 * (C.CAP_CLEAR + grow)
    return sq((k["x"], k["y"]), k["h"] * 19.05 - C.CAP_GAP + m, k["rot"], k["w"] * 19.05 - C.CAP_GAP + m)


def deck_plan(h):
    """The top frame in plan at deck level, as a shapely polygon: the case outline less the keycap
    windows, the OLED window and the encoder hole. Where neighbouring keycap windows leave a notch of
    deck between them narrower than NOTCH_FILL, the notch is cut away along a straight line, and inside
    the walls every web or point of deck narrower than DECK_MIN_WEB is cut back square; any island
    that leaves is dropped. Every edge is straight; the rim over the walls keeps its corners."""
    outline = SPoly(h["outline"])
    outer = outline.buffer(C.WALL_OUT, join_style="mitre", mitre_limit=10)
    keys = unary_union([key_window(k) for k in h["keys"]])
    notches = keys.buffer(NOTCH_FILL / 2).buffer(-NOTCH_FILL / 2).difference(keys)
    keys = unary_union([keys] + [g.convex_hull for g in getattr(notches, "geoms", [notches]) if g.area > 5.0])
    holes = [keys] + [circ(p, C.ENC_HOLE_D) for p in h["enc"]] + [box(*C.oled_window(h, C.OLED_Z[1]))]
    raw = outer.difference(unary_union(holes))
    raw = raw.buffer(0.6, join_style="mitre").buffer(-0.6, join_style="mitre").intersection(raw.buffer(0.6))
    r = C.DECK_MIN_WEB / 2
    rim = raw.difference(outline.buffer(C.WALL_IN, join_style="mitre", mitre_limit=10))
    inside = raw.buffer(-r, join_style="mitre").buffer(r, join_style="mitre", mitre_limit=1.5).intersection(raw)
    return opened(unary_union([inside, rim]), 0.05)


def deck(h):
    """The deck plan (deck_plan) as a build123d face."""
    return to_face(deck_plan(h))


def switch_pads(h):
    """The Poron ring switch pads, one per switch on the PCB, as solids in place, and the number
    whose corner is clipped round a standoff (by the plate foam's standoff hole)."""
    s, b = C.SWITCH_PAD, C.SWITCH_PAD_BAND
    ring = RectangleRounded(s, s, C.SWITCH_PAD_R) - Rectangle(s - 2 * b, s - 2 * b)
    nw, nd = C.SWITCH_PAD_NOTCH
    for sign in (1, -1):
        ring -= Pos(0, sign * (s / 2 - b)) * Rectangle(nw, 2 * nd)
    hole = C.STANDOFF_D + 2 * C.FOAM_HOLE_CLEAR + 1.0
    pads, clipped = [], 0
    for k in h["keys"]:
        x, y = xy((k["x"], k["y"]))
        f = Pos(x, y) * Rot(0, 0, -k["rot"]) * ring
        near = [q for q in h["holes"].values() if sq((k["x"], k["y"]), s, k["rot"]).intersects(circ(q, hole))]
        for q in near:
            f -= Pos(*xy(q)) * Circle(hole / 2)
        clipped += bool(near)
        pads.append(Pos(0, 0, C.PE_Z[0]) * extrude(f, C.PE_Z[1] - C.PE_Z[0], dir=UP))
    return Compound(children=pads), clipped


def hardware(h):
    """(standoffs, screws) at the PCB's mounting holes: a shim on the PCB's front with a standoff on
    it, up to the plate's underside, and under the PCB an M2 button head whose thread runs up through
    the board and the shim into the standoff."""
    standoffs = screws = None
    for p in h["holes"].values():
        so = cylinder(p, C.SHIM_D, 0, C.SHIM_T) + cylinder(p, C.STANDOFF_D, C.SHIM_T, C.PLATE_BOT)
        sc = (cylinder(p, BUTTON_HEAD[0], -C.PCB_T - BUTTON_HEAD[1], -C.PCB_T)
              + cylinder(p, 2.0, -C.PCB_T, -C.PCB_T + C.SCREW_L))
        standoffs = so if standoffs is None else standoffs + so
        screws = sc if screws is None else screws + sc
    return standoffs, screws


def gaskets(tab_list):
    """The Poron gasket strips, squeezed as when the case is closed: {'lower': on the ledges under
    the plate tabs, 'upper': on the tabs under the top frame}, each a compound of strips."""
    out0 = (C.TAB_D - C.GASKET_W) / 2
    strip = lambda t, z0, z1: edge_box(t["edge"], t["s"] - C.GASKET_L / 2, t["s"] + C.GASKET_L / 2,
                                       out0, out0 + C.GASKET_W, z0, z1)
    return {"lower": Compound(children=[strip(t, C.LEDGE_Z, C.PLATE_BOT) for t in tab_list]),
            "upper": Compound(children=[strip(t, C.PLATE_TOP, C.CEIL_Z) for t in tab_list])}


def foam_plans(h):
    """The two foam layers in plan, as shapely polygons in board mm: {'plate' | 'case': polygon}, and
    the round holes in them that stayed whole, {'plate' | 'case': [(centre, diameter)]}."""
    clear = C.FOAM_HOLE_CLEAR
    grown = lambda r, g: (r[0] - g, r[1] - g, r[2] + g, r[3] + g)
    board = SPoly(h["outline"])
    standoffs = [(p, C.STANDOFF_D + 2 * clear + 1.0) for p in h["holes"].values()]

    # plate foam, taped under the plate: the plate's cut-outs, a little larger and notched for the
    # switch latches, the standoffs, and the drilled pads in straight-sided slots
    plate_cuts = ([switch_cut(k, C.FOAM_SWITCH_CUT, C.SWITCH_PAD_NOTCH) for k in h["keys"]]
                  + [sq(p, C.ENC_CUTOUT + 2 * clear) for p in h["enc"]]
                  + [box(*grown(h["oled"], C.OLED_CLEAR + clear))])
    plate_cuts += pad_cuts(h, clear, C.FOAM_WEB["plate"], unary_union(plate_cuts + [circ(p, d) for p, d in standoffs]))

    # case foam, on the floor: the cavity less the battery bay and everything that hangs below the PCB
    cavity = board.buffer(C.WALL_IN - C.FOAM_WALL_CLEAR, join_style="mitre", mitre_limit=10)
    case_cuts = [box(*C.battery(h)["bay"]), box(*grown(h["controller"], C.FOAM_PART_CLEAR)),
                 box(*grown(C.encoder_bay(h), C.FOAM_PART_CLEAR))]
    case_cuts += [box(*grown(t, C.FOAM_PART_CLEAR)) for t in h["tall"]]
    case_round = [(h["reset"], RESET_TUBE_D + 2 * C.FOAM_PART_CLEAR)]
    case_round += [(p, C.MAGNET_BOSS_D + 2 * C.FOAM_HOLE_CLEAR) for p in C.magnets(h)]

    plans, rounds = {}, {}
    for name, base, cuts, round_ in (("plate", board, plate_cuts, standoffs), ("case", cavity, case_cuts, case_round)):
        plans[name] = foam_plan(base, cuts + [circ(p, d) for p, d in round_], C.FOAM_WEB[name])
        rounds[name] = [(p, d) for p, d in round_ if any(SPoly(i).symmetric_difference(circ(p, d)).area < 0.01
                                                          for i in plans[name].interiors)]
    return plans, rounds


def foams(h):
    """The two foam layers in plan as build123d faces: {'plate' | 'case': face}."""
    return {k: to_face(g) for k, g in foam_plans(h)[0].items()}


def switch_cut(k, size, notch):
    """A key's size x size cut-out, turned like the key, with a notch (width, depth) in the middle
    of each clip side."""
    (x, y), (nw, nd), d = (k["x"], k["y"]), notch, size / 2
    g = unary_union([sq((x, y), size)] + [box(x - nw / 2, y + s * d - nd, x + nw / 2, y + s * d + nd) for s in (1, -1)])
    return rotate(g, k["rot"], origin=(x, y))


def pad_cuts(h, clear, web, cut):
    """The drilled pads' clearance in the foam, for the pads not already inside `cut`: a lone pad gets
    its own circle or rectangle, and pads closer together than `web` (a header's row, a footprint's
    pins) share one rectangle round them all, turned to fit them tightly, so the cut is a few
    straight lines and not a chain of scallops."""
    shapes = [circ((x, y), max(w, hh) + 2 * clear) if rnd else
              box(x - w / 2 - clear, y - hh / 2 - clear, x + w / 2 + clear, y + hh / 2 + clear)
              for x, y, w, hh, rnd in h["drills"]]
    shapes = [s for s in shapes if s.difference(cut).area > 0.01]
    groups = unary_union([s.buffer(web / 2) for s in shapes])
    out = []
    for g in getattr(groups, "geoms", [groups]):
        members = [s for s in shapes if s.within(g)]
        out.append(members[0] if len(members) == 1 else oriented_envelope(unary_union(members)))
    return out


def foam_plan(base, cuts, web):
    """base less the cuts, ready to cut, as one polygon. Any foam narrower than `web`, which would
    tear, is cut away (a morphological opening), which leaves the cut-outs' corners sharp and rounds
    only the foam's outward corners, by web / 2; any island that leaves is dropped."""
    raw = base.difference(unary_union(cuts))
    plan = raw.buffer(-web / 2, quad_segs=4).buffer(web / 2, quad_segs=4).intersection(raw)
    plan = max(getattr(plan, "geoms", [plan]), key=lambda p: p.area)
    return orient(plan.simplify(0.01), 1.0)


FOAM_Z = {"plate": C.PLATE_FOAM_Z, "case": (C.CAVITY_Z, C.CAVITY_Z + C.CASE_FOAM_T)}
FOAM_NAMES = {"plate": f"EVA plate foam, {C.PLATE_FOAM_T:g} mm", "case": f"EVA case foam, {C.CASE_FOAM_T:g} mm"}


def foam_solids(h):
    return {k: Pos(0, 0, FOAM_Z[k][0]) * extrude(f, FOAM_Z[k][1] - FOAM_Z[k][0], dir=UP) for k, f in foams(h).items()}


def write_foam(side, name, g, rounds):
    """The layer as 1:1 cut files in mm, seen from above, its corner at the origin: a DXF with every
    contour one closed polyline, the holes on layer CUTOUTS and the edge on OUTLINE (cut the holes
    first), each hole that is a whole circle as a CIRCLE; and an SVG of the same, to print for
    cutting by hand. Returns the piece's width and length."""
    import ezdxf
    x0, y0, x1, y1 = g.bounds
    w, l = x1 - x0, y1 - y0
    up = lambda p: (round(p[0] - x0, 4), round(y1 - p[1], 4))       # board y points down, the DXF's up
    circles = {i: c for i in range(len(g.interiors)) for c in rounds
               if SPoly(g.interiors[i]).symmetric_difference(circ(*c)).area < 0.01}
    doc = ezdxf.new("R2010", units=ezdxf.units.MM)
    doc.layers.add("CUTOUTS", color=1); doc.layers.add("OUTLINE", color=5)
    msp = doc.modelspace()
    svg = []
    for i, ring in enumerate(g.interiors):
        if i in circles:
            (p, d) = circles[i]
            msp.add_circle(up(p), d / 2, dxfattribs={"layer": "CUTOUTS"})
            svg.append(f'<circle cx="{p[0] - x0 + 5:.3f}" cy="{p[1] - y0 + 5:.3f}" r="{d / 2:.3f}"/>')
            continue
        pts = list(ring.coords)[:-1]
        msp.add_lwpolyline([up(p) for p in pts], close=True, dxfattribs={"layer": "CUTOUTS"})
        svg.append(svg_path(pts, x0, y0))
    pts = list(g.exterior.coords)[:-1]
    msp.add_lwpolyline([up(p) for p in pts], close=True, dxfattribs={"layer": "OUTLINE"})
    svg.append(svg_path(pts, x0, y0))
    doc.saveas(out_path("foam", "dxf", side, f"{name}-foam"))
    out_path("foam", "svg", side, f"{name}-foam").write_text(
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{w + 10:.3f}mm" height="{l + 10:.3f}mm" '
        f'viewBox="0 0 {w + 10:.3f} {l + 10:.3f}">\n<g fill="none" stroke="#000" stroke-width="0.1">\n'
        + "\n".join(svg) + "\n</g>\n</svg>\n")
    return w, l


def svg_path(pts, x0, y0):
    return '<path d="M' + " L".join(f"{x - x0 + 5:.3f},{y - y0 + 5:.3f}" for x, y in pts) + ' Z"/>'


def plate(h, tab_list, cutout=C.CUTOUT):
    """The switch plate in place; with cutout=C.CUTOUT_PRINT, the switch cut-outs as drawn for printing."""
    p = Pos(0, 0, C.PLATE_BOT) * extrude(face(outline_with_tabs(h, tab_list)), C.PLATE_T, dir=UP)
    for k in h["keys"]:
        x, y = xy((k["x"], k["y"]))
        p -= Pos(x, y, C.PLATE_BOT - 1) * Rot(0, 0, -k["rot"]) * Box(cutout, cutout, C.PLATE_T + 2, align=Z)
    for x, y in h["enc"]:
        x, y = xy((x, y))
        p -= Pos(x, y, C.PLATE_BOT - 1) * Box(C.ENC_CUTOUT, C.ENC_CUTOUT, C.PLATE_T + 2, align=Z)
    for q in h["holes"].values():
        p -= cylinder(q, C.HOLE_D, C.PLATE_BOT - 1, C.PLATE_TOP + 1)
    x0, y0, x1, y1 = h["oled"]
    (cx, cy) = xy(((x0 + x1) / 2, (y0 + y1) / 2))
    p -= Pos(cx, cy, C.PLATE_BOT - 1) * Box(x1 - x0 + 2 * C.OLED_CLEAR, y1 - y0 + 2 * C.OLED_CLEAR, C.PLATE_T + 2, align=Z)
    return p


def plate_test():
    """A strip of the printed plate, C.PLATE_T thick, with one switch cut-out per size in C.PLATE_TEST_SIZES
    at key pitch, each size engraved under its cut-out: printed first, with the plate's settings, to find
    the cut-out that holds a switch firmly without bowing the plate."""
    pitch, n = 19.05, len(C.PLATE_TEST_SIZES)
    strip = Box(pitch * n, 26.0, C.PLATE_T, align=(Align.MIN, Align.CENTER, Align.MIN))
    for i, size in enumerate(C.PLATE_TEST_SIZES):
        x = pitch * (i + 0.5)
        strip -= Pos(x, 2.0, -1) * Box(size, size, C.PLATE_T + 2, align=Z)
        label = Pos(x, -9.5, C.PLATE_T - 0.4) * extrude(Text(f"{size:.1f}", font_size=3.2), 1.0)
        strip -= label
    return strip


def screw_walls(bottom, top, screws):
    """The case screws whose holes break out of the walls: a 0.8 mm skin round each counterbore (above its chamfer),
    clearance hole and insert hole, and over each insert hole up to the deck top, should be solid."""
    out = []
    for i, p in enumerate(screws):
        skin = [(bottom, cylinder(p, CBORE_D + 1.6, C.BOTTOM_Z + CBORE_CHAMFER, CBORE_TOP + 0.8) - cylinder(p, CBORE_D, C.BOTTOM_Z, CBORE_TOP)
                 - cylinder(p, SCREW_D, CBORE_TOP, C.SPLIT_Z)),
                (bottom, cylinder(p, SCREW_D + 1.6, CBORE_TOP, C.SPLIT_Z) - cylinder(p, SCREW_D, CBORE_TOP, C.SPLIT_Z)),
                (top, cylinder(p, INSERT_D + 1.6, C.SPLIT_Z, C.TOP_Z) - cylinder(p, INSERT_D, C.SPLIT_Z, C.SPLIT_Z + INSERT_DEPTH))]
        if any(abs((part & s).volume - s.volume) > 1e-3 for part, s in skin):
            out.append(i)
    return out


def fit_check(h, bottom, top, plt, foam):
    """Volumes (mm3) where a case part or a foam layer overlaps the board, the plate, the parts on
    and under the PCB, the battery, the knob or a keycap at the bottom of its travel, and where the
    battery or the case foam meets the solder joints under the PCB with the stack pressed down. All
    should be 0. The keycaps are taken at their largest (CAP_SIZE_TOL) and lowest (a recessed stem),
    and grown by the plate's float in its gasket pockets, so the deck clears them wherever it settles."""
    pcb = Pos(0, 0, -C.PCB_T) * extrude(face(h["outline"]), C.PCB_T, dir=UP)
    for opening in h["windows"]:
        pcb -= Pos(0, 0, -C.PCB_T - EPS) * extrude(face(opening), C.PCB_T + 2 * EPS, dir=UP)
    x0, y0, x1, y1 = h["controller"]
    (cx, cy) = xy(((x0 + x1) / 2, (y0 + y1) / 2))
    controller = Pos(cx, cy, -C.PCB_T - C.CONTROLLER_DEPTH) * Box(x1 - x0, y1 - y0, C.CONTROLLER_DEPTH, align=Z)
    rx, ry = xy(h["reset"])
    button = Pos(rx, ry, -C.PCB_T - RESET_BUTTON_H) * Box(6.2, 6.2, RESET_BUTTON_H, align=Z)
    caps = switches = None
    for k in h["keys"]:
        x, y = xy((k["x"], k["y"]))
        grow = 2 * (C.CAP_SIZE_TOL + C.POCKET_CLEAR)
        cap = Pos(x, y, C.PLATE_TOP + C.CAP_SKIRT - C.CAP_STEM_RECESS - C.KEY_TRAVEL) * Rot(0, 0, -k["rot"]) * Box(
            k["w"] * 19.05 - C.CAP_GAP + grow, k["h"] * 19.05 - C.CAP_GAP + grow, 10, align=Z)
        sw = Pos(x, y, 0) * Rot(0, 0, -k["rot"]) * Box(C.CUTOUT, C.CUTOUT, C.PLATE_BOT, align=Z)
        caps = cap if caps is None else caps + cap
        switches = sw if switches is None else switches + sw
    # the OLED module in the top frame: the parts on its back, its board with its four holes, and the
    # glass on it; and the plug in its footprint on the PCB, under it
    glass_z = C.OLED_Z[0] + C.OLED_BOARD_T
    (gx0, gy0, gx1, gy1), _ = C.oled_glass(h)
    oled = (Pos(0, 0, C.OLED_Z[0] - C.OLED_BACK_H) * extrude(rect(h["oled"]), C.OLED_BACK_H + C.OLED_BOARD_T, dir=UP)
            + Pos(0, 0, glass_z) * extrude(rect((gx0, gy0, gx1, gy1)), C.OLED_Z[1] - glass_z, dir=UP))
    for p in C.oled_holes(h):
        oled -= cylinder(p, C.OLED_HOLE_D, C.OLED_Z[0] - C.OLED_BACK_H - 1, glass_z + EPS)
    plug = Pos(0, 0, 0) * extrude(rect(C.oled_plug(h)), C.OLED_PLUG[2], dir=UP)
    encoder = knob = None
    for p in h["enc"]:
        x, y = xy(p)
        e = Pos(x, y, C.ENC_BOSS_BOTTOM - C.ENC_BODY_H) * Box(C.ENC_BODY, C.ENC_BODY, C.ENC_BODY_H, align=Z) + cylinder(p, C.ENC_BUSHING_D, C.ENC_BOSS_BOTTOM, C.ENC_BUSHING_TOP)
        kn = cylinder(p, C.KNOB_D, C.KNOB_Z, C.KNOB_Z + C.KNOB_H)
        encoder = e if encoder is None else encoder + e
        knob = kn if knob is None else knob + kn
    standoffs, _ = hardware(h)
    x0, y0, x1, y1 = C.battery(h)["cell"]
    (bx, by) = xy(((x0 + x1) / 2, (y0 + y1) / 2))
    cell = lambda lift: Pos(bx, by, C.CAVITY_Z - C.BAY_DEPTH + lift) * Box(
        x1 - x0, y1 - y0, C.BATTERY_STACK_T, align=Z)
    battery = cell(0.0)
    tall = None
    for t in h["tall"]:
        (tx, ty) = xy(((t[0] + t[2]) / 2, (t[1] + t[3]) / 2))
        b = Pos(tx, ty, C.CAVITY_Z + C.CASE_FOAM_T - 1.0) * Box(t[2] - t[0], t[3] - t[1], -C.PCB_T - C.CAVITY_Z - C.CASE_FOAM_T + 1.0, align=Z)
        tall = b if tall is None else tall + b
    out = {}

    def check(name, part, solids):
        for what, solid in solids:
            if solid is None: continue
            v = (part & solid).volume
            if v > 1e-3: out[f"{name} x {what}"] = v

    for name, part in (("bottom", bottom), ("top", top)):
        check(name, part, (("pcb", pcb), ("plate", plt), ("controller", controller), ("reset button", button),
                           ("reset button, stack pressed down", Pos(0, 0, -C.FLOAT_GAP) * button),
                           ("keycaps", caps), ("oled", oled), ("battery", battery), ("encoder", encoder),
                           ("knob", knob), ("knob pushed", Pos(0, 0, -C.ENC_PUSH) * knob)))
    for lift in (-C.FLOAT_GAP, C.FLOAT_UP):
        check("encoder", encoder, ((f"pcb travelled {lift:g} mm", Pos(0, 0, lift) * pcb),
                                   (f"plate travelled {lift:g} mm", Pos(0, 0, lift) * plt)))
    check("plate foam", foam["plate"], (("switches", switches), ("encoder", encoder), ("oled", oled),
                                        ("standoffs", standoffs), ("plate", plt)))
    # the OLED stays with the top frame while the plate floats in its gasket pockets
    for dx, dy, dz in ((C.POCKET_CLEAR, 0, C.FLOAT_UP), (-C.POCKET_CLEAR, 0, C.FLOAT_UP),
                       (0, C.POCKET_CLEAR, C.FLOAT_UP), (0, -C.POCKET_CLEAR, C.FLOAT_UP)):
        check("oled", oled, ((f"plate floated ({dx:g}, {dy:g}, {dz:g})", Pos(dx, dy, dz) * plt),
                             (f"plug floated ({dx:g}, {dy:g}, {dz:g})", Pos(dx, dy, dz) * plug)))
    check("oled plug", plug, (("plate", plt), ("plate foam", foam["plate"]), ("switches", switches), ("encoder", encoder)))
    check("switch pads", foam["pads"], (("switches", switches), ("encoder", encoder),
                                         ("standoffs", standoffs), ("plate foam", foam["plate"])))
    for g in ("lower gaskets", "upper gaskets"):
        check(g, foam[g], (("bottom", bottom), ("top", top), ("plate", plt), ("pcb", pcb)))
    check("case foam", foam["case"], (("bottom", bottom), ("controller", controller), ("reset button", button),
                                      ("battery", battery), ("tall parts under the pcb", tall)))
    # the battery and the case foam against the sockets, diodes and the tall parts under the PCB, the stack pressed down
    underside = Pos(0, 0, -C.PCB_T - C.UNDERSIDE_H) * extrude(face(h["outline"]), C.UNDERSIDE_H, dir=UP)
    lowered = lambda s: Pos(0, 0, C.FLOAT_GAP) * s
    check("battery (stack pressed down)", cell(C.FLOAT_GAP), (("parts under the pcb", underside), ("controller", controller),
                                                              ("reset button", button)))
    check("case foam (stack pressed down)", lowered(foam["case"]), (("parts under the pcb", underside),))
    return out


def main():
    import gen_models
    if abs(gen_models.LIFT - C.OLED_Z[0]) > 1e-6:
        sys.exit(f"gen_models.LIFT {gen_models.LIFT} is not case_geometry.OLED_Z[0] {C.OLED_Z[0]:.2f}")
    OUT.mkdir(exist_ok=True)
    parts = []
    for side, h in C.halves().items():
        bottom, top, plt, tab_list, screws = build(h)
        for name, part in (("bottom", bottom), ("top", top), ("plate", plt)):
            part.color = PLATE_COLOUR if name == "plate" else CASE_COLOUR
            export_step(part, str(out_path(name, "step", side)))
            export_stl(part, str(out_path(name, "stl", side)), tolerance=0.02, angular_tolerance=0.2)
            bb = part.bounding_box()
            print(f"keygen-{side}-{name}: {bb.size.X:.1f} x {bb.size.Y:.1f} x {bb.size.Z:.1f} mm, "
                  f"{part.volume / 1000:.1f} cm3, valid {part.is_valid}")
            part.label = f"{side} {name}"
            parts.append(part)
        printed = Pos(0, 0, -C.PLATE_BOT) * plate(h, tab_list, C.CUTOUT_PRINT)
        export_stl(printed, str(out_path("plate", "stl", side, "plate-print")), tolerance=0.02, angular_tolerance=0.2)
        print(f"keygen-{side}-plate-print: {C.CUTOUT_PRINT:g} mm switch cut-outs, flat on the bed, valid {printed.is_valid}")
        if side == "left":
            test = plate_test()
            export_stl(test, str(OUT / "plate" / "stl" / "keygen-plate-test.stl"), tolerance=0.02, angular_tolerance=0.2)
            print(f"keygen-plate-test: cut-outs {', '.join(f'{s:g}' for s in C.PLATE_TEST_SIZES)} mm, valid {test.is_valid}")
        tent = wedge(h)
        tent.color = CASE_COLOUR
        export_step(tent, str(out_path("wedge", "step", side)))
        flipped = Rot(180, 0, 0) * tent
        export_stl(Pos(0, 0, -flipped.bounding_box().min.Z) * flipped, str(out_path("wedge", "stl", side)),
                   tolerance=0.02, angular_tolerance=0.2)
        bb = tent.bounding_box()
        print(f"keygen-{side}-wedge: {bb.size.X:.1f} x {bb.size.Y:.1f} x {bb.size.Z:.1f} mm, {tent.volume / 1000:.1f} cm3, "
              f"{C.WEDGE_ANGLE:g} degrees, valid {tent.is_valid}")
        foam = foam_solids(h)
        plans, rounds = foam_plans(h)
        for name, g in plans.items():
            w, l = write_foam(side, name, g, rounds[name])
            print(f"keygen-{side}-{name}-foam: {FOAM_NAMES[name]}, {w:.1f} x {l:.1f} mm, z {FOAM_Z[name][0]:.1f}..{FOAM_Z[name][1]:.1f}")
        for name, f in foam.items():
            f.color = FOAM_COLOURS[name]; f.label = f"{side} {name} foam"
            export_step(f, str(out_path("foam", "step", side, f"{name}-foam")))
        pads, clipped = switch_pads(h)
        pads.color = PAD_COLOUR; pads.label = f"{side} switch pads"
        export_step(pads, str(out_path("foam", "step", side, "switch-pads")))
        print(f"keygen-{side}-switch-pads: {len(h['keys'])} Poron rings, {C.SWITCH_PAD:g} mm, "
              f"{clipped} clipped round a standoff, z {C.PE_Z[0]:.1f}..{C.PE_Z[1]:.1f}")
        foam["pads"] = pads
        for name, part, colour in zip(("standoffs", "screws"), hardware(h), (BRASS_COLOUR, SCREW_COLOUR)):
            part.color = colour; part.label = f"{side} {name}"
            export_step(part, str(out_path("hardware", "step", side, name)))
        print(f"keygen-{side}-standoffs: {len(h['holes'])} x M2 x {C.STANDOFF_L:g} standoff on a {C.SHIM_T:g} mm shim, "
              f"M2 x {C.SCREW_L:g} button head from below")
        for name, g in gaskets(tab_list).items():
            g.color = PAD_COLOUR; g.label = f"{side} {name} gaskets"
            export_step(g, str(out_path("foam", "step", side, f"{name}-gaskets")))
            foam[f"{name} gaskets"] = g
        print(f"keygen-{side}-gaskets: {len(tab_list)} Poron strips {C.GASKET_L:g} x {C.GASKET_W:g} x {C.GASKET_T:g} mm "
              f"under the tabs and {len(tab_list)} over them, squeezed to {C.GASKET_T - C.GASKET_SQUEEZE:g} mm")
        print(f"{side}: {len(tab_list)} gasket tabs, {len(screws)} case screws (M2 x {SCREW_L:g} from below, heads "
              f"{CBORE_TOP - HEAD_H - C.BOTTOM_Z:.1f} mm up in the floor, {C.TOP_Z - C.SPLIT_Z - INSERT_DEPTH:.1f} mm "
              f"of frame over the inserts)")
        broken = screw_walls(bottom, top, screws)
        print(f"{side} screw walls: " + (f"thin round screws {broken}" if broken else "solid round every screw"))
        for k, v in C.deck_clearances(h).items():
            print(f"{side} deck: {k} {v:.1f} mm")
        for k, v in C.standoff_threads().items():
            print(f"{side} standoffs: {k} {v:.1f} mm")
        top_z, gap, pressed = C.battery_heights()
        print(f"{side} battery: {C.BATTERY_L:g} x {C.BATTERY_W:g} x {C.BATTERY_STACK_T:g} mm installed envelope in the "
              f"floor bay, {gap:.1f} mm under the solder joints, {pressed:.1f} mm with the stack pressed down")
        clash = fit_check(h, bottom, top, plt, foam)
        print(f"{side} fit check: " + (", ".join(f"{k} {v:.2f} mm3" for k, v in clash.items()) or "no overlaps"))
    export_step(Compound(children=parts), str(OUT / "keygen-case.step"))
    print(f"wrote {OUT.relative_to(C.ROOT)}/")


if __name__ == "__main__":
    main()
