#!/usr/bin/env python3
"""Tiny SVG writer shared by the PCB artwork and the coloured schematic."""
from __future__ import annotations

from html import escape
from pathlib import Path


class SVG:
    def __init__(self, w: float, h: float, mm: bool = False, bg: str | None = None):
        self.w, self.h, self.mm = w, h, mm
        self.e: list[str] = []
        unit = "mm" if mm else ""
        self.e.append(
            f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}{unit}" '
            f'height="{h}{unit}" viewBox="0 0 {w} {h}">')
        if bg:
            self.e.append(f'<rect x="0" y="0" width="{w}" height="{h}" fill="{bg}"/>')

    # ---- primitives -------------------------------------------------------
    def rect(self, x, y, w, h, fill="none", stroke="none", sw=0.2, rx=0,
             opacity=None, extra=""):
        o = f' opacity="{opacity}"' if opacity is not None else ""
        self.e.append(f'<rect x="{x:.3f}" y="{y:.3f}" width="{w:.3f}" '
                      f'height="{h:.3f}" rx="{rx:.3f}" fill="{fill}" '
                      f'stroke="{stroke}" stroke-width="{sw:.3f}"{o} {extra}/>')

    def circle(self, cx, cy, r, fill="none", stroke="none", sw=0.2,
               opacity=None, extra=""):
        o = f' opacity="{opacity}"' if opacity is not None else ""
        self.e.append(f'<circle cx="{cx:.3f}" cy="{cy:.3f}" r="{r:.3f}" '
                      f'fill="{fill}" stroke="{stroke}" stroke-width="{sw:.3f}"'
                      f'{o} {extra}/>')

    def line(self, x1, y1, x2, y2, stroke="#000", sw=0.2, opacity=None,
             dash=None, cap="round", extra=""):
        o = f' opacity="{opacity}"' if opacity is not None else ""
        d = f' stroke-dasharray="{dash}"' if dash else ""
        self.e.append(f'<line x1="{x1:.3f}" y1="{y1:.3f}" x2="{x2:.3f}" '
                      f'y2="{y2:.3f}" stroke="{stroke}" stroke-width="{sw:.3f}" '
                      f'stroke-linecap="{cap}"{d}{o} {extra}/>')

    def poly(self, pts, stroke="#000", sw=0.2, fill="none", opacity=None,
             extra="", close=False):
        d = " ".join(f"{x:.3f},{y:.3f}" for x, y in pts)
        tag = "polygon" if close else "polyline"
        o = f' opacity="{opacity}"' if opacity is not None else ""
        self.e.append(f'<{tag} points="{d}" fill="{fill}" stroke="{stroke}" '
                      f'stroke-width="{sw:.3f}" stroke-linejoin="round" '
                      f'stroke-linecap="round"{o} {extra}/>')

    def path(self, d, fill="none", stroke="#000", sw=0.2, opacity=None, extra=""):
        o = f' opacity="{opacity}"' if opacity is not None else ""
        self.e.append(f'<path d="{d}" fill="{fill}" stroke="{stroke}" '
                      f'stroke-width="{sw:.3f}" stroke-linejoin="round" '
                      f'stroke-linecap="round"{o} {extra}/>')

    def text(self, x, y, s, size=2.0, fill="#fff", anchor="start", bold=False,
             font="DejaVu Sans, Arial, sans-serif", rotate=None, opacity=None,
             extra=""):
        s = escape(str(s))
        tr = f' transform="rotate({rotate} {x:.3f} {y:.3f})"' if rotate else ""
        o = f' opacity="{opacity}"' if opacity is not None else ""
        fw = ' font-weight="bold"' if bold else ""
        mono = "DejaVu Sans Mono, monospace" if font == "mono" else font
        self.e.append(f'<text x="{x:.3f}" y="{y:.3f}" fill="{fill}" '
                      f'font-family="{mono}" font-size="{size:.3f}" '
                      f'text-anchor="{anchor}"{fw}{o}{tr} {extra}>{s}</text>')

    def raw(self, s: str):
        self.e.append(s)

    def save(self, path: Path | str) -> Path:
        p = Path(path)
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text("\n".join(self.e) + "\n</svg>\n", encoding="utf-8")
        return p
