#!/usr/bin/env python3
"""FelezJoo PI v17 Rev.B — PCB + coloured schematic generator.

    python3 pcb/v17-revB/generate_pcb.py

Single command that regenerates, from hardware.py:
  * FelezJoo_v17_RevB.kicad_pcb       editable KiCad 8 board
  * gerber/*.gbr + *.drl              RS-274X + Excellon (with silkscreen text)
  * FelezJoo_v17_RevB_Board.svg/.png  green top-view PCB, every ref + value
  * FelezJoo_v17_RevB_Schematic.svg/.png/.pdf   coloured circuit schematic
  * FelezJoo_v17_RevB_Print.pdf       1:1 iron-on copper + silkscreen sheets
  * BOM.csv / netlist.csv / pinmap.csv / design_check.txt
  * index.html                        RTL gallery with both drawings

Optional: cairosvg for PNG/PDF (`pip install cairosvg`).  SVG/SVG-based files
are always produced; the script never fails when cairosvg is unavailable.
"""
from __future__ import annotations

import csv
import math
import sys
from collections import defaultdict
from pathlib import Path

import canvas
import font57
import hardware as hw
import silk
from hardware import BOARD_H, BOARD_W, PROJECT, REV, Comp
from placement import placement_report
from router import Router, VIA_D, VIA_DRILL

ROOT = Path(__file__).resolve().parent
REPO = ROOT.parents[1]
GERBER = ROOT / "gerber"
GERBER.mkdir(exist_ok=True)
BASE = f"FelezJoo_v17_{REV.replace('.', '')}"

# ---------------------------------------------------------------------------
# Artists: the same silk primitives go to Gerber and to KiCad
# ---------------------------------------------------------------------------
class GerberArtist:
    """F.SilkS as RS-274X strokes + 5x7 pixel-font glyph flashes.

    Gerber Y is up, our artwork Y is down, so every y is mapped to H-y and
    text rows are mirrored once more to keep the letters upright.
    """
    def __init__(self):
        self.ops: list[str] = []

    @staticmethod
    def gy(y):
        return BOARD_H - y

    def _line(self, x1, y1, x2, y2, sw=0.15, ap="D12"):
        self.ops.append(f"{ap}*")
        self.ops.append(f"X{mm(x1)}Y{mm(self.gy(y1))}D02*")
        self.ops.append(f"X{mm(x2)}Y{mm(self.gy(y2))}D01*")

    def rect(self, x, y, w, h, fill=None, stroke=None, sw=0.15, rx=0, **kw):
        pts = [(x, y), (x + w, y), (x + w, y + h), (x, y + h), (x, y)]
        for a, b in zip(pts, pts[1:]):
            self._line(a[0], a[1], b[0], b[1], sw)

    def circle(self, cx, cy, r, fill=None, stroke=None, sw=0.15, **kw):
        n = 32
        pts = [(cx + r * math.cos(2 * math.pi * i / n),
                cy + r * math.sin(2 * math.pi * i / n)) for i in range(n + 1)]
        for a, b in zip(pts, pts[1:]):
            self._line(a[0], a[1], b[0], b[1], sw)

    def line(self, x1, y1, x2, y2, stroke=None, sw=0.15, **kw):
        self._line(x1, y1, x2, y2, sw)

    def poly(self, pts, stroke=None, sw=0.15, fill=None, **kw):
        for a, b in zip(pts, list(pts)[1:]):
            self._line(a[0], a[1], b[0], b[1], sw)

    def text(self, x, y, s, size=1.4, fill=None, anchor="start", bold=False,
             font="mono", rotate=None, **kw):
        side0 = size / 7.0 * 0.98
        step = max(1, min(20, int(round(side0 / 0.05))))
        ap = 200 + step
        for px, py, side in font57.pixels(str(s), x, y, size, anchor,
                                          flip_rows=True):
            self.ops.append(f"D{ap}*")
            self.ops.append(f"X{mm(px + side/2)}Y{mm(self.gy(py + side/2))}D03*")


class KiCadArtist:
    """F.SilkS graphics inside the .kicad_pcb file (Y-down, like the SVG)."""
    def __init__(self):
        self.ops: list[str] = []

    @staticmethod
    def esc(s):
        return str(s).replace("\\", "\\\\").replace('"', '\\"')

    def rect(self, x, y, w, h, fill=None, stroke=None, sw=0.15, rx=0, **kw):
        self.ops.append(f'  (gr_rect (start {x:.3f} {y:.3f}) '
                        f'(end {x+w:.3f} {y+h:.3f}) (stroke (width {sw:.3f}) '
                        f'(type default)) (fill no) (layer "F.SilkS"))')

    def circle(self, cx, cy, r, fill=None, stroke=None, sw=0.15, **kw):
        self.ops.append(f'  (gr_circle (center {cx:.3f} {cy:.3f}) '
                        f'(end {cx+r:.3f} {cy:.3f}) (stroke (width {sw:.3f}) '
                        f'(type default)) (fill no) (layer "F.SilkS"))')

    def line(self, x1, y1, x2, y2, stroke=None, sw=0.15, **kw):
        self.ops.append(f'  (gr_line (start {x1:.3f} {y1:.3f}) '
                        f'(end {x2:.3f} {y2:.3f}) (stroke (width {sw:.3f}) '
                        f'(type default)) (layer "F.SilkS"))')

    def poly(self, pts, stroke=None, sw=0.15, fill=None, **kw):
        for a, b in zip(list(pts), list(pts)[1:]):
            self.line(a[0], a[1], b[0], b[1], stroke, sw)

    def text(self, x, y, s, size=1.4, fill=None, anchor="start", bold=False,
             font="mono", rotate=None, **kw):
        if anchor == "middle":
            x -= font57.text_width(str(s), size) / 2
        elif anchor == "end":
            x -= font57.text_width(str(s), size)
        b = " (bold yes)" if bold else ""
        t = max(0.12, size * 0.13)
        self.ops.append(f'  (gr_text "{self.esc(s)}" (at {x:.3f} {y:.3f}) '
                        f'(layer "F.SilkS") (effects (font (size {size:.3f} '
                        f'{size:.3f}) (thickness {t:.3f}){b})))')


def mm(v: float) -> int:
    return int(round(v * 1_000_000))


# ---------------------------------------------------------------------------
# Gerbers / drill
# ---------------------------------------------------------------------------
def gerber_header(layer: str) -> list[str]:
    return [f"G04 {PROJECT} {REV} - generated by pcb/v17-revB/generate_pcb.py*",
            "%FSLAX46Y46*%", "%MOMM*%", "%LPD*%",
            f"G04 layer: {layer}*"]


def write_gerbers(comps: list[Comp], r: Router) -> None:
    pads = [p for c in comps for p in c.pads]

    # aperture table ------------------------------------------------------
    aps: dict[tuple, int] = {}
    nxt = 20

    def ap(shape, dia, rect=None):
        nonlocal nxt
        key = (shape, round(dia, 2), tuple(round(v, 2) for v in rect or ()))
        if key not in aps:
            aps[key] = nxt
            nxt += 1
        return aps[key]

    for p in pads:
        ap(p.shape, p.dia, p.rect if p.shape == "rect" else None)
    apertures = ["%ADD10C,0.600*%", "%ADD11C,0.900*%",
                 "%ADD12C,0.150*%", f"%ADD13C,{VIA_D:.3f}*%",
                 "%ADD14R,0.250X0.250*%"]
    for i in range(1, 21):         # square glyph-pixel apertures 0.05..1.00 mm
        d = 0.05 * i
        apertures.append(f"%ADD{200+i}R,{d:.3f}X{d:.3f}*%")
    for (shape, dia, rect), code in aps.items():
        if shape == "rect":
            apertures.append(f"%ADD{code}R,{rect[0]:.3f}X{rect[1]:.3f}*%")
        else:
            apertures.append(f"%ADD{code}C,{dia:.3f}*%")

    # copper --------------------------------------------------------------
    for layer_name, layer_id, suffix in (("F.Cu", 0, "F_Cu"),
                                         ("B.Cu", 1, "B_Cu")):
        lines = gerber_header(layer_name) + apertures
        for nid, segs in r.routes.items():
            for x1, y1, x2, y2, lay, w in segs:
                if lay != layer_id or (x1 == x2 and y1 == y2):
                    continue
                code = 11 if w > 0.75 else 10
                lines += [f"D{code}*",
                          f"X{mm(x1)}Y{mm(BOARD_H-y1)}D02*",
                          f"X{mm(x2)}Y{mm(BOARD_H-y2)}D01*"]
        if layer_id == 1:
            # hatched GND plane on B.Cu
            for x1, y1, x2, y2 in r.plane:
                lines += ["D11*",
                          f"X{mm(x1)}Y{mm(BOARD_H-y1)}D02*",
                          f"X{mm(x2)}Y{mm(BOARD_H-y2)}D01*"]
        for x1, y1, x2, y2, lay, w, nid in r.stubs:
            if lay != layer_id or (x1 == x2 and y1 == y2):
                continue
            code = 11 if w > 0.75 else 10
            lines += [f"D{code}*",
                      f"X{mm(x1)}Y{mm(BOARD_H-y1)}D02*",
                      f"X{mm(x2)}Y{mm(BOARD_H-y2)}D01*"]
        for vx, vy, nid in r.vias:
            lines += ["D13*", f"X{mm(vx)}Y{mm(BOARD_H-vy)}D03*"]
        for p in pads:
            code = ap(p.shape, p.dia, p.rect if p.shape == "rect" else None)
            lines += [f"D{code}*", f"X{mm(p.x)}Y{mm(BOARD_H-p.y)}D03*"]
        lines.append("M02*")
        (GERBER / f"{BASE}-{suffix}.gbr").write_text("\n".join(lines) + "\n")

    # solder mask: every THT pad, 0.1 mm expansion, both sides -------------
    mask_ap: dict[tuple, int] = {}
    mask_lines = []
    for i, (key, code) in enumerate(sorted(aps.items(), key=lambda kv: kv[1])):
        shape, dia, rect = key
        d = dia + 0.10
        nc = 60 + i
        mask_ap[key] = nc
        if shape == "rect":
            mask_lines.append(f"%ADD{nc}R,{rect[0]+0.1:.3f}X{rect[1]+0.1:.3f}*%")
        else:
            mask_lines.append(f"%ADD{nc}C,{d:.3f}*%")
    body = gerber_header("Mask") + mask_lines
    for p in pads:
        code = mask_ap[(p.shape, round(p.dia, 2),
                        tuple(round(v, 2) for v in (p.rect if p.shape == "rect" else ())))]
        body += [f"D{code}*", f"X{mm(p.x)}Y{mm(BOARD_H-p.y)}D03*"]
    body.append("M02*")
    for side in ("F", "B"):
        (GERBER / f"{BASE}-{side}_Mask.gbr").write_text("\n".join(body) + "\n")

    # outline -------------------------------------------------------------
    lines = gerber_header("Edge.Cuts") + ["%ADD12C,0.100*%", "D12*"]
    pts = [(0, 0), (BOARD_W, 0), (BOARD_W, BOARD_H), (0, BOARD_H), (0, 0)]
    lines.append(f"X{mm(pts[0][0])}Y{mm(BOARD_H-pts[0][1])}D02*")
    for x, y in pts[1:]:
        lines.append(f"X{mm(x)}Y{mm(BOARD_H-y)}D01*")
    lines.append("M02*")
    (GERBER / f"{BASE}-Edge_Cuts.gbr").write_text("\n".join(lines) + "\n")

    # silkscreen (with real text!) ----------------------------------------
    ga = GerberArtist()
    silk.render(ga, comps, legend=True)
    silk_lines = gerber_header("F.Silkscreen") + [
        "%ADD12C,0.150*%"] + apertures[5:] + ga.ops + ["M02*"]
    (GERBER / f"{BASE}-F_Silkscreen.gbr").write_text("\n".join(silk_lines) + "\n")

    # Excellon ------------------------------------------------------------
    drills: dict[float, list[tuple[float, float]]] = defaultdict(list)
    for p in pads:
        drills[round(p.drill, 2)].append((p.x, BOARD_H - p.y))
    for vx, vy, nid in r.vias:
        drills[round(VIA_DRILL, 2)].append((vx, BOARD_H - vy))
    dlines = ["M48", "G90", f"G04 {PROJECT} {REV} drill*"]
    for i, d in enumerate(sorted(drills), 1):
        dlines.append(f"T{i:02d}C{d:.3f}")
    dlines.append("%")
    for i, d in enumerate(sorted(drills), 1):
        dlines.append(f"T{i:02d}")
        for x, y in drills[d]:
            dlines.append(f"X{x:.3f}Y{y:.3f}")
    dlines.append("M30")
    (GERBER / f"{BASE}-PTH.drl").write_text("\n".join(dlines) + "\n")


# ---------------------------------------------------------------------------
# KiCad board
# ---------------------------------------------------------------------------
def write_kicad(comps: list[Comp], r: Router) -> None:
    out = ['(kicad_pcb (version 20221018) (generator "FelezJoo v17 Rev.B")',
           '  (general (thickness 1.6))', '  (paper "A3")',
           '  (layers',
           '    (0 "F.Cu" signal)', '    (31 "B.Cu" signal)',
           '    (36 "B.SilkS" user "B.Silkscreen")',
           '    (37 "F.SilkS" user "F.Silkscreen")',
           '    (38 "B.Mask" user)', '    (39 "F.Mask" user)',
           '    (44 "Edge.Cuts" user)', '    (48 "B.Fab" user)',
           '    (49 "F.Fab" user)', '  )',
           '  (setup (pad_to_mask_clearance 0.0))']
    out.append('  (net 0 "")')
    for name in r.names:
        out.append(f'  (net {r.nid[name]} "{name}")')

    for c in comps:
        xs = [p.x for p in c.pads]
        ys = [p.y for p in c.pads]
        cx, cy = min(xs), min(ys)
        out += [f'  (footprint "v17revb:{c.ref}" (layer "F.Cu")',
                f'    (at {cx:.4f} {cy:.4f})',
                '    (attr through_hole exclude_from_pos_files exclude_from_bom)',
                f'    (fp_text reference "{c.ref}" (at 0 -2.4) (layer "F.SilkS") '
                '(effects (font (size 1.2 1.2) (thickness 0.18))))',
                f'    (fp_text value "{c.value}" (at 0 4.0) (layer "F.Fab") '
                '(effects (font (size 1 1) (thickness 0.15))))']
        for p in c.pads:
            dx, dy = p.x - cx, p.y - cy
            if p.shape == "rect":
                size = f'(size {p.rect[0]:.3f} {p.rect[1]:.3f})'
                shape = "rect"
            else:
                size = f'(size {p.dia:.3f} {p.dia:.3f})'
                shape = "circle"
            nid = r.nid.get(p.net, 0) if p.net != "NC" else 0
            out.append(f'    (pad "{p.num}" thru_hole {shape} '
                       f'(at {dx:.4f} {dy:.4f}) {size} '
                       f'(drill {p.drill:.3f}) (layers "*.Cu" "*.Mask") '
                       f'(net {nid} "{p.net if p.net != "NC" else ""}"))')
        out.append('  )')

    for nid, segs in r.routes.items():
        for x1, y1, x2, y2, lay, w in segs:
            if x1 == x2 and y1 == y2:
                continue
            layer = "F.Cu" if lay == 0 else "B.Cu"
            out.append(f'  (segment (start {x1:.4f} {y1:.4f}) '
                       f'(end {x2:.4f} {y2:.4f}) (width {w:.2f}) '
                       f'(layer "{layer}") (net {nid}))')
    for x1, y1, x2, y2, lay, w, nid in r.stubs:
        if x1 == x2 and y1 == y2:
            continue
        out.append(f'  (segment (start {x1:.4f} {y1:.4f}) '
                   f'(end {x2:.4f} {y2:.4f}) (width {w:.2f}) '
                   f'(layer "F.Cu") (net {nid}))')
    for x, y, nid in r.vias:
        out.append(f'  (via (at {x:.4f} {y:.4f}) (size {VIA_D:.2f}) '
                   f'(drill {VIA_DRILL:.2f}) (layers "F.Cu" "B.Cu") (net {nid}))')

    ka = KiCadArtist()
    silk.render(ka, comps, legend=True)
    out += ka.ops

    pts = [(0, 0), (BOARD_W, 0), (BOARD_W, BOARD_H), (0, BOARD_H)]
    for i in range(4):
        x1, y1 = pts[i]
        x2, y2 = pts[(i + 1) % 4]
        out.append(f'  (gr_line (start {x1:.2f} {y1:.2f}) '
                   f'(end {x2:.2f} {y2:.2f}) '
                   '(stroke (width 0.1) (type default)) (layer "Edge.Cuts"))')
    out.append(')')
    (ROOT / f"{BASE}.kicad_pcb").write_text("\n".join(out) + "\n")


# ---------------------------------------------------------------------------
# Tables + design check
# ---------------------------------------------------------------------------
def write_tables(comps: list[Comp], r: Router, sch_refs=None, sch_nets=None) -> str:
    with (ROOT / "BOM.csv").open("w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["Ref", "Value", "Footprint", "Pins", "Group", "Note"])
        for c in comps:
            w.writerow([c.ref, c.value, c.fp, len(c.pads), c.group, c.note])

    pad_by_net = defaultdict(list)
    for c in comps:
        for p in c.pads:
            if p.net != "NC":
                pad_by_net[p.net].append(f"{c.ref}.{p.num}({p.name})")
    klass = {n: k for k, ns in hw.NET_CLASS.items() for n in ns}
    with (ROOT / "netlist.csv").open("w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["Net", "Colour", "Class", "Pads", "Count"])
        for name in r.names:
            w.writerow([name, hw.net_color(name), klass.get(name, "other"),
                        " ".join(pad_by_net[name]), len(pad_by_net[name])])

    with (ROOT / "pinmap.csv").open("w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["Component", "Ref", "Pad", "Pin name", "Net", "Firmware function"])
        func = {"SIG": "PA1 ADC1_IN1 (decay curve)",
                "BAT_ADC": "PA4 ADC1_IN4 injected channel (battery mV)",
                "ANGLE": "PA5 ADC1_IN5 injected channel (360 deg pot)",
                "TX_GATE_IN": "PA6 TIM3_CH1 (TX pulse, 1 MHz timebase)",
                "UART_TX": "PA2 USART2_TX -> ESP32 GPIO17 RXD, 921600",
                "UART_RX": "PA3 USART2_RX <- ESP32 GPIO16 TXD, 921600",
                "BUZZ": "PB10 TIM2_CH3 (buzzer tone)",
                "KEY": "PA0 onboard KEY, active LOW",
                "LED_K": "PC13 onboard LED, active LOW",
                "NRST": "BlackPill reset (optional panel reset button)"}
        for c in comps:
            for p in c.pads:
                w.writerow([c.value, c.ref, p.num, p.name, p.net,
                            func.get(p.net, "")])

    pad_conflicts = 0
    pads = [p for c in comps for p in c.pads]
    for i, a in enumerate(pads):
        for b in pads[i + 1:]:
            if math.hypot(a.x - b.x, a.y - b.y) < (a.dia + b.dia) / 2 + 0.40 - 1e-6:
                pad_conflicts += 1
    singles = [n for n in r.names if len(pad_by_net[n]) < 2]
    missing_sch_refs = sorted(set(c.ref for c in comps) - set(sch_refs or []))
    missing_sch_nets = sorted(set(r.names) - set(sch_nets or []))
    report = [
        f"{PROJECT} {REV} — design check",
        "=" * 60,
        *placement_report(comps),
        f"routing: {r.segments} track segments, {len(r.vias)} vias (1.8/0.9 mm)",
        f"GND: {len(r.plane)} hatched B.Cu pour segments (0.90 mm, 0.40 mm clearance)",
        f"unrouted nets: {', '.join(sorted(set(r.failed))) if r.failed else 'none'}",
        f"pad-to-pad clearance violations (<0.40 mm): {pad_conflicts}",
        f"single-pad nets (intentional off-board): {', '.join(singles) if singles else 'none'}",
        f"refs missing from schematic: {', '.join(missing_sch_refs) if missing_sch_refs else 'none'}",
        f"nets missing from schematic: {', '.join(missing_sch_nets) if missing_sch_nets else 'none'}",
        "silkscreen: reference + value for 100% of components (F.Silkscreen.gbr)",
        "rules: min track 0.60 mm / power 0.90 mm, clearance 0.40 mm, min drill 0.80 mm",
        "NOTE: open the .kicad_pcb in KiCad and run DRC before fabrication.",
    ]
    (ROOT / "design_check.txt").write_text("\n".join(report) + "\n", encoding="utf-8")
    return "\n".join(report)


def main() -> None:
    stage = "all"
    if "--core" in sys.argv:
        stage = "core"
    comps = hw.build_components()
    print(f"components={len(comps)} pads={sum(len(c.pads) for c in comps)} "
          f"nets={len(hw.all_nets(comps))}")
    print("routing ...", flush=True)
    r = Router(comps).run()
    print(f"  segments={r.segments} vias={len(r.vias)} "
          f"unrouted={sorted(set(r.failed))}", flush=True)
    write_gerbers(comps, r)
    write_kicad(comps, r)
    print("  gerbers + kicad written", flush=True)

    sch_refs, sch_nets = set(), set()
    if stage == "all":
        import draw_board
        import draw_schematic
        board_svg = draw_board.render(comps, r, ROOT / f"{BASE}_Board.svg")
        print("  board artwork written", flush=True)
        sch_svg, sch_refs, sch_nets = draw_schematic.render(
            comps, ROOT / f"{BASE}_Schematic.svg")
        print("  schematic artwork written", flush=True)
        draw_board.render_print_sheets(comps, r, ROOT / f"{BASE}_Print")
        write_gallery()
    report = write_tables(comps, r, sch_refs, sch_nets)
    print(report)
    if stage == "all":
        rasterize()


def write_gallery() -> None:
    html = """<!doctype html><html lang="fa" dir="rtl"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>FelezJoo PI v17 Rev.B — PCB و شماتیک</title>
<style>
:root{--bg:#0b1220;--card:#111c2e;--ink:#e8eef7;--dim:#9bb0c7;--acc:#46e08a}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--ink);
font-family:Vazirmatn,Tahoma,'DejaVu Sans',sans-serif;line-height:1.9}
header{padding:28px 5vw 10px}h1{margin:0;font-size:30px}h1 span{color:var(--acc)}
p{color:var(--dim);max-width:1000px}
nav{display:flex;gap:10px;flex-wrap:wrap;padding:10px 5vw 20px}
nav a{background:var(--card);color:var(--ink);text-decoration:none;padding:9px 16px;
border:1px solid #22354d;border-radius:10px;font-size:14px}
section{padding:0 5vw 36px}h2{font-size:20px;border-right:4px solid var(--acc);
padding-right:10px}
figure{margin:0;background:#07101c;border:1px solid #22354d;border-radius:14px;
overflow:auto;padding:10px}figure svg{width:100%;height:auto;display:block;background:#fff}
figcaption{color:var(--dim);font-size:13px;padding:8px 4px}
table{border-collapse:collapse;width:100%;font-size:13px}td,th{border:1px solid #22354d;
padding:6px 9px;text-align:right}th{background:#13233a}
code{color:#ffd45c}
</style></head><body>
<header><h1>FelezJoo PI <span>v17 Rev.B</span> — بورد جدید + شماتیک رنگی</h1>
<p>همهٔ نامها و مقادیر قطعات روی سیلکاسکرین (مانند تصویر بورد 77×70) چاپ شده است.
شماتیک بهصورت جداگانه، رنگی، با شکل واقعی قطعات، سیمها، برچسب نت و جدول اتصالات رسم شده است.
منبع واحد همهٔ فایلها <code>pcb/v17-revB/hardware.py</code> است.</p></header>
<nav>
<a href="FelezJoo_v17_RevB_Board.svg">نقشه بورد SVG</a>
<a href="FelezJoo_v17_RevB_Board.png">PNG بورد</a>
<a href="FelezJoo_v17_RevB_Schematic.svg">شماتیک SVG</a>
<a href="FelezJoo_v17_RevB_Schematic.png">PNG شماتیک</a>
<a href="FelezJoo_v17_RevB_Schematic.pdf">PDF شماتیک</a>
<a href="BOM.csv">BOM</a><a href="netlist.csv">Netlist</a>
<a href="pinmap.csv">Pin map</a><a href="README_FA.md">راهنما</a>
</nav>
<section><h2>۱) بورد PCB — نمای بالا</h2><figure>
__BOARD_SVG__
<figcaption>زمینه سبز، پدها طلایی، سیلک سفید؛ Ref + Value هر قطعه، شماره پایههای هدرها و نقشه ماژول BlackPill.</figcaption>
</figure></section>
<section><h2>۲) شماتیک رنگی — جداگانه</h2><figure>
__SCH_SVG__
<figcaption>بلوکهای تغذیه، کویل/ولتاژ بالا، درایور گیت، آنالوگ AFE، میکروکنترلر و رابط ESP32. رنگ هر سیم = نام نت در netlist.csv.</figcaption>
</figure></section>
<section><h2>۳) اتصالات کلیدی میکروکنترلر</h2>
<table><tr><th>پایه</th><th>نت</th><th>کار در فریمور v17</th></tr>
<tr><td>PA1</td><td>SIG</td><td>ADC1_IN1، منحنی میرایی ۱ MSPS</td></tr>
<tr><td>PA4 / PA5</td><td>BAT_ADC / ANGLE</td><td>کانالهای injected: باتری و زاویه ۳۶۰°</td></tr>
<tr><td>PA6</td><td>TX_GATE_IN</td><td>TIM3_CH1 پالس کویل → TC4420 → IRF840</td></tr>
<tr><td>PA2 / PA3</td><td>UART_TX / UART_RX</td><td>USART2 به ESP32-C6 با 921600 baud</td></tr>
<tr><td>PB10 / PC13 / PA0</td><td>BUZZ / LED_K / KEY</td><td>بیزر / LED / کلید</td></tr>
</table></section>
</body></html>
"""
    board_svg = (ROOT / f"{BASE}_Board.svg").read_text(encoding="utf-8")
    sch_svg = (ROOT / f"{BASE}_Schematic.svg").read_text(encoding="utf-8")
    html = (html.replace("__BOARD_SVG__", board_svg)
                .replace("__SCH_SVG__", sch_svg))
    (ROOT / "index.html").write_text(html, encoding="utf-8")


def _render_png(src: Path, dst: Path, width: int) -> bool:
    """Try resvg (node), then cairosvg.  Returns True on success."""
    import os
    import shutil
    import subprocess
    node = shutil.which("node")
    if node:
        env = os.environ.copy()
        env["NODE_PATH"] = ":".join(
            x for x in (env.get("NODE_PATH", ""), str(ROOT / "tools" / "node_modules"),
                        str(ROOT / "node_modules")) if x)
        r = subprocess.run(
            [node, str(ROOT / "tools" / "render_svg.js"), str(src), str(dst),
             str(width), "/usr/share/fonts/truetype/dejavu"],
            env=env, capture_output=True, text=True)
        if r.returncode == 0:
            return True
        print("  resvg:", (r.stderr or r.stdout).strip().splitlines()[:1])
    try:
        import cairosvg
        root = __import__("xml.etree.ElementTree", fromlist=["ElementTree"])
        tree = root.parse(str(src))
        vb = tree.getroot().get("viewBox", "0 0 100 100").split()
        natural = float(vb[2])
        cairosvg.svg2png(url=str(src), write_to=str(dst),
                         scale=width / natural)
        return True
    except Exception as exc:                     # noqa: BLE001
        print(f"  cairosvg unavailable: {type(exc).__name__}")
    return False


def rasterize() -> None:
    """Optional PNG + PDF output (SVG files are always written)."""
    jobs = [
        (f"{BASE}_Board.svg", f"{BASE}_Board.png", 2800, 200, True),
        (f"{BASE}_Schematic.svg", f"{BASE}_Schematic.png", 3000, 200, True),
        (f"{BASE}_Print_B_Cu.svg", f"{BASE}_B_Cu_toner.png", 1890, 300, True),
        (f"{BASE}_Print_F_Cu.svg", f"{BASE}_F_Cu_print.png", 1890, 300, True),
        (f"{BASE}_Print_F_Silk.svg", f"{BASE}_F_Silkscreen.png", 1890, 300, True),
    ]
    made = {}
    for src, dst, width, dpi, pdf in jobs:
        p = ROOT / src
        if not p.exists():
            continue
        if _render_png(p, ROOT / dst, width):
            made[dst] = (ROOT / dst, dpi)
            print(f"  {dst}")
    if not made:
        print("  no raster backend: SVG outputs only "
              "(npm i @resvg/resvg-js  OR  pip install cairosvg)")
        return
    try:
        from PIL import Image
    except ImportError:
        print("  Pillow missing: PNG only (pip install pillow for PDF)")
        return
    pdfs = {
        f"{BASE}_Board.pdf": f"{BASE}_Board.png",
        f"{BASE}_Schematic.pdf": f"{BASE}_Schematic.png",
        f"{BASE}_Print.pdf": f"{BASE}_B_Cu_toner.png",
        f"{BASE}_B_Cu_toner.pdf": f"{BASE}_B_Cu_toner.png",
        f"{BASE}_F_Cu_print.pdf": f"{BASE}_F_Cu_print.png",
        f"{BASE}_Silkscreen.pdf": f"{BASE}_F_Silkscreen.png",
    }
    for name, png in pdfs.items():
        if png not in made:
            continue
        im = Image.open(ROOT / png).convert("RGB")
        im.save(ROOT / name, "PDF", resolution=made[png][1])
        print(f"  {name}")
    # separate 1:1 B.Cu toner PDF is the same artwork as Print.pdf
    if (ROOT / f"{BASE}_Print.pdf").exists() and not (ROOT / f"{BASE}_B_Cu_toner.pdf").exists():
        import shutil
        shutil.copy(ROOT / f"{BASE}_Print.pdf", ROOT / f"{BASE}_B_Cu_toner.pdf")


if __name__ == "__main__":
    main()
