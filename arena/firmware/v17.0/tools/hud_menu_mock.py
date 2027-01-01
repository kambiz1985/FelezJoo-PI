#!/usr/bin/env python3
"""hud_menu_mock.py — design mockups of the v17.3 menu + first screens.

Two kinds of picture:
  * the FIRST screen (docs/hud_first_*.png) is rendered by the real
    firmware renderer (tools/hud_preview.cpp) — what you see is exactly
    what the panel draws;
  * the MENU screens (docs/hud_menu_*.png) are drawn here with the same
    172x320 geometry and palette, because the menu code is still
    data-only (fj_menu.h) and has no renderer yet.

All text is English/ASCII on purpose: the device font is the 5x7
ASCII bitmap in fj_font57.h.  Persian needs a 12-16 px glyph font in
flash (~40-60 KB) — see docs/README_hud_v17_3.md for that trade-off.
"""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

W, H, S = 172, 320, 3

THEME = dict(
    bg="#050A0F", panel="#0B161F", panel2="#10222E", line="#16323F",
    txt="#E8F6FB", dim="#7F9BAB", dimmer="#44606E",
    cyan="#2EE6E6", green="#3EE089", yellow="#FFCF4D", orange="#FF9A3C",
    red="#FF5D5D", blue="#5AA9FF", violet="#B98CFF", white="#FFFFFF",
)

HERE = os.path.dirname(os.path.abspath(__file__))
FONTS = os.path.join(HERE, "fonts")


def font(name, px):
    return ImageFont.truetype(os.path.join(FONTS, name), px * S)


class Canvas:
    """Draws in 172x320 logical pixels, outputs at 3x."""

    def __init__(self):
        self.im = Image.new("RGB", (W * S, H * S), THEME["bg"])
        self.d = ImageDraw.Draw(self.im)

    def rr(self, x, y, w, h, r, fill=None, outline=None, width=1):
        self.d.rounded_rectangle([x * S, y * S, (x + w) * S - 1, (y + h) * S - 1],
                                 radius=r * S, fill=fill, outline=outline, width=width)

    def rect(self, x, y, w, h, fill):
        self.d.rectangle([x * S, y * S, (x + w) * S - 1, (y + h) * S - 1], fill=fill)

    def hline(self, x, y, w, fill):
        self.d.line([x * S, y * S, (x + w) * S - 1, y * S], fill=fill, width=max(1, S // 3))

    def text(self, x, y, s, f, fill, anchor="la"):
        self.d.text((x * S, y * S), s, font=f, fill=fill, anchor=anchor)


def text_w(s, f):
    return f.getlength(s) / S


def header(c, title, sub, t):
    c.rect(0, 0, W, 38, THEME["panel"])
    c.hline(0, 38, W, THEME["line"])
    c.rr(6, 8, 21, 21, 6, THEME["cyan"])
    c.text(10.5, 9.5, "FJ", t["tile"], THEME["bg"])
    # left-aligned brand text, right-aligned breadcrumb
    c.text(32, 2, "FELZJOO PI", t["h1"], THEME["txt"])
    c.text(32, 22, title, t["h2"], THEME["cyan"])
    c.text(166, 22, sub, t["h2"], THEME["dim"], anchor="ra")


def menu_screen(items, sel, title, t):
    c = Canvas()
    header(c, title, "%d/%d" % (sel + 1, len(items)), t)

    y0, row_h, gap = 44, 32, 4
    visible = 7
    top = max(0, min(sel - 2, len(items) - visible))

    for n, i in enumerate(range(top, min(len(items), top + visible))):
        icon, label, value, kind = items[i]
        y = y0 + n * (row_h + gap)
        if i == sel:
            c.rr(6, y, W - 12, row_h, 8, THEME["cyan"])
            fg, vg = THEME["bg"], "#0B4A4A"
        else:
            c.rr(6, y, W - 12, row_h, 8, THEME["panel"])
            c.rr(6, y, W - 12, row_h, 8, None, THEME["line"])
            fg, vg = THEME["txt"], THEME["cyan"]
        # accent bar + icon box
        c.rr(11, y + 10, 2, 12, 1, THEME["bg"] if i == sel else THEME["cyan"])
        box = THEME["bg"] if i == sel else THEME["line"]
        c.rr(18, y + 8, 16, 16, 4, None, box)
        c.text(26, y + 9, icon, t["icon"], fg, anchor="ma")
        c.text(40, y + 10, label, t["label"], fg)
        if value:
            c.text(162, y + 11, value, t["value"], vg, anchor="ra")

    # scroll rail
    c.rr(166, 44, 2, 234, 1, THEME["panel2"])
    rail = max(28, 234 * visible // len(items))
    pos = 44 + (234 - rail) * (top / max(1, len(items) - visible))
    c.rr(166, int(pos), 2, rail, 1, THEME["dim"])

    c.rr(6, 294, W - 12, 22, 5, THEME["panel"])
    c.text(10, 298, "KEY: NEXT", t["hint"], THEME["dim"])
    c.text(162, 298, "HOLD: BACK", t["hint"], THEME["dim"], anchor="ra")
    return c.im


def slider_screen(title, sub, rows, seg, t):
    c = Canvas()
    header(c, title, sub, t)

    y0 = 46
    for i, (name, val, pct, col) in enumerate(rows):
        y = y0 + i * 46
        c.rr(6, y, W - 12, 40, 8, THEME["panel"])
        c.rr(6, y, W - 12, 40, 8, None, THEME["line"])
        c.text(14, y + 5, name, t["label"], THEME["txt"])
        c.text(162, 5 + y, val, t["value"], col, anchor="ra")
        tx, ty, tw = 14, y + 26, 144
        c.rr(tx, ty, tw, 5, 2, THEME["panel2"])
        c.rr(tx, ty, max(4, tw * pct // 100), 5, 2, col)

    y = y0 + len(rows) * 46 + 6
    c.text(14, y, seg[0], t["h2"], THEME["dim"])
    w = 46
    for i, lab in enumerate(seg[1]):
        x = 14 + i * (w + 6)
        if i == seg[2]:
            c.rr(x, y + 12, w, 24, 7, THEME["cyan"])
            c.text(x + w / 2, y + 15, lab, t["seg"], THEME["bg"], anchor="ma")
        else:
            c.rr(x, y + 12, w, 24, 7, None, THEME["line"])
            c.text(x + w / 2, y + 15, lab, t["seg"], THEME["dim"], anchor="ma")

    c.rr(6, 294, W - 12, 22, 5, THEME["panel"])
    c.text(10, 298, "KEY: CHANGE", t["hint"], THEME["dim"])
    c.text(162, 298, "HOLD: BACK", t["hint"], THEME["dim"], anchor="ra")
    return c.im


def main(outdir):
    os.makedirs(outdir, exist_ok=True)
    t = dict(
        h1=font("Vazirmatn-ExtraBold.ttf", 11),
        h2=font("Vazirmatn-Medium.ttf", 8),
        label=font("Vazirmatn-Medium.ttf", 11),
        value=font("Vazirmatn-Bold.ttf", 10),
        icon=font("Vazirmatn-ExtraBold.ttf", 10),
        tile=font("Vazirmatn-ExtraBold.ttf", 9),
        hint=font("Vazirmatn-Medium.ttf", 7),
        num=font("Vazirmatn-Medium.ttf", 7),
        seg=font("Vazirmatn-Bold.ttf", 9),
        big=font("Vazirmatn-ExtraBold.ttf", 38),
        med=font("Vazirmatn-ExtraBold.ttf", 22),
    )

    root = [
        ("D", "DISPLAY", "DARK 80%", "set"),
        ("T", "THRESHOLD", "16%", "num"),
        ("S", "SENSITIVITY", "12", "num"),
        ("M", "MODE", "PI", "seg"),
        ("F", "FREQUENCY", "12 kHz", "set"),
        ("C", "GROUND CAL", "DONE", "act"),
        ("N", "NETWORK / APP", "ON", "set"),
        ("R", "FACTORY RESET", "", "danger"),
    ]
    menu_screen(root, 0, "SETTINGS", t).save(os.path.join(outdir, "hud_menu_root.png"))

    display_rows = [
        ("Theme", "DARK", 100, THEME["blue"]),
        ("Brightness", "80%", 80, THEME["yellow"]),
        ("Gauge style", "SEGMENTS", 100, THEME["cyan"]),
    ]
    slider_screen("DISPLAY", "1/8", display_rows, ("MODE", ["PI", "3D", "GEO"], 0), t).save(
        os.path.join(outdir, "hud_menu_display.png"))

    print("wrote", outdir)


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "docs")
