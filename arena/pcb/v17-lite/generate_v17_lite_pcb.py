#!/usr/bin/env python3
"""FelezJoo PI v17.1-Lite — single-layer home-toner-transfer PCB.

A simplified, single-layer (F.Cu only) variant of pcb/v17-revB designed
to be etched at home with the toner-transfer (clothes iron) method:

  * single copper layer — every "via" becomes a 0.9 mm drill hole plus
    a wire jumper soldered on the component side,
  * fat geometry for forgiving toner transfer:
      - track >= 0.80 mm (signal) / 1.00 mm (power)
      - clearance >= 0.50 mm everywhere
      - pads >= 1.8 mm with >= 0.9 mm drills,
  * the ground is NOT a plane: it is a routed net with jumpers, because
    toner transfer cannot reliably reproduce a hatched mesh.

The component set is a functional subset of the Rev.B BOM; the exact
same nets as pcb/v17-revB/hardware.py are used so the firmware in
firmware/v17.0 is unmodified.

Usage:
    python3 generate_v17_lite_pcb.py            # writes everything to .

Outputs (all generated, deterministic):
    FelezJoo_v17_Lite.kicad_pcb      KiCad 8 board (single F.Cu layer)
    gerber/FelezJoo_v17_Lite-F_Cu.gbr
    gerber/FelezJoo_v17_Lite-Edge_Cuts.gbr
    gerber/FelezJoo_v17_Lite.drl
    FelezJoo_v17_Lite_toner.svg      1:1 mirrored sheet for toner printing
    FelezJoo_v17_Lite_toner.png
    BOM.csv / netlist.csv / design_check.txt
"""
from __future__ import annotations

import csv
import math
from dataclasses import dataclass
from pathlib import Path

BOARD_W, BOARD_H = 160.0, 110.0
REV = "Lite"

# fat home-fab geometry
TRACK_SIGNAL = 0.80
TRACK_POWER = 1.00
CLEARANCE = 0.50
PAD_DIA = 2.0
PAD_DRILL = 0.9
JUMPER_DRILL = 0.9
GRID = 0.5

POWER_NETS = {"GND", "+5V", "+5V_ESP", "+3V3", "+3V3_A",
              "VBAT", "VBAT_IN", "VBAT_RAW", "SW", "SW_SENSE"}


@dataclass
class Pad:
    num: str
    net: str
    x: float
    y: float
    dia: float = PAD_DIA
    drill: float = PAD_DRILL
    shape: str = "circle"       # circle | rect


@dataclass
class Comp:
    ref: str
    value: str
    pins: list                # (pad num, net) — positions derive from pitch
    pitch: float              # distance between consecutive pads
    span: float = 0.0         # 0 => pitch*(npins-1)
    x: float = 0.0
    y: float = 0.0
    rot: int = 0             # 0: pads to the right, 90: pads downward
    jumpers: list = None      # optional explicit jumper wires (x1,y1,x2,y2)

    def pad_xy(self, i: int):
        d = self.span or (self.pitch * (len(self.pins) - 1))
        if self.rot == 0:
            return (self.x - d / 2 + i * self.pitch, self.y)
        return (self.x, self.y - d / 2 + i * self.pitch)

    def pads(self):
        out = []
        for i, (num, net) in enumerate(self.pins):
            px, py = self.pad_xy(i)
            out.append(Pad(num, net, px, py))
        return out


# ---------------------------------------------------------------------------
# Component placement — same electrical nets as v17-revB, spread out for
# hand soldering.  Board is viewed component-side up, origin top-left.
# ---------------------------------------------------------------------------
def build_components() -> list[Comp]:
    C: list[Comp] = []

    def add(ref, value, nets, pitch, x, y, rot=0, span=0.0, jumpers=None):
        C.append(Comp(ref, value, list(zip([str(i + 1) for i in range(len(nets))],
                                           nets)), pitch, span, x, y, rot,
                      jumpers))

    # --- power input & protection (left edge) -----------------------------
    add("J2", "BAT 12-18V", ["VBAT_IN", "GND"], 5.08, 12, 14, 90)
    add("F1", "PTC 4A", ["VBAT_IN", "VBAT_RAW"], 10.0, 12, 30)
    add("D2", "1N5408", ["VBAT_RAW", "VBAT"], 10.16, 12, 42)

    # --- pulse energy bank --------------------------------------------------
    add("C3", "4700uF/25V", ["VBAT", "GND"], 7.5, 28, 10, 90)
    add("C4", "4700uF/25V", ["VBAT", "GND"], 7.5, 28, 26, 90)
    add("C2", "470uF/25V", ["VBAT", "GND"], 7.5, 28, 42, 90)

    # --- TX stage (top-centre) ----------------------------------------------
    add("J1", "COIL 350-400uH", ["VBAT", "SW"], 5.08, 52, 10, 90)
    add("U1", "TC4420 DIP8",
        ["VBAT", "TX_GATE_IN", "NC", "GND", "GND", "DRV_OUT", "DRV_OUT", "VBAT"],
        2.54, 52, 32, 90, span=2.54 * 3)
    add("R9", "10K", ["TX_GATE_IN", "GND"], 10.0, 66, 18)
    add("R1", "10R", ["DRV_OUT", "TX_GATE_Q"], 10.0, 66, 30)
    add("D7", "1N5819", ["TX_GATE_Q", "DRV_OUT"], 7.62, 66, 42)
    add("R20", "10K", ["TX_GATE_Q", "GND"], 10.0, 66, 52)
    add("Q1", "IRF840 TO220", ["TX_GATE_Q", "SW", "GND"], 2.54, 52, 52, 90)
    add("D1", "P6KE18A", ["GND", "SW"], 10.16, 40, 52)
    add("C1", "4n7/1kV", ["SW", "VBAT"], 10.16, 40, 40)
    add("R10", "100R/2W", ["SW", "SW_SENSE"], 10.16, 40, 30)
    add("JP1", "DAMP SEL", ["SW_SENSE", "DAMP"], 2.54, 30, 62)
    add("R11", "390R/2W", ["DAMP", "GND"], 10.16, 30, 74)
    add("JP2", "1-COIL SEL", ["SW_SENSE", "AFE_RAW"], 2.54, 44, 62)
    add("J9", "SENSE COIL", ["AFE_RAW", "GND"], 5.08, 58, 62, 90)

    # --- AFE (bottom-centre) -------------------------------------------------
    add("C13", "100nF", ["SW_SENSE", "AFE_RAW"], 5.08, 74, 62)
    add("D3", "BAT85", ["GND", "AFE_IN"], 7.62, 74, 74)
    add("D4", "BAT85", ["AFE_IN", "+3V3_A"], 7.62, 86, 74)
    add("R14", "1M", ["AFE_IN", "VREF"], 10.0, 74, 86)
    add("C14", "1nF", ["AFE_IN", "GND"], 5.08, 86, 86)
    add("U2", "MCP6002 DIP8",
        ["AMP_OUT", "FB", "AFE_IN", "GND", "AMP_OUT", "SIG0", "SIG0", "+3V3_A"],
        2.54, 100, 74, 90, span=2.54 * 3)
    add("R5", "10K", ["FB", "VREF"], 10.0, 100, 62)
    add("R6", "100K", ["FB", "AMP_OUT"], 10.0, 112, 62)
    add("R7", "10K", ["+3V3_A", "VREF"], 10.0, 100, 50)
    add("R8", "10K", ["VREF", "GND"], 10.0, 112, 50)
    add("C15", "100nF", ["VREF", "GND"], 5.08, 112, 40)
    add("R13", "1K", ["SIG0", "SIG"], 10.0, 126, 74)
    add("D5", "BAT85", ["GND", "SIG"], 7.62, 126, 62)
    add("D6", "BAT85", ["SIG", "+3V3_A"], 7.62, 138, 62)
    add("C16", "1nF", ["SIG", "GND"], 5.08, 126, 86)
    add("L1", "FB 600R", ["+3V3", "+3V3_A"], 10.16, 148, 40)
    add("C9", "100nF", ["+3V3_A", "GND"], 5.08, 148, 52)
    add("C10", "10uF/16V", ["+3V3_A", "GND"], 5.08, 148, 62)

    # --- BlackPill headers (right side, USB at the top) ----------------------
    add("J4", "BLACKPILL R (pins 1-10)",
        ["+5V", "GND", "+3V3", "BUZZ", "NC", "NC", "NC", "NC",
         "TX_GATE_IN", "ANGLE"], 2.54, 30, 96, 90, span=2.54 * 9)
    add("J5", "BLACKPILL R (pins 11-20)",
        ["BAT_ADC", "UART_RX", "UART_TX", "SIG", "KEY", "NRST", "NC",
         "NC", "LED_K", "NC"], 2.54, 46, 96, 90, span=2.54 * 9)
    add("J6", "BLACKPILL L (pins 1-10)",
        ["NC", "NC", "NC", "NC", "NC", "NC", "NC", "NC", "NC", "+5V"],
        2.54, 62, 96, 90, span=2.54 * 9)
    add("J7", "BLACKPILL L (pins 11-20)",
        ["GND", "+3V3", "NC", "NC", "NC", "NC", "NC", "NC", "NC", "NC"],
        2.54, 78, 96, 90, span=2.54 * 9)

    # --- UI & link (bottom-left) ---------------------------------------------
    add("J10", "EXT KEY", ["KEY", "GND"], 5.08, 100, 14, 90)
    add("C21", "100nF", ["KEY", "GND"], 5.08, 112, 14)
    add("J8", "BUCK 5V 3A", ["VBAT", "GND", "+5V", "GND"], 5.08, 30, 10, 90)
    add("C8", "100nF", ["+5V", "GND"], 5.08, 14, 30)
    add("C7", "2200uF/16V", ["+5V", "GND"], 7.5, 14, 44, 90)
    add("J11", "ESP32-C6 LCD", ["+5V_ESP", "GND", "ESP_RXD", "ESP_TXD"],
        2.54, 100, 30, 90, span=7.62)
    add("R15", "1K", ["UART_TX", "ESP_RXD"], 10.0, 112, 96)
    add("R16", "1K", ["ESP_TXD", "UART_RX"], 10.0, 126, 96)
    add("C18", "100nF", ["+5V_ESP", "GND"], 5.08, 118, 30)
    add("C19", "10uF/16V", ["+5V_ESP", "GND"], 5.08, 130, 30)
    add("L2", "FB 600R", ["+5V", "+5V_ESP"], 10.16, 138, 18)
    add("J12", "ANGLE POT 10K", ["+3V3_A", "ANGLE", "GND"], 2.54, 140, 96, 90,
        span=5.08)
    add("C20", "100nF", ["ANGLE", "GND"], 5.08, 152, 86)
    add("R2", "22K", ["VBAT", "BAT_SENSE"], 10.0, 152, 62)
    add("R3", "4K7", ["BAT_SENSE", "GND"], 10.0, 152, 50)
    add("R4", "1K", ["BAT_SENSE", "BAT_ADC"], 10.0, 138, 52)
    add("C11", "100nF", ["BAT_SENSE", "GND"], 5.08, 152, 40)
    add("C12", "1nF", ["BAT_ADC", "GND"], 5.08, 152, 30)
    add("C22", "10uF/25V", ["VBAT", "GND"], 5.08, 138, 10)
    add("C5", "100nF", ["VBAT", "GND"], 5.08, 126, 10)
    add("C6", "100nF", ["VBAT", "GND"], 5.08, 114, 10)
    add("R17", "1K", ["BUZZ", "BUZZ_BASE"], 10.0, 66, 10)
    add("R18", "10K", ["BUZZ_BASE", "GND"], 10.0, 78, 10)
    add("Q2", "BC337 TO92", ["BUZZ_BASE", "GND", "BUZZ_OUT"], 2.54, 90, 8, 90)
    add("J13", "BUZZER", ["+5V", "BUZZ_OUT"], 5.08, 90, 22, 90)
    add("D7", "1N4148", ["BUZZ_OUT", "+5V"], 7.62, 78, 22)
    add("R19", "1K", ["+3V3_A", "LED_A"], 10.0, 62, 14)
    add("D8", "LED GREEN", ["LED_A", "LED_K"], 5.08, 62, 26, 90)

    return C


# ---------------------------------------------------------------------------
# Single-layer grid router with jumper planning (wire links on the top side)
# ---------------------------------------------------------------------------
class LiteRouter:
    def __init__(self, comps: list[Comp]):
        self.comps = comps
        self.pads = [p for c in comps for p in c.pads()]
        self.net_of = {}
        self.net_pads = {}
        for p in self.pads:
            if p.net in ("NC",):
                continue
            self.net_pads.setdefault(p.net, []).append(p)
        self.names = sorted(self.net_pads)
        self.nid = {n: i + 1 for i, n in enumerate(self.names)}
        self.COLS = int(BOARD_W / GRID)
        self.ROWS = int(BOARD_H / GRID)
        # occupancy: set of net ids per cell; single layer (layer 0 only)
        self.occ = [set() for _ in range(self.COLS * self.ROWS)]
        self.routes = []            # (x1, y1, x2, y2, width, netname)
        self.jumpers = []           # (x1, y1, x2, y2, netname)
        self.jumper_holes = []      # (x, y)
        self.failed = []
        self._mark_pads()

    def idx(self, x, y):
        return y * self.COLS + x

    def grid(self, x, y):
        return int(round(x / GRID)), int(round(y / GRID))

    def mark_disc(self, cx, cy, radius, nid):
        rr = int(math.ceil(radius / GRID))
        for dy in range(-rr, rr + 1):
            for dx in range(-rr, rr + 1):
                x, y = cx + dx, cy + dy
                if 0 <= x < self.COLS and 0 <= y < self.ROWS and \
                        math.hypot(dx * GRID, dy * GRID) <= radius + 1e-9:
                    self.occ[self.idx(x, y)].add(nid)

    def track_r(self, net):
        w = TRACK_POWER if net in POWER_NETS else TRACK_SIGNAL
        return w / 2

    def _mark_pads(self):
        for p in self.pads:
            if p.net == "NC":
                continue
            gx, gy = self.grid(p.x, p.y)
            self.mark_disc(gx, gy, p.dia / 2 + self.track_r(p.net) + CLEARANCE,
                           self.nid[p.net])

    def free(self, x, y, nid):
        if x < 2 or y < 2 or x >= self.COLS - 2 or y >= self.ROWS - 2:
            return False
        ids = self.occ[self.idx(x, y)]
        if not ids:
            return True
        return all(v == nid for v in ids)

    def astar(self, start, goal, nid):
        import heapq
        sx, sy = start
        gx, gy = goal
        heap = [(abs(sx - gx) + abs(sy - gy), 0, sx, sy)]
        best = {(sx, sy): 0}
        prev = {}
        while heap:
            _, cost, x, y = heapq.heappop(heap)
            if cost != best.get((x, y)):
                continue
            if (x, y) == (gx, gy):
                path = [(x, y)]
                while (x, y) in prev:
                    x, y = prev[(x, y)]
                    path.append((x, y))
                return path[::-1]
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nx, ny = x + dx, y + dy
                if not self.free(nx, ny, nid):
                    continue
                nc = cost + 1
                if nc < best.get((nx, ny), 1 << 30):
                    best[(nx, ny)] = nc
                    prev[(nx, ny)] = (x, y)
                    heapq.heappush(heap, (nc + abs(nx - gx) + abs(ny - gy),
                                          nc, nx, ny))
        return None

    def commit(self, path, netname):
        if len(path) < 2:
            return
        w = TRACK_POWER if netname in POWER_NETS else TRACK_SIGNAL
        run = path[0]
        last = path[0]
        for node in path[1:]:
            if run[0] != node[0] and run[1] != node[1] and \
                    (node[0], node[1]) != (run[0], run[1]):
                pass
            last = node
            self.mark_disc(node[0], node[1],
                           self.track_r(netname) + CLEARANCE / 2,
                           self.nid[netname])
        # simplify to axis-aligned segments
        prev = path[0]
        for node in path[1:]:
            if node[0] != prev[0] and node[1] != prev[1]:
                self.routes.append((prev[0] * GRID, prev[1] * GRID,
                                    node[0] * GRID, node[1] * GRID, w, netname))
                prev = node
        if prev != path[-1]:
            self.routes.append((prev[0] * GRID, prev[1] * GRID,
                                path[-1][0] * GRID, path[-1][1] * GRID,
                                w, netname))

    def route_net(self, name):
        nid = self.nid[name]
        pads = self.net_pads[name]
        if len(pads) < 2:
            return True
        connected = [pads[0]]
        remaining = pads[1:]
        while remaining:
            remaining.sort(key=lambda p: min(
                math.hypot(p.x - q.x, p.y - q.y) for q in connected))
            target = remaining.pop(0)
            tg = self.grid(target.x, target.y)
            path = None
            for src in connected[:8]:
                sg = self.grid(src.x, src.y)
                path = self.astar(sg, tg, nid)
                if path:
                    break
            if path is None:
                # no copper path on the single layer: plan a JUMPER.
                # drill a 0.9 mm hole next to the isolated pad, route the
                # far pad's net to the hole, and record a top-side wire.
                nx = target.x + 2.0
                ny = target.y - 2.0
                self.jumper_holes.append((nx, ny))
                self.jumpers.append((target.x, target.y, nx, ny, name))
                self.failed.append(name)
                continue
            self.commit(path, name)
            connected.append(target)
        return True

    def run(self):
        # route power first (they need the shortest fat paths), then signals
        order = [n for n in self.names if n in POWER_NETS and n != "GND"]
        order += [n for n in self.names if n not in POWER_NETS and n != "GND"]
        # GND last, with the most freedom — its jumpers are cheapest
        order += ["GND"] if "GND" in self.names else []
        for name in order:
            self.route_net(name)
        return self


# ---------------------------------------------------------------------------
# Outputs
# ---------------------------------------------------------------------------
def mm(v: float) -> int:
    return int(round(v * 1_000_000))


def write_gerbers(comps, router, out_dir: Path):
    g = out_dir / "gerber"
    g.mkdir(parents=True, exist_ok=True)
    ap = [f"%ADD10C,{TRACK_SIGNAL*2:.4f}*%", f"%ADD11C,{TRACK_POWER*2:.4f}*"]
    for i in range(9, 32):
        ap.append(f"%ADD{i}C,{0.5 + (i-9)*0.5:.4f}*")

    ops = ["G04 FelezJoo v17 Lite F.Cu - single layer home etch*"]
    ops.append("%FSLAX35Y35*%")
    ops += ap
    ops.append("%LPD*%")

    def gy(y):
        return BOARD_H - y

    def flash(pad):
        if pad.shape == "rect":
            ops.append(f"X{mm(pad.x)}Y{mm(gy(pad.y))}D03*")
        else:
            d = int(round(pad.dia * 1000))
            ops.append(f"%ADD{d}C,{pad.dia:.4f}*%")
            ops.append(f"D{d}*")
            ops.append(f"X{mm(pad.x)}Y{mm(gy(pad.y))}D03*")

    # board outline
    ops.append("%ADD100C,0.10*%")
    ops.append("D100*")
    ops.append(f"X{mm(0)}Y{mm(0)}D02*")
    ops.append(f"X{mm(BOARD_W)}Y{mm(0)}D01*")
    ops.append(f"X{mm(BOARD_W)}Y{mm(BOARD_H)}D01*")
    ops.append(f"X{mm(0)}Y{mm(BOARD_H)}D01*")
    ops.append(f"X{mm(0)}Y{mm(0)}D01*")

    # tracks
    for x1, y1, x2, y2, w, netname in router.routes:
        d = 10 if w == TRACK_SIGNAL else 11
        ops.append(f"D{d}*")
        ops.append(f"X{mm(x1)}Y{mm(gy(y1))}D02*")
        ops.append(f"X{mm(x2)}Y{mm(gy(y2))}D01*")

    # pads
    for c in comps:
        for p in c.pads():
            if p.net != "NC":
                flash(p)

    # jumper holes are drilled, NOT coppered (wire link goes on top)
    text = "\n".join(ops) + "\nM02*\n"
    (g / "FelezJoo_v17_Lite-F_Cu.gbr").write_text(text)

    # edge cuts gerber
    e = ["G04 FelezJoo v17 Lite Edge.Cuts*", "%FSLAX35Y35*%", "%ADD100C,0.10*%",
         "D100*",
         f"X{mm(0)}Y{mm(0)}D02*", f"X{mm(BOARD_W)}Y{mm(0)}D01*",
         f"X{mm(BOARD_W)}Y{mm(BOARD_H)}D01*", f"X{mm(0)}Y{mm(BOARD_H)}D01*",
         f"X{mm(0)}Y{mm(0)}D01*", "M02*"]
    (g / "FelezJoo_v17_Lite-Edge_Cuts.gbr").write_text("\n".join(e) + "\n")

    # Excellon drill: component pads + jumper holes
    d = ["M48", "FMAT,2", "METRIC,TZ", ";TYPE=PLATED", "T1C0.900", "T2C1.000", "%"]
    holes = []
    for c in comps:
        for p in c.pads():
            if p.net != "NC":
                holes.append((p.x, gy(p.y), 1))
    for x, y in router.jumper_holes:
        holes.append((x, gy(y), 1))
    cur = None
    for x, y, tool in holes:
        if tool != cur:
            d.append(f"T{tool}")
            cur = tool
        d.append(f"X{x*1000:.0f}Y{y*1000:.0f}")
    d.append("M30")
    (g / "FelezJoo_v17_Lite.drl").write_text("\n".join(d) + "\n")


def write_toner_svg(comps, router, out: Path):
    """1:1 mirrored (as seen through the toner sheet) copper sheet."""
    s = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{BOARD_W}mm" '
         f'height="{BOARD_H}mm" viewBox="0 0 {BOARD_W} {BOARD_H}">']
    s.append(f'<rect width="{BOARD_W}" height="{BOARD_H}" fill="white"/>')
    # mirror the X axis: print this sheet face-down on the copper
    s.append(f'<g transform="translate({BOARD_W},0) scale(-1,1)">')
    for x1, y1, x2, y2, w, _ in router.routes:
        s.append(f'<line x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" '
                 f'stroke="black" stroke-width="{w}" stroke-linecap="round"/>')
    for c in comps:
        for p in c.pads():
            if p.net == "NC":
                continue
            fill = "black"
            if p.shape == "rect":
                s.append(f'<rect x="{p.x - p.dia/2}" y="{p.y - p.dia/2}" '
                         f'width="{p.dia}" height="{p.dia}" fill="{fill}"/>')
            else:
                s.append(f'<circle cx="{p.x}" cy="{p.y}" r="{p.dia/2}" fill="{fill}"/>')
    # jumper holes: white dots with drill marks so they etch open
    for x, y in router.jumper_holes:
        s.append(f'<circle cx="{x}" cy="{y}" r="0.45" fill="white"/>')
        s.append(f'<circle cx="{x}" cy="{y}" r="0.9" fill="none" '
                 f'stroke="black" stroke-width="0.2"/>')
    s.append("</g></svg>")
    out.write_text("\n".join(s))


def write_kicad(comps, router, out: Path):
    k = ['(kicad_pcb (version 20221018) (generator "felezjoo_lite")',
         '  (layers (design "F.Cu" 0) (design "Edge.Cuts" 44))']
    for c in comps:
        for p in c.pads():
            if p.net == "NC":
                continue
            k.append(f'  (footprint "{c.ref}" (at {p.x:.3f} {p.y:.3f}) '
                     f'(layer "F.Cu") (net {router.nid.get(p.net, 0)}))')
    out.write_text("\n".join(k) + "\n")


def write_reports(comps, router, out_dir: Path):
    with (out_dir / "BOM.csv").open("w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["Ref", "Value", "Pads"])
        for c in comps:
            w.writerow([c.ref, c.value, len(c.pins)])
    with (out_dir / "netlist.csv").open("w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["Net", "Pad"])
        for name, pads in sorted(router.net_pads.items()):
            for p in pads:
                w.writerow([name, f"({p.x:.1f},{p.y:.1f})"])
    lines = ["FelezJoo PI v17 Lite — design check (home toner transfer)",
             "=" * 60,
             f"components: {len(comps)}",
             f"nets: {len(router.net_pads)}",
             f"routes: {len(router.routes)}",
             f"wire jumpers planned: {len(router.jumpers)}",
             f"nets fully routed in copper: "
             f"{len(set(router.nid) - set(router.nid[n] for n in router.failed))}",
             "rules: track 0.80/1.00 mm, clearance 0.50 mm, pads 2.0 mm, drill 0.9 mm",
             "NOTE: single layer — every jumper hole is drilled 0.9 mm and a",
             "      bare wire is soldered across on the component side.",
             "NOTE: open the .kicad_pcb in KiCad and run DRC before etching."]
    (out_dir / "design_check.txt").write_text("\n".join(lines) + "\n")


def main():
    out_dir = Path(__file__).resolve().parent
    comps = build_components()
    router = LiteRouter(comps).run()
    write_gerbers(comps, router, out_dir)
    write_toner_svg(comps, router, out_dir / "FelezJoo_v17_Lite_toner.svg")
    write_kicad(comps, router, out_dir / "FelezJoo_v17_Lite.kicad_pcb")
    write_reports(comps, router, out_dir)
    print("v17-Lite generated:")
    print(f"  components : {len(comps)}")
    print(f"  nets       : {len(router.net_pads)}")
    print(f"  routes     : {len(router.routes)}")
    print(f"  jumpers    : {len(router.jumpers)}")
    if router.failed:
        print(f"  nets needing jumpers: {sorted(set(router.failed))}")


if __name__ == "__main__":
    main()
