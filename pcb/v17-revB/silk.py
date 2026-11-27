#!/usr/bin/env python3
"""Front silkscreen artwork, shared by the SVG board view, Gerber and KiCad.

Every component shows BOTH its reference designator and its value, in the
style of the original FelezJoo PI 77x70 board the user supplied.
"""
from __future__ import annotations

from hardware import BOARD_H, BOARD_W, PROJECT, REV, Comp

WHITE = "#f2f6f0"
SILK_W = 0.18


def _body_box(c: Comp):
    kind = c.body[0]
    if kind == "circle":
        r = c.body[1]
        return c.x - r, c.y - r, c.x + r, c.y + r
    if kind == "dip8":
        return c.x - 5.1, c.y - 5.7, c.x + 5.1, c.y + 5.7
    if kind == "to220":
        return c.x - 6.0, c.y - 6.0, c.x + 6.0, c.y + 0.8
    if kind == "to92":
        return c.x - 3.5, c.y - 4.4, c.x + 3.5, c.y + 0.6
    if kind == "term":
        return c.x - 5.1, c.y - 3.5, c.x + 5.1, c.y + 3.5
    if kind == "jumper":
        return c.x - 2.7, c.y - 2.5, c.x + 2.7, c.y + 2.5
    if kind == "hdr":
        w, h = c.body[1], c.body[2]
        return c.x - w / 2, c.y - h / 2, c.x + w / 2, c.y + h / 2
    w, h = c.body[1], c.body[2]
    return c.x - w / 2, c.y - h / 2, c.x + w / 2, c.y + h / 2


def component_silk(artist, c: Comp) -> None:
    kind = c.body[0]
    x0, y0, x1, y1 = _body_box(c)
    big = kind == "circle" and c.body[1] >= 7.0

    # ---- outline ---------------------------------------------------------
    if kind == "circle":
        artist.circle(c.x, c.y, c.body[1], fill="none", stroke=WHITE, sw=SILK_W)
        if big:
            artist.circle(c.x, c.y, c.body[1] - 0.9, fill="none",
                          stroke=WHITE, sw=0.1, opacity=0.75)
    elif kind == "to92":
        artist.rect(x0, y0, x1 - x0, y1 - y0, fill="none",
                    stroke=WHITE, sw=SILK_W, rx=1.6)
    elif kind == "to220":
        artist.rect(x0, y0, x1 - x0, y1 - y0, fill="none",
                    stroke=WHITE, sw=SILK_W, rx=0.3)
        artist.line(x0 + 1.2, y0 + 1.4, x1 - 1.2, y0 + 1.4,
                    stroke=WHITE, sw=0.12)
    elif kind == "dip8":
        artist.rect(x0, y0, x1 - x0, y1 - y0, fill="none",
                    stroke=WHITE, sw=SILK_W, rx=0.2)
        # notch + pin-1 dot
        artist.circle(c.x, y0, 1.1, fill="none", stroke=WHITE, sw=0.13)
        artist.circle(x0 + 1.5, y0 + 1.5, 0.55, fill=WHITE, stroke="none", sw=0)
    elif kind == "cap":
        # two plates + leads (the reference board draws capacitors this way)
        artist.line(x0, c.y, c.x - 0.7, c.y, stroke=WHITE, sw=0.12)
        artist.line(c.x + 0.7, c.y, x1, c.y, stroke=WHITE, sw=0.12)
        artist.line(c.x - 0.7, c.y - 1.5, c.x - 0.7, c.y + 1.5,
                    stroke=WHITE, sw=0.2)
        artist.line(c.x + 0.7, c.y - 1.5, c.x + 0.7, c.y + 1.5,
                    stroke=WHITE, sw=0.2)
    elif kind == "diode":
        artist.rect(x0, y0, x1 - x0, y1 - y0, fill="none",
                    stroke=WHITE, sw=SILK_W, rx=0.2)
        artist.line(x1 - 1.0, y0, x1 - 1.0, y1, stroke=WHITE, sw=0.22)
        artist.text(x1 + 0.5, c.y - 1.2, "K", size=1.1, fill=WHITE, font="mono")
    elif kind == "hdr":
        artist.rect(x0, y0, x1 - x0, y1 - y0, fill="none",
                    stroke=WHITE, sw=0.13, rx=0.2)
    else:
        artist.rect(x0, y0, x1 - x0, y1 - y0, fill="none",
                    stroke=WHITE, sw=SILK_W, rx=0.2)

    # ---- polarity / pin 1 -------------------------------------------------
    if c.polar and kind not in ("diode",):
        p1 = c.pads[0]
        artist.text(p1.x - 1.0, p1.y - 1.6, "+", size=1.6,
                    fill=WHITE, bold=True)
    if kind == "term":
        for p in c.pads:
            artist.text(p.x, p.y + 2.4, p.name if len(p.name) <= 4 else p.num,
                        size=1.15, fill=WHITE, anchor="middle", font="mono")

    # ---- DIP pin numbers --------------------------------------------------
    if kind == "dip8":
        for i, p in enumerate(c.pads[:4]):
            artist.text(x0 - 0.5, p.y + 0.4, p.num, size=1.0,
                        fill=WHITE, anchor="end", font="mono")
        for i, p in enumerate(c.pads[4:]):
            artist.text(x1 + 0.5, p.y + 0.4, p.num, size=1.0,
                        fill=WHITE, anchor="start", font="mono")
        artist.text(c.x, c.y - 0.2, c.ref, size=2.0, fill=WHITE,
                    anchor="middle", bold=True)
        artist.text(c.x, c.y + 2.1, c.value, size=1.35, fill=WHITE,
                    anchor="middle", font="mono")
        return

    # ---- long headers: pin names INSIDE the module outline ---------------
    # Outside the 20-pin rows the router's vias and neighbouring part labels
    # made the strip unreadable, so the names live in the clear 17 mm module
    # corridor; captions are pushed to the top/bottom margins instead.
    if kind == "hdr" and c.body[2] > 12:
        right = c.ref == "J4"
        for p in c.pads:
            lx = c.x - 1.2 if right else c.x + 1.2
            artist.text(lx, p.y + 0.35, p.name, size=0.85, fill=WHITE,
                        anchor="end" if right else "start", font="mono")
        artist.text(c.x + (2.0 if right else -2.0), y0 - 1.0, c.ref,
                    size=1.5, fill=WHITE, bold=True,
                    anchor="start" if right else "end")
        artist.text(c.x + (2.0 if right else -2.0), y0 + 0.35, c.value,
                    size=0.95, fill=WHITE, font="mono",
                    anchor="start" if right else "end")
        return

    # ---- big electrolytics: value INSIDE the circle (like the reference) ---
    if big:
        artist.text(c.x, c.y - 1.5, c.value, size=2.1, fill=WHITE,
                    anchor="middle", bold=True)
        artist.text(c.x, c.y + 3.2, c.ref, size=2.3, fill=WHITE,
                    anchor="middle", bold=True)
        return

    # ---- ordinary part: ref above, value below ----------------------------
    bb = c.bbox
    artist.text(c.x, bb[1] + 1.35, c.ref, size=1.35, fill=WHITE,
                anchor="middle", bold=True, font="mono")
    artist.text(c.x, bb[3] - 0.25, c.value, size=1.1, fill=WHITE,
                anchor="middle", font="mono")
    for i, line in enumerate(c.silk_extra):
        artist.text(c.x, bb[3] + 1.3 + i * 1.5, line, size=1.0,
                    fill=WHITE, anchor="middle", font="mono")


def render_components(artist, comps: list[Comp]) -> None:
    for c in comps:
        component_silk(artist, c)


def render_legend(artist, comps: list[Comp]) -> None:
    """Title, board notes, connector call-outs and a printed scale ruler."""
    artist.text(4.0, 4.6, "FelezJoo PI", size=4.4, fill=WHITE, bold=True)
    artist.text(40.0, 4.6, f"v17 {REV}", size=2.7, fill=WHITE, bold=True)
    artist.text(59.0, 4.6, f"{BOARD_W:.0f}X{BOARD_H:.0f} mm", size=2.2,
                fill=WHITE, font="mono")
    artist.text(BOARD_W - 3.0, 4.3, "2-LAYER THT / MIN TRACK 0.6mm", size=1.7,
                fill=WHITE, anchor="end", font="mono")

    # module body: strictly BETWEEN the two 20-pin rows so the pin-name
    # strips to the left (J5) and right (J4) stay readable
    artist.rect(48.0, 7.8, 17.0, 52.3, fill="none", stroke=WHITE,
                sw=0.20, rx=1.0)
    artist.text(56.5, 8.0, "USB-C", size=1.1, fill=WHITE,
                anchor="middle", font="mono")
    artist.text(56.5, 62.8, "J4-J5 : 2x20 / 2.54 mm", size=1.1,
                fill=WHITE, anchor="middle", font="mono")
    artist.text(110.0, 7.0, "POWER BANK", size=1.4, fill=WHITE,
                bold=True, font="mono")

    # bottom notes
    artist.text(3.0, 96.4, "COIL: 1R8 MAX / 350-400uH   |   BAT: 12-18V (24V MAX 4A)",
                size=1.35, fill=WHITE, font="mono")
    artist.text(3.0, 98.4, "ALL REFS + VALUES ON SILK  /  J4-J5 = BLACKPILL  /  J6 = ESP32-C6-LCD-1.47",
                size=1.15, fill=WHITE, font="mono")

    # 20 mm ruler
    x0, x1, y = BOARD_W - 26.0, BOARD_W - 6.0, 95.0
    artist.line(x0, y, x1, y, stroke=WHITE, sw=0.2)
    for i in range(5):
        xx = x0 + i * 5.0
        artist.line(xx, y, xx, y - (1.5 if i % 2 == 0 else 0.9),
                    stroke=WHITE, sw=0.18)
    artist.text((x0 + x1) / 2, y + 2.4, "20 mm", size=1.4,
                fill=WHITE, anchor="middle", font="mono")


def render(artist, comps: list[Comp], legend: bool = True) -> None:
    render_components(artist, comps)
    if legend:
        render_legend(artist, comps)
