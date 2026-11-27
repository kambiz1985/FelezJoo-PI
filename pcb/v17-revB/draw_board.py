#!/usr/bin/env python3
"""Green top-view PCB artwork (reference-style silkscreen) + 1:1 print sheets."""
from __future__ import annotations

from pathlib import Path

import canvas
import silk
from hardware import BOARD_H, BOARD_W, Comp

GREEN = "#0b6239"
GREEN_DARK = "#084a2d"
GREEN_TRACK_F = "#1e8a55"
GREEN_TRACK_B = "#0c5033"
GOLD = "#f5a623"
GOLD_LIGHT = "#ffd166"
PAD_RING = "#f4f1df"
HOLE = "#052217"

PX = 10.0        # SVG pixels per millimetre for the screen rendering


def _scaled_svg() -> canvas.SVG:
    s = canvas.SVG(BOARD_W * PX, BOARD_H * PX, bg="#06131a")
    s.raw(f'<g transform="scale({PX})">')
    return s


def _pads(artist, comps, r=None, ink=None, holes=True):
    """Pads, drills and vias.  `ink` = colour override for print sheets."""
    ring = ink or PAD_RING
    gold = ink or GOLD
    hole = "#ffffff" if ink else HOLE
    for c in comps:
        for p in c.pads:
            if p.shape == "rect":
                w, h = p.rect
                artist.rect(p.x - w / 2, p.y - h / 2, w, h,
                            fill=gold, stroke=ring, sw=0.10)
            else:
                artist.circle(p.x, p.y, p.dia / 2, fill=gold,
                              stroke=ring, sw=0.10)
            if holes:
                artist.circle(p.x, p.y, p.drill / 2, fill=hole,
                              stroke="none", sw=0)
    if r:
        for vx, vy, nid in r.vias:
            artist.circle(vx, vy, 0.90, fill=gold, stroke=ring, sw=0.09)
            if holes:
                artist.circle(vx, vy, 0.45, fill=hole, stroke="none", sw=0)


def _copper(artist, r, ink=None, plane=True, layers=(0, 1)):
    f = ink or GREEN_TRACK_F
    b = ink or GREEN_TRACK_B
    if plane and 1 in layers:
        for x1, y1, x2, y2 in r.plane:
            artist.line(x1, y1, x2, y2, stroke=ink or GREEN_TRACK_B,
                        sw=0.90, opacity=None if ink else 0.55)
    for nid, segs in r.routes.items():
        for x1, y1, x2, y2, lay, w in segs:
            if lay not in layers:
                continue
            artist.line(x1, y1, x2, y2, stroke=f if lay == 0 else b,
                        sw=w, opacity=None if ink else (0.92 if lay == 0 else 0.8))
    if 0 in layers:
        for x1, y1, x2, y2, lay, w, nid in r.stubs:
            artist.line(x1, y1, x2, y2, stroke=f, sw=w,
                        opacity=None if ink else 0.92)


def render(comps: list[Comp], r, out: Path) -> Path:
    s = _scaled_svg()
    # board substrate
    s.rect(0, 0, BOARD_W, BOARD_H, fill=GREEN, stroke="#cfe6d8", sw=0.25, rx=1.2)
    s.rect(0.4, 0.4, BOARD_W - 0.8, BOARD_H - 0.8, fill="none",
           stroke="#ffffff", sw=0.08, rx=1.0, opacity=0.35)
    _copper(s, r)
    _pads(s, comps, r)
    silk.render(s, comps, legend=True)
    s.raw("</g>")
    return s.save(out)


# ---------------------------------------------------------------------------
# 1:1 print sheets (A4-friendly, mm units)
# ---------------------------------------------------------------------------
class InkProxy:
    """Force every silk stroke/text to printer black."""
    def __init__(self, inner, ink="#000000"):
        self.inner, self.ink = inner, ink

    def _fix(self, kw):
        kw = dict(kw)
        fill = kw.get("fill")
        kw["fill"] = "none" if fill in (None, "none") else self.ink
        kw["stroke"] = self.ink
        return kw

    def rect(self, *a, **kw):
        return self.inner.rect(*a, **self._fix(kw))

    def circle(self, *a, **kw):
        return self.inner.circle(*a, **self._fix(kw))

    def line(self, *a, **kw):
        kw = dict(kw)
        kw["stroke"] = self.ink
        return self.inner.line(*a, **kw)

    def poly(self, *a, **kw):
        kw = dict(kw)
        kw["stroke"] = self.ink
        kw["fill"] = "none"
        return self.inner.poly(*a, **kw)

    def text(self, *a, **kw):
        kw = dict(kw)
        kw["fill"] = self.ink
        return self.inner.text(*a, **kw)


def _sheet(title: str, subtitle: str, mirror: bool = False) -> canvas.SVG:
    s = canvas.SVG(BOARD_W + 20.0, BOARD_H + 30.0, mm=True, bg="#ffffff")
    if mirror:
        s.raw(f'<g transform="translate({BOARD_W + 10.0},10) scale(-1,1)">')
    else:
        s.raw('<g transform="translate(10,10)">')
    return s


def _sheet_footer(s: canvas.SVG, title: str, subtitle: str, mirror: bool):
    s.text(10.0, BOARD_H + 18.0, title, size=2.6, fill="#111111", bold=True,
           font="mono")
    s.text(10.0, BOARD_H + 21.5, subtitle, size=1.6, fill="#333333",
           font="mono")
    # 20 mm scale
    x0, x1, y = 10.0 + BOARD_W - 26.0, 10.0 + BOARD_W - 6.0, BOARD_H + 17.0
    s.line(x0, y, x1, y, stroke="#111", sw=0.2)
    for i in range(5):
        xx = x0 + i * 5.0
        s.line(xx, y, xx, y - (1.5 if i % 2 == 0 else 0.9),
               stroke="#111", sw=0.18)
    s.text((x0 + x1) / 2, y + 2.2, "20 mm", size=1.5, fill="#111",
           anchor="middle", font="mono")


def render_print_sheets(comps: list[Comp], r, prefix: Path) -> None:
    # --- B.Cu mirrored iron-on sheet -------------------------------------
    s = _sheet("", "", mirror=True)
    s.rect(0, 0, BOARD_W, BOARD_H, fill="none", stroke="#000", sw=0.15)
    _copper(s, r, ink="#000000", plane=True, layers=(1,))
    _pads(s, comps, r, ink="#000000", holes=True)
    s.raw("</g>")
    _sheet_footer(s, "B.Cu  /  MIRRORED  /  PRINT AT 100%",
                  "FelezJoo PI v17 Rev.B - toner transfer, bottom copper", True)
    s.save(f"{prefix}_B_Cu.svg")

    # --- F.Cu normal sheet ------------------------------------------------
    s = _sheet("", "")
    s.rect(0, 0, BOARD_W, BOARD_H, fill="none", stroke="#000", sw=0.15)
    _copper(s, r, ink="#000000", plane=False, layers=(0,))
    _pads(s, comps, r, ink="#000000", holes=True)
    s.raw("</g>")
    _sheet_footer(s, "F.Cu  /  TOP COPPER  /  PRINT AT 100%",
                  "Second layer - or use wire jumpers instead", False)
    s.save(f"{prefix}_F_Cu.svg")

    # --- F.Silkscreen sheet ----------------------------------------------
    s = _sheet("", "")
    s.rect(0, 0, BOARD_W, BOARD_H, fill="none", stroke="#000", sw=0.15)
    pr = InkProxy(s)
    silk.render_components(pr, comps)
    silk.render_legend(pr, comps)
    s.raw("</g>")
    _sheet_footer(s, "F.Silkscreen  /  COMPONENT NAMES + VALUES",
                  "Every reference designator and value, top side", False)
    s.save(f"{prefix}_F_Silk.svg")
