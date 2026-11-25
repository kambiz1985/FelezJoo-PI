#!/usr/bin/env python3
"""FelezJoo PI v17 — two-layer, through-hole PCB generator.

Generates, from one geometry description:
  * FelezJoo_v17.kicad_pcb   (editable KiCad board)
  * gerber/*.gbr + *.drl     (RS-274X / Excellon, ready for toner transfer)
  * placement.svg            (1:1 component placement / assembly drawing)
  * schematic.svg            (readable block schematic)
  * netlist.csv, BOM.csv
  * design_check.txt         (clearance / routing report)

Design rules for hot-iron toner transfer at home:
  board 100 x 70 mm, 2 layers, all THT, min track 0.60 mm (power 0.90),
  min clearance 0.40 mm, smallest pad 1.80 mm, smallest drill 0.80 mm,
  no SMD, no micro-vias, no solder mask dependent features.

Run:  python3 pcb/v17/generate_pcb.py
"""
from __future__ import annotations

import csv
import heapq
import math
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent
GERBER = ROOT / "gerber"
GERBER.mkdir(exist_ok=True)

BOARD_W, BOARD_H = 100.0, 70.0
GRID = 0.5
COLS, ROWS = int(BOARD_W / GRID), int(BOARD_H / GRID)
TRACK_R = 0.30
CLEARANCE = 0.40
VIA_D = 1.60
VIA_DRILL = 0.80

# ---------------------------------------------------------------- geometry
nets: dict[str, int] = {}
net_names: list[str] = [""]


def net(name: str) -> int:
    if not name:
        return 0
    if name not in nets:
        nets[name] = len(net_names)
        net_names.append(name)
    return nets[name]


class Component:
    def __init__(self, ref: str, value: str, x: float, y: float):
        self.ref, self.value, self.x, self.y = ref, value, x, y
        self.pads: list[dict] = []

    def pad(self, name: str, dx: float, dy: float, size: float, drill: float,
            net_name: str, shape: str = "circle", rect: tuple[float, float] | None = None):
        self.pads.append(dict(name=name, x=self.x + dx, y=self.y + dy,
                              size=size, drill=drill, net=net(net_name),
                              shape=shape, rect=rect))


components: list[Component] = []


def header(ref: str, value: str, x: float, y: float, labels: list[str],
           names: list[str], spacing: float = 2.54):
    c = Component(ref, value, x, y)
    for i, (lab, nm) in enumerate(zip(labels, names)):
        c.pad(lab, 0, i * spacing, 1.80, 0.80, nm)
    components.append(c)
    return c


def dip(ref: str, value: str, x: float, y: float, names: list[str]):
    c = Component(ref, value, x, y)
    for i in range(min(4, len(names))):
        c.pad(str(i + 1), 0, i * 2.54, 1.80, 0.80, names[i])
    for i in range(4, 8):
        idx = 8 - i + 4          # 8,7,6,5 from top to bottom on right side
        nm = names[i] if i < len(names) else ""
        c.pad(str(i + 1), 7.62, (idx - 5) * 2.54, 1.80, 0.80, nm)
    return c


def two_pin(ref: str, value: str, x: float, y: float, n1: str, n2: str,
            gap: float = 5.08, size: float = 2.40, drill: float = 1.00):
    c = Component(ref, value, x, y)
    c.pad("1", 0, 0, size, drill, n1)
    c.pad("2", 0, gap, size, drill, n2)
    components.append(c)
    return c


# --- BlackPill sockets (20 + 20 pins, right and left rows) ---------------
BP_RIGHT = ["+5V", "GND", "+3V3_A", "BUZZ", "", "", "", "",
            "TX_GATE_IN", "ANGLE", "BAT_SENSE", "UART_RX", "UART_TX",
            "SIG", "", "", "", "", "LED_K", ""]
BP_LEFT = ["", "", "", "", "", "", "", "", "", "", "", "", "", "", "",
           "", "", "+5V", "GND", "+3V3_A"]
header("J4", "BlackPill right row", 56.86, 8.0,
       [str(i + 1) for i in range(20)], BP_RIGHT)
header("J5", "BlackPill left row", 34.00, 8.0,
       [str(i + 1) for i in range(20)], BP_LEFT)

# --- coil, power, driver -------------------------------------------------
two_pin("J1", "COIL HV", 8.0, 18.0, "VBAT", "SW", gap=5.08, size=3.0, drill=1.2)
q1 = Component("Q1", "IRF840 (TO-220)", 24.0, 18.0)
q1.pad("1", 0, 0, 2.0, 0.9, "TX_GATE_Q", rect=(2.0, 1.6))
q1.pad("2", 2.54, 0, 2.0, 0.9, "SW", rect=(2.0, 1.6))
q1.pad("3", 5.08, 0, 2.0, 0.9, "GND", rect=(2.0, 1.6))
components.append(q1)

two_pin("D1", "TVS 18V (DO-41)", 14.0, 28.0, "SW", "GND", gap=6.0)
two_pin("C1", "SNUB 4n7/1kV", 30.0, 28.0, "SW", "VBAT", gap=5.0)
r1 = Component("R1", "GATE 10R", 22.0, 34.0)
r1.pad("1", 0, 0, 1.8, 0.8, "TX_GATE_Q")
r1.pad("2", 5.08, 0, 1.8, 0.8, "TX_GATE_IN")
components.append(r1)

u1 = dip("U1", "TC4420 / TC4427", 20.0, 39.0,
         ["", "TX_GATE_IN", "GND", "GND", "", "VBAT", "TX_GATE_Q", "VBAT"])
components.append(u1)

two_pin("J2", "BATTERY 12V", 8.0, 58.0, "VBAT_BAT", "GND", gap=5.08, size=3.0, drill=1.2)
two_pin("D2", "1N5408 reverse", 16.0, 58.0, "VBAT_BAT", "VBAT", gap=6.0, size=3.0, drill=1.2)
c2 = Component("C2", "470uF/25V", 36.0, 62.0)
c2.pad("1", 0, 0, 2.4, 1.0, "VBAT")
c2.pad("2", 5.0, 0, 2.4, 1.0, "GND")
components.append(c2)

j8 = Component("J8", "5V buck module", 48.0, 62.0)
for i, nm in enumerate(["VBAT", "GND", "+5V", "GND"]):
    j8.pad(str(i + 1), i * 2.54, 0, 2.0, 0.9, nm)
components.append(j8)

# --- analog front-end, battery divider, connectors ----------------------
u2 = dip("U2", "MCP6002 / TLV9302", 70.0, 12.0,
         ["SIG", "GND", "AFE_IN", "GND", "AFE_IN", "SIG", "+3V3_A", "+3V3_A"])
components.append(u2)

two_pin("J9", "SENSE COIL", 90.0, 18.0, "AFE_IN", "GND", gap=5.08)
r2 = Component("R2", "22k", 70.0, 52.0)
r2.pad("1", 0, 0, 1.8, 0.8, "VBAT"); r2.pad("2", 5.08, 0, 1.8, 0.8, "BAT_SENSE")
components.append(r2)
r3 = Component("R3", "4k7", 78.0, 52.0)
r3.pad("1", 0, 0, 1.8, 0.8, "BAT_SENSE"); r3.pad("2", 5.08, 0, 1.8, 0.8, "GND")
components.append(r3)

header("J6", "ESP32-C6 link", 84.0, 28.0, ["1", "2", "3", "4"],
       ["+5V", "GND", "UART_RX", "UART_TX"])
header("J7", "Angle / encoder", 84.0, 40.0, ["1", "2", "3"],
       ["+5V", "ANGLE", "GND"])
two_pin("J3", "BUZZER", 90.0, 8.0, "BUZZ", "GND", gap=5.08)

r4 = Component("R4", "1k LED", 84.0, 57.0)
r4.pad("1", 0, 0, 1.8, 0.8, "+3V3_A"); r4.pad("2", 5.08, 0, 1.8, 0.8, "LED_K")
components.append(r4)
d3 = Component("D3", "LED green", 92.0, 57.0)
d3.pad("1", 0, 0, 1.8, 0.8, "+3V3_A"); d3.pad("2", 5.08, 0, 1.8, 0.8, "LED_K")
components.append(d3)

# ---------------------------------------------------------------- router
pads = [p for c in components for p in c.pads]
occ = [[set() for _ in range(COLS * ROWS)] for _ in range(2)]


def gidx(x: int, y: int) -> int:
    return y * COLS + x


def world_to_grid(x: float, y: float) -> tuple[int, int]:
    return int(round(x / GRID)), int(round(y / GRID))


def mark_disc(layer: int, cx: int, cy: int, radius_mm: float, nid: int):
    rr = int(math.ceil(radius_mm / GRID))
    for dy in range(-rr, rr + 1):
        for dx in range(-rr, rr + 1):
            x, y = cx + dx, cy + dy
            if x < 0 or y < 0 or x >= COLS or y >= ROWS:
                continue
            if math.hypot(dx * GRID, dy * GRID) <= radius_mm + 1e-9:
                occ[layer][gidx(x, y)].add(nid)


for p in pads:
    gx, gy = world_to_grid(p["x"], p["y"])
    keep = p["size"] / 2.0 + TRACK_R + CLEARANCE
    nid = p["net"] if p["net"] else -1
    mark_disc(0, gx, gy, keep, nid)
    mark_disc(1, gx, gy, keep, nid)

routes: dict[int, list[tuple[float, float, float, float, int]]] = defaultdict(list)
vias: list[tuple[float, float, int]] = []
failed: list[str] = []


def free(layer: int, gx: int, gy: int, nid: int, for_via: bool = False) -> bool:
    if gx < 2 or gy < 2 or gx >= COLS - 2 or gy >= ROWS - 2:
        return False
    ids = occ[layer][gidx(gx, gy)]
    return all(v == nid for v in ids)


def astar(start: tuple[int, int, int], goal: tuple[int, int, int], nid: int):
    sx, sy, sl = start
    gx, gy, gl = goal
    heap = [(abs(sx - gx) + abs(sy - gy), 0, sx, sy, sl)]
    best = {(sx, sy, sl): 0}
    prev: dict[tuple, tuple] = {}
    while heap:
        _, cost, x, y, layer = heapq.heappop(heap)
        if cost != best.get((x, y, layer)):
            continue
        if (x, y, layer) == (gx, gy, gl):
            path = [(x, y, layer)]
            while (x, y, layer) in prev:
                x, y, layer = prev[(x, y, layer)]
                path.append((x, y, layer))
            return path[::-1]
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, ny = x + dx, y + dy
            if not free(layer, nx, ny, nid):
                continue
            nc = cost + 1
            if nc < best.get((nx, ny, layer), 1 << 30):
                best[(nx, ny, layer)] = nc
                prev[(nx, ny, layer)] = (x, y, layer)
                heapq.heappush(heap, (nc + abs(nx - gx) + abs(ny - gy), nc,
                                      nx, ny, layer))
        if free(0, x, y, nid) and free(1, x, y, nid):
            nl = 1 - layer
            nc = cost + 28
            if nc < best.get((x, y, nl), 1 << 30):
                best[(x, y, nl)] = nc
                prev[(x, y, nl)] = (x, y, layer)
                heapq.heappush(heap, (nc + abs(x - gx) + abs(y - gy), nc,
                                      x, y, nl))
    return None


def commit_path(path, nid: int):
    # Mark occupancy and convert to polylines per layer.
    run_start = path[0]
    prev_layer = path[0][2]
    last = path[0]
    for node in path[1:]:
        x, y, layer = node
        if layer != prev_layer:
            vx, vy = last[0] * GRID, last[1] * GRID
            vias.append((vx, vy, nid))
            mark_disc(0, last[0], last[1], VIA_D / 2 + TRACK_R + CLEARANCE, nid)
            mark_disc(1, last[0], last[1], VIA_D / 2 + TRACK_R + CLEARANCE, nid)
            routes[nid].append((run_start[0] * GRID, run_start[1] * GRID,
                                vx, vy, prev_layer))
            run_start = node
            prev_layer = layer
        last = node
        mark_disc(layer, x, y, TRACK_R + CLEARANCE / 2, nid)
    routes[nid].append((run_start[0] * GRID, run_start[1] * GRID,
                        last[0] * GRID, last[1] * GRID, prev_layer))


# Route power first (wider tracks get their own aperture later), then signals.
order = ["GND", "+5V", "VBAT", "VBAT_BAT", "+3V3_A"]
order += [n for n in net_names[1:] if n not in order]
for name in order:
    nid = net(name)
    endpoints = [p for p in pads if p["net"] == nid]
    if len(endpoints) < 2:
        continue
    connected = [endpoints[0]]
    remaining = endpoints[1:]
    while remaining:
        remaining.sort(key=lambda p: min(math.hypot(p["x"] - q["x"], p["y"] - q["y"])
                                         for q in connected))
        target = remaining.pop(0)
        tg = world_to_grid(target["x"], target["y"])
        best_path, best_len = None, 1 << 30
        for src in connected[:6]:
            sg = world_to_grid(src["x"], src["y"])
            path = astar((sg[0], sg[1], 0), (tg[0], tg[1], 0), nid)
            if path and len(path) < best_len:
                best_path, best_len = path, len(path)
        if best_path is None:
            failed.append(name)
            continue
        commit_path(best_path, nid)
        connected.append(target)

# ---------------------------------------------------------------- outputs
def mm(v: float) -> int:
    return int(round(v * 1_000_000))


def gerber_header(layer: str) -> list[str]:
    return [
        "G04 FelezJoo PI v17 - generated by pcb/v17/generate_pcb.py*",
        "%FSLAX46Y46*%", "%MOMM*%", "%LPD*%",
        "G04 layer: " + layer + "*",
    ]


def write_gerbers():
    # Aperture tables.
    pad_ap: dict[float, int] = {}
    ap_next = 20
    for p in pads:
        key = round(p["size"], 2)
        if key not in pad_ap:
            pad_ap[key] = ap_next
            ap_next += 1

    def gerber_apertures() -> list[str]:
        out = ["%ADD10C,0.600*%", "%ADD11C,0.900*%", "%ADD12C,0.100*%",
               "%ADD13C,1.600*%"]
        for d, ap in pad_ap.items():
            out.append(f"%ADD{ap}C,{d:.3f}*%")
        return out

    for layer_name, layer_id, suffix in (("F.Cu", 0, "F_Cu"), ("B.Cu", 1, "B_Cu")):
        lines = gerber_header(layer_name) + gerber_apertures()
        for nid, segs in routes.items():
            ap = 11 if net_names[nid] in ("GND", "+5V", "VBAT", "VBAT_BAT") else 10
            for x1, y1, x2, y2, lay in segs:
                if lay != layer_id:
                    continue
                lines.append(f"D{ap}*")
                lines.append(f"X{mm(x1)}Y{mm(y1)}D02*")
                lines.append(f"X{mm(x2)}Y{mm(y2)}D01*")
        for v in vias:
            lines.append("D13*")
            lines.append(f"X{mm(v[0])}Y{mm(v[1])}D03*")
        for p in pads:
            ap = pad_ap[round(p["size"], 2)]
            lines += [f"D{ap}*", f"X{mm(p['x'])}Y{mm(p['y'])}D03*"]
        lines += ["M02*"]
        (GERBER / f"FelezJoo_v17-{suffix}.gbr").write_text("\n".join(lines) + "\n")

    # Solder mask (pads only, 0.1 mm expansion).
    mask_ap = {d: 20 + i for i, d in enumerate(
        sorted({round(q["size"], 2) for q in pads}))}
    lines = gerber_header("Mask") + [f"%ADD{ap}C,{d+0.10:.3f}*%" for d, ap in mask_ap.items()]
    for p in pads:
        lines += [f"D{mask_ap[round(p['size'], 2)]}*",
                  f"X{mm(p['x'])}Y{mm(p['y'])}D03*"]
    lines += ["M02*"]
    for side in ("F", "B"):
        (GERBER / f"FelezJoo_v17-{side}_Mask.gbr").write_text("\n".join(lines) + "\n")

    # Board outline.
    lines = gerber_header("Edge.Cuts") + ["%ADD12C,0.100*%", "D12*"]
    pts = [(0, 0), (BOARD_W, 0), (BOARD_W, BOARD_H), (0, BOARD_H), (0, 0)]
    lines.append(f"X{mm(pts[0][0])}Y{mm(pts[0][1])}D02*")
    for x, y in pts[1:]:
        lines.append(f"X{mm(x)}Y{mm(y)}D01*")
    lines += ["M02*"]
    (GERBER / "FelezJoo_v17-Edge_Cuts.gbr").write_text("\n".join(lines) + "\n")

    # Silkscreen outlines (simple rectangles around each component).
    lines = gerber_header("F.Silkscreen") + ["%ADD12C,0.150*%", "D12*"]
    for c in components:
        xs = [p["x"] for p in c.pads]; ys = [p["y"] for p in c.pads]
        x0, x1 = min(xs) - 1.2, max(xs) + 1.2
        y0, y1 = min(ys) - 1.2, max(ys) + 1.2
        corners = [(x0, y0), (x1, y0), (x1, y1), (x0, y1), (x0, y0)]
        lines.append(f"X{mm(corners[0][0])}Y{mm(corners[0][1])}D02*")
        for x, y in corners[1:]:
            lines.append(f"X{mm(x)}Y{mm(y)}D01*")
    lines += ["M02*"]
    (GERBER / "FelezJoo_v17-F_Silkscreen.gbr").write_text("\n".join(lines) + "\n")

    # Excellon drill file, one tool per diameter.
    drills: dict[float, list[tuple[float, float]]] = defaultdict(list)
    for p in pads:
        drills[round(p["drill"], 2)].append((p["x"], p["y"]))
    dlines = ["M48", "G90", "G04 FelezJoo v17 drill*"]
    for i, d in enumerate(sorted(drills), 1):
        dlines.append(f"T{i:02d}C{d:.3f}")
    dlines.append("%")
    for i, d in enumerate(sorted(drills), 1):
        dlines.append(f"T{i:02d}")
        for x, y in drills[d]:
            dlines.append(f"X{x:.3f}Y{y:.3f}")
    dlines.append("M30")
    (GERBER / "FelezJoo_v17-PTH.drl").write_text("\n".join(dlines) + "\n")


def write_kicad():
    out = [
        "(kicad_pcb (version 20240108) (generator pcbnew)",
        '  (general (thickness 1.6))',
        '  (paper "A4")',
        '  (layers',
        '    (0 "F.Cu" signal)', '    (31 "B.Cu" signal)',
        '    (36 "B.SilkS" user "B.Silkscreen")',
        '    (37 "F.SilkS" user "F.Silkscreen")',
        '    (44 "Edge.Cuts" user)',
        '  )',
        '  (setup (pad_to_mask_clearance 0.0))',
    ]
    for i, name in enumerate(net_names):
        out.append(f'  (net {i} "{name}")')
    for c in components:
        xs = [p["x"] for p in c.pads]; ys = [p["y"] for p in c.pads]
        cx, cy = min(xs), min(ys)
        out += [
            f'  (footprint "v17:{c.ref}" (layer "F.Cu")',
            f'    (at {cx:.4f} {cy:.4f})',
            f'    (attr through_hole)',
            f'    (fp_text reference "{c.ref}" (at 0 -2.2) (layer "F.SilkS") (effects (font (size 1 1))))',
            f'    (fp_text value "{c.value}" (at 3 -4.4) (layer "F.SilkS") (effects (font (size 0.8 0.8))))',
        ]
        for p in c.pads:
            dx, dy = p["x"] - cx, p["y"] - cy
            shape = "rect" if p["shape"] == "rect" else "circle"
            if shape == "rect":
                sz = f'(size {p["rect"][0]:.3f} {p["rect"][1]:.3f})'
            else:
                sz = f'(size {p["size"]:.3f} {p["size"]:.3f})'
            out.append(
                f'    (pad "{p["name"]}" thru_hole {shape} (at {dx:.4f} {dy:.4f}) '
                f'{sz} (drill {p["drill"]:.3f}) (layers "*.Cu" "*.Mask") (net {p["net"]} "{net_names[p["net"]]}"))'
            )
        out.append('  )')
    for nid, segs in routes.items():
        for x1, y1, x2, y2, lay in segs:
            layer = "F.Cu" if lay == 0 else "B.Cu"
            width = 0.9 if net_names[nid] in ("GND", "+5V", "VBAT", "VBAT_BAT") else 0.6
            out.append(f'  (segment (start {x1:.4f} {y1:.4f}) (end {x2:.4f} {y2:.4f}) '
                       f'(width {width:.2f}) (layer "{layer}") (net {nid}))')
    for x, y, nid in vias:
        out.append(f'  (via (at {x:.4f} {y:.4f}) (size 1.6) (drill 0.8) '
                   f'(layers "F.Cu" "B.Cu") (net {nid}))')
    pts = [(0, 0), (BOARD_W, 0), (BOARD_W, BOARD_H), (0, BOARD_H)]
    for i in range(4):
        x1, y1 = pts[i]; x2, y2 = pts[(i + 1) % 4]
        out.append(f'  (gr_line (start {x1:.2f} {y1:.2f}) (end {x2:.2f} {y2:.2f}) '
                   f'(stroke (width 0.1) (type default)) (layer "Edge.Cuts"))')
    out.append(')')
    (ROOT / "FelezJoo_v17.kicad_pcb").write_text("\n".join(out) + "\n")


def write_tables():
    with (ROOT / "netlist.csv").open("w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["net", "pads"])
        for nid, name in enumerate(net_names):
            if nid == 0:
                continue
            pads_here = [f'{p["_ref"]}.{p["name"]}' for p in pads if p["net"] == nid]
            w.writerow([name, " ".join(pads_here)])
    with (ROOT / "BOM.csv").open("w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["Ref", "Value", "Package", "Qty", "Note"])
        for c in components:
            w.writerow([c.ref, c.value, "THT", 1, "home toner-transfer friendly"])
    pad_conflicts = 0
    for i, a in enumerate(pads):
        for b in pads[i + 1:]:
            if math.hypot(a["x"] - b["x"], a["y"] - b["y"]) < \
                    (a["size"] + b["size"]) / 2 + CLEARANCE - 1e-6:
                pad_conflicts += 1
    report = [
        "FelezJoo v17 PCB design check",
        f"board: {BOARD_W} x {BOARD_H} mm, 2 layers, {len(pads)} pads, {len(net_names)-1} nets",
        "track: 0.60 mm signal / 0.90 mm power, clearance 0.40 mm",
        f"routes: {sum(len(v) for v in routes.values())} segments, vias: {len(vias)}",
        "unrouted nets: " + (", ".join(sorted(set(failed))) if failed else "none"),
        f"pad-to-pad clearance violations: {pad_conflicts}",
        "hint: open FelezJoo_v17.kicad_pcb in KiCad and run DRC before fab.",
    ]
    (ROOT / "design_check.txt").write_text("\n".join(report) + "\n")


def write_svg_placement():
    scale = 6
    parts = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{BOARD_W*scale}" height="{BOARD_H*scale}" viewBox="0 0 {BOARD_W} {BOARD_H}">',
             '<rect width="100" height="70" fill="#0d1b26" stroke="#29d3d3" stroke-width="0.4"/>']
    for nid, segs in routes.items():
        col = "#ffd45c" if net_names[nid] in ("GND", "+5V", "VBAT", "VBAT_BAT") else "#29d3d3"
        for x1, y1, x2, y2, lay in segs:
            parts.append(f'<line x1="{x1:.2f}" y1="{y1:.2f}" x2="{x2:.2f}" y2="{y2:.2f}" '
                         f'stroke="{col}" stroke-width="0.6" opacity="{0.9 if lay==1 else 0.35}"/>')
    for x, y, nid in vias:
        parts.append(f'<circle cx="{x:.2f}" cy="{y:.2f}" r="0.8" fill="none" stroke="#b98cff" stroke-width="0.3"/>')
    for c in components:
        for p in c.pads:
            parts.append(f'<circle cx="{p["x"]:.2f}" cy="{p["y"]:.2f}" r="{p["size"]/2:.2f}" '
                         f'fill="#071018" stroke="#e6f2f7" stroke-width="0.2"/>')
        xs = [p["x"] for p in c.pads]; ys = [p["y"] for p in c.pads]
        parts.append(f'<text x="{min(xs):.2f}" y="{min(ys)-1:.2f}" fill="#ff6b6b" font-size="2.2">{c.ref}</text>')
    parts.append("</svg>")
    (ROOT / "placement.svg").write_text("\n".join(parts))


def write_svg_schematic():
    blocks = [
        ("J2 BATTERY", 6, 8, 30, 16), ("D2 / C2", 40, 8, 26, 16),
        ("Q1 IRF840 + snubber", 6, 28, 34, 18), ("U1 TC4420", 44, 28, 25, 18),
        ("BlackPill F411", 10, 50, 38, 16), ("U2 AFE (3V3)", 52, 50, 26, 16),
        ("J6 ESP32-C6 LCD", 82, 28, 15, 18), ("J1 COIL", 6, 28, 34, 18),
        ("J9 SENSE", 82, 50, 15, 16), ("J3/J7/J8", 82, 8, 15, 16),
    ]
    links = [
        (6 + 15, 40, 6 + 15, 24, "VBAT"), (53, 16, 53, 28, "VBAT"),
        (56, 37, 89, 37, "UART"), (48, 58, 78, 58, "SIG"),
        (29, 66, 29, 50, "BAT/ANGLE"), (35, 37, 44, 37, "TX_GATE"),
    ]
    s = ['<svg xmlns="http://www.w3.org/2000/svg" width="1100" height="760" viewBox="0 0 110 76">',
         '<rect width="110" height="76" fill="#071018"/>',
         '<text x="4" y="6" fill="#29d3d3" font-size="3">FelezJoo PI v17 — block schematic (see netlist.csv for exact pins)</text>']
    for name, x, y, w, h in blocks:
        s.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="1" fill="#112533" stroke="#29d3d3" stroke-width="0.25"/>')
        s.append(f'<text x="{x+1}" y="{y+3}" fill="#e6f2f7" font-size="2.2">{name}</text>')
    for x1, y1, x2, y2, lab in links:
        s.append(f'<line x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" stroke="#ffd45c" stroke-width="0.3"/>')
        s.append(f'<text x="{(x1+x2)/2}" y="{(y1+y2)/2-0.4}" fill="#ffd45c" font-size="1.8">{lab}</text>')
    s.append('</svg>')
    (ROOT / "schematic.svg").write_text("\n".join(s))


def main():
    for p in pads:
        p["_ref"] = next(c.ref for c in components if p in c.pads)
    write_gerbers()
    write_kicad()
    write_tables()
    write_svg_placement()
    write_svg_schematic()
    print(f"nets={len(net_names)-1} pads={len(pads)} segments={sum(len(v) for v in routes.values())} "
          f"vias={len(vias)} failed={sorted(set(failed))}")
    for f in ["FelezJoo_v17.kicad_pcb", "placement.svg", "schematic.svg",
              "netlist.csv", "BOM.csv", "design_check.txt"]:
        print("  " + f)


if __name__ == "__main__":
    main()
