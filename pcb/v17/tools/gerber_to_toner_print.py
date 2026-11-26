#!/usr/bin/env python3
"""gerber_to_toner_print.py — turn the v17 Gerber set into printables.

Outputs (all in docs/print/):
  * FelezJoo_v17_B_Cu_toner.pdf   — B.Cu, **mirrored**, exact 1:1 mm scale,
                                    toner-black traces on white paper.
                                    This is the sheet you iron onto copper.
  * FelezJoo_v17_F_Cu_toner.pdf   — F.Cu, normal orientation (top layer).
  * FelezJoo_v17_F_Silkscreen.pdf — component names for the top side.
  * FelezJoo_v17_B_Cu_toner.png   — 600 dpi preview of the same sheet.
  * FelezJoo_v17_placement_print.pdf — assembly map: names + drills.

The Gerber files are plain RS-274X with only straight draws (D01), flashes
(D03) and circular apertures — no regions, no arcs, no polarity changes —
so this reader stays small and predictable.

Usage: python3 pcb/v17/tools/gerber_to_toner_print.py [outdir]
"""
from __future__ import annotations

import re
import sys
import zlib
from pathlib import Path

HERE = Path(__file__).resolve()
PCB = HERE.parents[1]                      # pcb/v17
GERBER = PCB / "gerber"
DRILL = GERBER / "FelezJoo_v17-PTH.drl"

MM = 72.0 / 25.4                           # points per millimetre
PAGE_W, PAGE_H = 210 * MM, 297 * MM        # A4 portrait


# ---------------------------------------------------------------------------
# Gerber reader (RS-274X subset used by generate_pcb.py)
# ---------------------------------------------------------------------------
class Gerber:
    def __init__(self, path: Path):
        self.path = path
        self.apertures: dict[int, float] = {}
        self.lines: list[tuple[float, float, float, float, float]] = []   # x0,y0,x1,y1,dia_mm
        self.flashes: list[tuple[float, float, float]] = []               # x,y,dia_mm
        self._parse()

    def _parse(self):
        text = self.path.read_text()
        # strip the %...% extended commands but remember the apertures
        for m in re.finditer(r"%ADD(\d+)C,([\d.]+)\*%", text):
            self.apertures[int(m.group(1))] = float(m.group(2))
        scale = 1e-6 if "%MOMM*%" in text else 1e-6 * 25.4   # 4.6 format = 1e-6 units
        cur_ap = None
        x = y = 0.0
        for raw in text.split("\n"):
            line = raw.strip()
            if not line or line.startswith("G04") or line.startswith("%"):
                continue
            for m in re.finditer(r"D(\d+)\*", line):
                d = int(m.group(1))
                if d >= 10:
                    cur_ap = self.apertures.get(d)
            cmd = re.match(r"^(?:D(\d+)\*)?(?:X(-?\d+))?(?:Y(-?\d+))?(?:D0?([123]))?\*$", line)
            if not cmd:
                continue
            gd, gx, gy, gop = cmd.groups()
            if gd and int(gd) >= 10:
                cur_ap = self.apertures.get(int(gd))
                continue
            nx = int(gx) * scale if gx is not None else x
            ny = int(gy) * scale if gy is not None else y
            op = int(gop) if gop else None
            if op == 1:                     # draw
                if cur_ap:
                    self.lines.append((x, y, nx, ny, cur_ap))
            elif op == 3:                   # flash
                if cur_ap:
                    self.flashes.append((nx, ny, cur_ap))
            x, y = nx, ny

    @property
    def bbox(self):
        xs, ys = [], []
        for x0, y0, x1, y1, d in self.lines:
            xs += [x0 - d / 2, x1 + d / 2]
            ys += [y0 - d / 2, y1 + d / 2]
        for x, y, d in self.flashes:
            xs += [x - d / 2, x + d / 2]
            ys += [y - d / 2, y + d / 2]
        return min(xs), min(ys), max(xs), max(ys)


def read_drills(path: Path):
    out = []
    tools, cur = {}, None
    for raw in path.read_text().split("\n"):
        s = raw.strip()
        m = re.match(r"^T(\d+)C([\d.]+)$", s)
        if m:
            tools[int(m.group(1))] = float(m.group(2))
            continue
        m = re.match(r"^T(\d+)$", s)
        if m:
            cur = tools.get(int(m.group(1)))
            continue
        m = re.match(r"^X([\d.]+)Y([\d.]+)$", s)
        if m and cur:
            out.append((float(m.group(1)), float(m.group(2)), cur))
    return out


# ---------------------------------------------------------------------------
# PDF canvas — black shapes only, exactly sized
# ---------------------------------------------------------------------------
class Sheet:
    def __init__(self, w=PAGE_W, h=PAGE_H):
        self.w, self.h = w, h
        self.ops: list[str] = []

    # transform mm board coords -> page points, with optional mirroring
    def set_transform(self, ox_mm, oy_mm, mirror_x=False, x_span_mm=0.0):
        # When mirrored, page_x = ox - x ; add x_span so the board still sits
        # on the page instead of running off to the left.
        if mirror_x:
            ox_mm += x_span_mm
        sx = -MM if mirror_x else MM
        self.ops.append("q")
        self.ops.append(f"{sx:.6f} 0 0 {MM:.6f} {ox_mm*MM:.4f} {oy_mm*MM:.4f} cm")
        # shapes are emitted in mm inside this space

    def end_art(self):
        self.ops.append("Q")

    def hole(self, cx, cy, dia):
        """White disc = drill hole (drawn with the same transform)."""
        r = dia / 2
        k = 0.5523 * r
        self.ops.append(
            f"1 1 1 rg {cx+r:.4f} {cy:.4f} m "
            f"{cx+r:.4f} {cy+k:.4f} {cx+k:.4f} {cy+r:.4f} {cx:.4f} {cy+r:.4f} c "
            f"{cx-k:.4f} {cy+r:.4f} {cx-r:.4f} {cy+k:.4f} {cx-r:.4f} {cy:.4f} c "
            f"{cx-r:.4f} {cy-k:.4f} {cx-k:.4f} {cy-r:.4f} {cx:.4f} {cy-r:.4f} c "
            f"{cx+k:.4f} {cy-r:.4f} {cx+r:.4f} {cy-k:.4f} {cx+r:.4f} {cy:.4f} c h f"
        )

    def disc(self, cx, cy, dia, colour="0 0 0"):
        r = dia / 2
        k = 0.5523 * r
        self.ops.append(
            f"{colour} rg {cx+r:.4f} {cy:.4f} m "
            f"{cx+r:.4f} {cy+k:.4f} {cx+k:.4f} {cy+r:.4f} {cx:.4f} {cy+r:.4f} c "
            f"{cx-k:.4f} {cy+r:.4f} {cx-r:.4f} {cy+k:.4f} {cx-r:.4f} {cy:.4f} c "
            f"{cx-r:.4f} {cy-k:.4f} {cx-k:.4f} {cy-r:.4f} {cx:.4f} {cy-r:.4f} c "
            f"{cx+k:.4f} {cy-r:.4f} {cx+r:.4f} {cy-k:.4f} {cx+r:.4f} {cy:.4f} c h f"
        )

    def trace(self, x0, y0, x1, y1, dia, colour="0 0 0"):
        """A stroked segment: a filled quad + two end caps (avoids line caps)."""
        dx, dy = x1 - x0, y1 - y0
        ln = (dx * dx + dy * dy) ** 0.5
        if ln < 1e-9:
            self.disc(x0, y0, dia, colour)
            return
        nx, ny = -dy / ln * dia / 2, dx / ln * dia / 2
        self.ops.append(
            f"{colour} rg {x0+nx:.4f} {y0+ny:.4f} m "
            f"{x1+nx:.4f} {y1+ny:.4f} l {x1-nx:.4f} {y1-ny:.4f} l "
            f"{x0-nx:.4f} {y0-ny:.4f} l h f"
        )
        self.disc(x0, y0, dia, colour)
        self.disc(x1, y1, dia, colour)

    def text_mm(self, x, y, s, size_mm=1.8, colour="0 0 0", anchor="start"):
        # Helvetica is a standard 14 font: no embedding needed
        esc = s.replace("\\", "\\\\").replace("(", "\\(").replace(")", "\\)")
        self.ops.append(f"q {colour} rg BT /F1 {size_mm*MM:.3f} Tf "
                        f"{x*MM:.3f} {y*MM:.3f} Td ({esc}) Tj ET Q")

    def text_pt(self, x, y, s, size=9, colour="0 0 0", font="F1"):
        esc = s.replace("\\", "\\\\").replace("(", "\\(").replace(")", "\\)")
        self.ops.append(f"q {colour} rg BT /{font} {size:.2f} Tf "
                        f"{x:.2f} {y:.2f} Td ({esc}) Tj ET Q")

    def rect_pt(self, x, y, w, h, fill=None, stroke=None, width=0.6, dash=None):
        d = "[%s] 0 d" % " ".join(str(v) for v in dash) if dash else "[] 0 d"
        ops = [f"q {d}"]
        if fill:
            ops.append(f"{fill} rg")
        if stroke:
            ops.append(f"{stroke} RG {width:.2f} w")
        ops.append(f"{x:.2f} {y:.2f} {w:.2f} {h:.2f} re")
        ops.append("B" if (fill and stroke) else ("f" if fill else "S"))
        ops.append("Q")
        self.ops.append(" ".join(ops))

    def save(self, path: Path):
        content = "\n".join(self.ops).encode("latin-1", "replace")
        packed = zlib.compress(content, 9)
        objs = [
            b"<< /Type /Catalog /Pages 2 0 R >>",
            b"",                                          # pages (filled below)
            ("<< /Type /Page /Parent 2 0 R /MediaBox [0 0 %.2f %.2f] "
             "/Resources << /Font << /F1 5 0 R >> >> /Contents 4 0 R >>"
             % (self.w, self.h)).encode(),
            (b"<< /Length %d /Filter /FlateDecode >>\nstream\n" % len(packed))
            + packed + b"\nendstream",
            b"<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica "
            b"/Encoding /WinAnsiEncoding >>",
        ]
        objs[1] = b"<< /Type /Pages /Kids [3 0 R] /Count 1 >>"
        out = bytearray(b"%PDF-1.4\n%\xe2\xe3\xcf\xd3\n")
        offs = [0]
        for i, o in enumerate(objs, 1):
            offs.append(len(out))
            out += f"{i} 0 obj\n".encode() + o + b"\nendobj\n"
        xref = len(out)
        out += f"xref\n0 {len(objs)+1}\n".encode() + b"0000000000 65535 f \n"
        for o in offs[1:]:
            out += f"{o:010d} 00000 n \n".encode()
        out += ("trailer\n<< /Size %d /Root 1 0 R >>\nstartxref\n%d\n%%%%EOF\n"
                % (len(objs) + 1, xref)).encode()
        path.write_bytes(out)


# ---------------------------------------------------------------------------
def board_sheet(layer: Path, mirror: bool, title: str, subtitle: str,
                out: Path, drills=None):
    g = Gerber(layer)
    x0, y0, x1, y1 = g.bbox
    bw, bh = x1 - x0, y1 - y0

    s = Sheet()
    # ---- header / footer furniture (page space) ----
    s.text_pt(28, PAGE_H - 34, "FelezJoo PI v17 | " + title, 13, "0 0 0", "F1")
    s.text_pt(28, PAGE_H - 47, subtitle, 8.5, "0.35 0.35 0.35")
    s.rect_pt(28, PAGE_H - 54, PAGE_W - 56, 0.8, fill="0 0 0")

    # ---- 1:1 board placement, centred ----
    ox = (PAGE_W - bw * MM) / 2 / MM - x0
    oy = (PAGE_H - bh * MM) / 2 / MM - y0 - 6 / MM
    s.set_transform(ox, oy, mirror_x=mirror, x_span_mm=bw)

    for (lx0, ly0, lx1, ly1, d) in g.lines:
        s.trace(lx0, ly0, lx1, ly1, d)
    for (fx, fy, d) in g.flashes:
        s.disc(fx, fy, d)
    if drills:
        for (dx, dy, dd) in drills:
            s.hole(dx, dy, dd)
    s.end_art()

    # ---- scale ruler (page space) ----
    bx = 28
    by = 40
    s.rect_pt(bx, by, 50 * MM, 0.7, fill="0 0 0")
    for i in range(0, 51, 10):
        s.rect_pt(bx + i * MM, by, 0.5, 8, fill="0 0 0")
        s.text_pt(bx + i * MM - 3, by - 9, str(i), 6.5, "0.3 0.3 0.3")
    s.text_pt(bx + 52 * MM, by + 1, "mm   PRINT AT 100% / ACTUAL SIZE", 7.5, "0.2 0.2 0.2")

    note = ("MIRRORED (iron-on face)" if mirror else "TOP VIEW (not mirrored)")
    s.text_pt(28, 26, "Orientation: " + note, 7.5, "0 0 0")
    s.text_pt(28, 17, "Board 100 x 70 mm   two layers   all THT   verify scale before etching",
              7.5, "0.4 0.4 0.4")
    s.text_pt(PAGE_W - 28 - 96, 26, "Set your printer to 100% / Actual size.", 7.5, "0.55 0.2 0.1")
    s.save(out)


def png_preview(layer: Path, mirror: bool, drills, out: Path, dpi=600,
                px_per_mm=None, colour=(0, 0, 0), paper=(255, 255, 255)):
    """Raster preview of the same 1:1 sheet so it can be checked on screen."""
    from PIL import Image, ImageDraw
    g = Gerber(layer)
    x0, y0, x1, y1 = g.bbox
    S = px_per_mm or (dpi / 25.4)
    marg = 8 * S
    bw, bh = (x1 - x0) * S, (y1 - y0) * S
    W, H = int(bw + 2 * marg), int(bh + 2 * marg)
    im = Image.new("RGB", (W, H), paper)
    d = ImageDraw.Draw(im)

    def mx(x):
        return (x - x0) * S + marg if not mirror else (x1 - x) * S + marg

    def my(y):
        return H - ((y - y0) * S + marg)

    for (lx0, ly0, lx1, ly1, dia) in g.lines:
        d.line([(mx(lx0), my(ly0)), (mx(lx1), my(ly1))], fill=colour,
               width=max(1, int(round(dia * S))))
    for (fx, fy, dia) in g.flashes:
        r = dia * S / 2
        d.ellipse([mx(fx) - r, my(fy) - r, mx(fx) + r, my(fy) + r], fill=colour)
    for (dx, dy, dd) in (drills or []):
        r = dd * S / 2
        d.ellipse([mx(dx) - r, my(dy) - r, mx(dx) + r, my(dy) + r], fill=paper,
                  outline=colour, width=max(1, int(S / 12)))
    im.save(out, dpi=(dpi, dpi))


def main():
    outdir = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("docs/print")
    outdir.mkdir(parents=True, exist_ok=True)
    drills = read_drills(DRILL)
    print(f"drills: {len(drills)} holes")

    board_sheet(GERBER / "FelezJoo_v17-B_Cu.gbr", True,
                "B.Cu — iron-on toner sheet",
                "Bottom copper, mirrored for toner transfer. This is the sheet you print and iron.",
                outdir / "FelezJoo_v17_B_Cu_toner.pdf", drills)
    board_sheet(GERBER / "FelezJoo_v17-F_Cu.gbr", False,
                "F.Cu — top copper",
                "Top copper, normal orientation. Only needed if you do the second layer at home.",
                outdir / "FelezJoo_v17_F_Cu_print.pdf", drills)
    board_sheet(GERBER / "FelezJoo_v17-F_Silkscreen.gbr", False,
                "F.Silkscreen — reference names",
                "Component outlines and reference designators for the top side.",
                outdir / "FelezJoo_v17_F_Silkscreen.pdf")

    png_preview(GERBER / "FelezJoo_v17-B_Cu.gbr", True, drills,
                outdir / "FelezJoo_v17_B_Cu_toner.png")
    png_preview(GERBER / "FelezJoo_v17-F_Silkscreen.gbr", False, drills,
                outdir / "FelezJoo_v17_F_Silkscreen.png")
    print("wrote", outdir)


if __name__ == "__main__":
    main()
