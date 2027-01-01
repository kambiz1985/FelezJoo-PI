#!/usr/bin/env python3
"""FelezJoo PI v17 Rev.B — coloured electrical schematic.

Unlike the old block diagram, this sheet shows REAL component shapes
(resistors, capacitors, diodes, LEDs, MOSFET, NPN, DIP-8 ICs, connectors,
potentiometer, buzzer, coil, ferrite beads), coloured wires/net flags and a
complete net-routing table.  Every reference and every net in hardware.py is
present, so the sheet, the netlist and the PCB silkscreen stay in sync.
"""
from __future__ import annotations

import math
from collections import defaultdict
from pathlib import Path

import canvas
import hardware as hw
from hardware import Comp, net_color

try:                                  # optional: Persian labels in the SVG
    import arabic_reshaper
    from bidi.algorithm import get_display
    def FA(text: str, english: str) -> str:
        return get_display(arabic_reshaper.reshape(text))
except ImportError:                   # graceful English-only fallback
    def FA(text: str, english: str) -> str:
        return english

def text_fa(s, x, y, text, english, size=14, fill="#ffffff", anchor="end",
            bold=False):
    s.text(x, y, FA(text, english), size=size, fill=fill, anchor=anchor,
           bold=bold, font="Vazirmatn, DejaVu Sans, sans-serif")

W, H = 3000.0, 2160.0
PAPER = "#f6f8fc"
INK = "#152a42"
DIM = "#5d7189"
WHITE = "#ffffff"

GROUP_STYLE = {
    "POWER":  ("#fff1ec", "#d8382f", "POWER / RAILS", "تغذیه و بانک خازنی"),
    "HV":     ("#fff7e6", "#f59e0b", "COIL / HV SWITCH", "کویل و کلید ولتاژ بالا"),
    "DRIVER": ("#f6efff", "#9333ea", "GATE DRIVER", "درایور گیت TC4420"),
    "AFE":    ("#ecfbf1", "#16a34a", "ANALOGUE FRONT END", "تقویت و حفاظت ADC"),
    "MCU":    ("#eaf2ff", "#3b82f6", "STM32F411 BLACKPILL", "میکروکنترلر و پینها"),
    "LINK":   ("#e9fbfb", "#0891b2", "ESP32-C6 LCD / UI", "نمایشگر، بیزر، کلیدها"),
    "UI":     ("#e9fbfb", "#0891b2", "ESP32-C6 LCD / UI", "نمایشگر، بیزر، کلیدها"),
}

BLOCKS = {
    "POWER":  (40.0, 235.0, 640.0, 755.0, 4, 8),
    "HV":     (700.0, 235.0, 640.0, 555.0, 4, 6),
    "DRIVER": (700.0, 810.0, 640.0, 375.0, 4, 3),
    "AFE":    (40.0, 1010.0, 640.0, 755.0, 4, 8),
    "MCU":    (1360.0, 235.0, 640.0, 980.0, 2, 1),
    "UI":     (2020.0, 235.0, 940.0, 980.0, 5, 7),
}
TABLE = (700.0, 1225.0, 2260.0, 540.0)
FOOT = (40.0, 1790.0, 2920.0, 330.0)


# ---------------------------------------------------------------------------
# small drawing helpers
# ---------------------------------------------------------------------------
def pill(s, x, y, text, color, anchor="middle", fs=9.0, pad=5.0,
         fg="#ffffff", bold=True):
    w = len(str(text)) * fs * 0.60 + 2 * pad
    h = fs + 2 * pad * 0.55
    left = x - w / 2 if anchor == "middle" else (x - w if anchor == "end" else x)
    s.rect(left, y - h / 2, w, h, fill=color, stroke="none", sw=0, rx=h / 2)
    s.text(left + w / 2, y + fs * 0.34, str(text), size=fs, fill=fg,
           anchor="middle", bold=bold, font="mono")
    return w


def ground(s, x, y, color="#64748b"):
    s.line(x, y - 10, x, y, stroke=color, sw=2)
    for i, wd in enumerate((18, 12, 6)):
        yy = y + i * 4
        s.line(x - wd / 2, yy, x + wd / 2, yy, stroke=color, sw=2)


def dot(s, x, y, color, r=3.2):
    s.circle(x, y, r, fill=color, stroke="none", sw=0)


def wire(s, pts, color, sw=2.6, dash=None):
    s.poly(pts, stroke=color, sw=sw, dash=dash)


def arrow(s, x1, y1, x2, y2, color, label=None, sw=3.0, fs=12):
    s.line(x1, y1, x2, y2, stroke=color, sw=sw)
    ang = math.atan2(y2 - y1, x2 - x1)
    a = 12
    p1 = (x2 - a * math.cos(ang - 0.45), y2 - a * math.sin(ang - 0.45))
    p2 = (x2 - a * math.cos(ang + 0.45), y2 - a * math.sin(ang + 0.45))
    s.poly([p1, (x2, y2), p2], stroke=color, sw=sw, fill="none", close=True)
    if label:
        mx, my = (x1 + x2) / 2, (y1 + y2) / 2
        s.rect(mx - len(label) * fs * 0.31 - 7, my - fs - 3,
               len(label) * fs * 0.62 + 14, fs + 9,
               fill=PAPER, stroke=color, sw=1.0, rx=4)
        s.text(mx, my - 1, label, size=fs, fill=color, anchor="middle",
               bold=True, font="mono")


def pin_stub(s, x1, y1, x2, y2, net, color, tag=True, fs=8.2):
    s.line(x1, y1, x2, y2, stroke=color, sw=2.0)
    s.circle(x2, y2, 2.6, fill=color, stroke="none", sw=0)
    if tag and net and net != "NC":
        pill(s, x2, y2 - 9, net, color, fs=fs, pad=3.4)
    return net


# ---------------------------------------------------------------------------
# component symbols — all return a list of (pin_no, net, x, y) anchors
# ---------------------------------------------------------------------------
def cell(s, x, y, w, h, group):
    bg, col, _, _ = GROUP_STYLE[group]
    s.rect(x + 3, y + 3, w - 6, h - 6, fill=WHITE, stroke="#e3e9f2",
           sw=1.0, rx=7)
    s.rect(x + 3, y + 3, 4, h - 6, fill=col, stroke="none", sw=0, rx=2)


def header_of_cell(s, x, y, w, c: Comp):
    s.text(x + 12, y + 17, c.ref, size=14, fill=INK, bold=True, font="mono")
    s.text(x + w - 10, y + 17, c.value, size=11.5, fill=DIM,
           anchor="end", font="mono")


def sym_two(s, c: Comp, cx, cy, style: str, nets_used: set[str]):
    """Horizontal 2-pin symbol.  style selects the shape."""
    nets = [p.net for p in c.pads]
    cols = [net_color(n) if n != "NC" else "#9ca3af" for n in nets]
    L, R = cx - 46, cx + 46
    # leads
    s.line(L, cy, cx - 20, cy, stroke=INK, sw=2.0)
    s.line(cx + 20, cy, R, cy, stroke=INK, sw=2.0)
    if style == "res":
        s.rect(cx - 20, cy - 9, 40, 18, fill="#f3f7fd", stroke=INK, sw=2.0, rx=1)
        s.line(cx - 20, cy, cx + 20, cy, stroke=INK, sw=1.0, opacity=0.25)
    elif style == "res2w":
        s.rect(cx - 22, cy - 11, 44, 22, fill="#f3f7fd", stroke=INK, sw=2.0, rx=1)
        s.rect(cx - 18, cy - 7, 36, 14, fill="none", stroke=INK, sw=1.0, rx=1)
    elif style == "cap":
        s.line(cx - 6, cy - 15, cx - 6, cy + 15, stroke=INK, sw=3.0)
        s.line(cx + 6, cy - 15, cx + 6, cy + 15, stroke=INK, sw=3.0)
        if c.polar:
            s.text(cx - 16, cy - 11, "+", size=13, fill="#d8382f", bold=True)
    elif style == "cap_big":
        s.line(cx - 7, cy - 18, cx - 7, cy + 18, stroke=INK, sw=3.4)
        s.path(f"M {cx+7} {cy-18} Q {cx+16} {cy} {cx+7} {cy+18}",
               stroke=INK, sw=3.4)
        s.text(cx - 18, cy - 12, "+", size=14, fill="#d8382f", bold=True)
    elif style == "diode":
        s.poly([(cx - 15, cy - 13), (cx - 15, cy + 13), (cx + 8, cy)],
               fill=INK, stroke=INK, sw=1.0, close=True)
        s.line(cx + 9, cy - 15, cx + 9, cy + 15, stroke=INK, sw=3.0)
        s.text(cx + 14, cy - 13, "K", size=9, fill=INK, font="mono")
    elif style == "led":
        s.poly([(cx - 15, cy - 13), (cx - 15, cy + 13), (cx + 8, cy)],
               fill=INK, stroke=INK, sw=1.0, close=True)
        s.line(cx + 9, cy - 15, cx + 9, cy + 15, stroke=INK, sw=3.0)
        for dx in (0, 9):
            s.line(cx - 4 + dx, cy - 13, cx + 6 + dx, cy - 24,
                   stroke="#16a34a", sw=1.8)
            s.line(cx + 6 + dx, cy - 24, cx + 2 + dx, cy - 23,
                   stroke="#16a34a", sw=1.6)
    elif style == "ind":
        for i in range(3):
            xx = cx - 18 + i * 12
            s.path(f"M {xx} {cy} A 6 6 0 0 1 {xx+12} {cy}", stroke=INK, sw=2.2)
        s.line(cx - 22, cy - 8, cx + 22, cy - 8, stroke=INK, sw=2.0, opacity=0.5)
    elif style == "coil":
        for i in range(4):
            xx = cx - 20 + i * 10
            s.path(f"M {xx} {cy} A 5 9 0 0 1 {xx+10} {cy}", stroke=INK, sw=2.2)
    elif style == "fuse":
        s.rect(cx - 20, cy - 8, 40, 16, fill="#f3f7fd", stroke=INK, sw=2.0, rx=2)
        s.line(cx - 17, cy + 3, cx + 17, cy - 3, stroke=INK, sw=1.6)
    elif style == "buzzer":
        s.poly([(cx - 14, cy - 10), (cx - 3, cy - 10), (cx + 8, cy - 20),
                (cx + 8, cy + 20), (cx - 3, cy + 10), (cx - 14, cy + 10)],
               fill="#f3f7fd", stroke=INK, sw=2.0, close=True)
    else:      # generic jumper / terminal
        s.rect(cx - 20, cy - 9, 40, 18, fill="#f3f7fd", stroke=INK, sw=2.0, rx=1)
    # pins + net flags
    for (px, net, col, side) in ((L, nets[0], cols[0], -1),
                                 (R, nets[1], cols[1], 1)):
        s.circle(px, cy, 3.2, fill=INK, stroke="none", sw=0)
        tx = px + (16 * side)
        s.line(px, cy, tx, cy, stroke=col, sw=2.0)
        pill(s, tx + (5 * side), cy - (11 if side < 0 else 22),
             net if net != "NC" else "NC", col,
             fs=7.2, pad=2.4)
        if net and net != "NC":
            nets_used.add(net)
    # pin numbers
    s.text(L - 2, cy + 19, "1", size=8.5, fill=DIM, anchor="middle", font="mono")
    s.text(R + 2, cy + 19, "2", size=8.5, fill=DIM, anchor="middle", font="mono")


def sym_multi(s, c: Comp, cx, cy, w, h, nets_used: set[str], kind="ic"):
    """Box symbol with pins on both sides, used for DIP-8 and headers."""
    n = len(c.pads)
    left = c.pads[: (n + 1) // 2]
    right = c.pads[(n + 1) // 2:][::-1]
    bw = min(96, w * 0.55)
    bh = max(26, min(h - 34, 13 * max(len(left), len(right))))
    x0, y0 = cx - bw / 2, cy - bh / 2
    s.rect(x0, y0, bw, bh, fill="#f2f6fd", stroke=INK, sw=2.0, rx=3)
    s.text(cx, cy - 4, c.ref, size=12, fill=INK, anchor="middle",
           bold=True, font="mono")
    s.text(cx, cy + 9, c.value[:16], size=8.2, fill=DIM, anchor="middle",
           font="mono")
    if kind == "dip":
        s.circle(cx, y0, 5, fill=PAPER, stroke=INK, sw=1.2)
    for i, p in enumerate(left):
        py = y0 + 10 + i * (bh - 20) / max(1, len(left) - 1)
        col = net_color(p.net)
        s.line(x0 - 16, py, x0, py, stroke=col, sw=2.0)
        s.text(x0 - 19, py + 3, p.num, size=8.2, fill=DIM,
               anchor="end", font="mono")
        pill(s, x0 - 38, py - 9, p.net if p.net != "NC" else "-",
             col if p.net != "NC" else "#9ca3af", fs=7.4, pad=2.6)
        if p.net != "NC":
            nets_used.add(p.net)
    for i, p in enumerate(right):
        py = y0 + 10 + i * (bh - 20) / max(1, len(right) - 1)
        col = net_color(p.net)
        s.line(x0 + bw, py, x0 + bw + 16, py, stroke=col, sw=2.0)
        s.text(x0 + bw + 19, py + 3, p.num, size=8.2, fill=DIM,
               font="mono")
        pill(s, x0 + bw + 38, py - 9, p.net if p.net != "NC" else "-",
             col if p.net != "NC" else "#9ca3af", fs=7.4, pad=2.6)
        if p.net != "NC":
            nets_used.add(p.net)


def sym_mcu_header(s, c: Comp, x, y, w, h, nets_used: set[str]):
    """Tall 20-pin BlackPill row: pin no / silkscreen name / net flag."""
    s.rect(x, y, w, h, fill="#f2f6fd", stroke=INK, sw=2.0, rx=6)
    s.text(x + w / 2, y + 22, c.ref + "  " + c.value, size=13, fill=INK,
           anchor="middle", bold=True, font="mono")
    s.text(x + w / 2, y + 38, "2.54 mm header - USB at top", size=9,
           fill=DIM, anchor="middle", font="mono")
    row_h = (h - 52) / len(c.pads)
    for i, p in enumerate(c.pads):
        py = y + 50 + (i + 0.5) * row_h
        col = net_color(p.net) if p.net != "NC" else "#b7c2d0"
        s.circle(x + 16, py, 4.0, fill=col, stroke=INK, sw=1.0)
        s.text(x + 26, py + 3.2, f"{p.num:>2} {p.name}", size=10.5,
               fill=INK, font="mono")
        label = p.net if p.net != "NC" else "NC"
        pill(s, x + w - 12, py, label, col, anchor="end", fs=9.4, pad=4.0,
             fg="#ffffff" if p.net != "NC" else "#334155")
        s.line(x + 118, py, x + w - 12 - len(label) * 5.6 - 10, py,
               stroke=col, sw=1.6)
        if p.net != "NC":
            nets_used.add(p.net)


def sym_pot(s, c: Comp, cx, cy, nets_used):
    """10K 360-degree potentiometer: resistor + wiper arrow."""
    p1, p2, p3 = c.pads
    s.line(cx - 56, cy, cx - 28, cy, stroke=INK, sw=2)
    s.line(cx + 28, cy, cx + 56, cy, stroke=INK, sw=2)
    s.rect(cx - 28, cy - 9, 56, 18, fill="#f3f7fd", stroke=INK, sw=2, rx=1)
    s.line(cx, cy + 34, cx + 6, cy + 10, stroke=INK, sw=2)
    s.poly([(cx + 2, cy + 13), (cx + 6, cy + 8), (cx + 10, cy + 13)],
           fill=INK, stroke="none", sw=0, close=True)
    for p, (px, py) in zip((p1, p2, p3),
                           ((cx - 56, cy), (cx, cy + 34), (cx + 56, cy))):
        col = net_color(p.net)
        s.circle(px, py, 3.2, fill=col, stroke="none", sw=0)
        pill(s, px, py - 14, p.net, col, fs=8.2, pad=3.2)
        nets_used.add(p.net)
    s.text(cx - 56, cy + 19, "1", size=9, fill=DIM, anchor="middle", font="mono")
    s.text(cx + 56, cy + 19, "3", size=9, fill=DIM, anchor="middle", font="mono")
    s.text(cx + 12, cy + 43, "2", size=9, fill=DIM, font="mono")


def style_for(c: Comp) -> str:
    fp = c.fp
    if fp.startswith("R"):
        return "res2w" if float(fp[1:]) >= 10 else "res"
    if fp.startswith("CR"):
        return "cap_big"
    if fp.startswith("C"):
        return "cap"
    if fp.startswith("D") and fp[1:2].isdigit():
        return "diode"
    if fp == "LED3":
        return "led"
    if fp == "F5.08":
        return "fuse"
    if fp in ("JP2", "TERM2"):
        return "term"
    return "res"


# ---------------------------------------------------------------------------
# sheet furniture
# ---------------------------------------------------------------------------
def draw_frame(s):
    s.rect(0, 0, W, H, fill=PAPER, stroke="none", sw=0)
    s.rect(20, 20, W - 40, H - 40, fill="none", stroke="#cbd8e8", sw=2, rx=10)
    s.text(45, 68, "FelezJoo PI  v17 Rev.B", size=34, fill=INK, bold=True)
    s.text(600, 67, "COLOURED SCHEMATIC  /  FULL CIRCUIT", size=20,
           fill=DIM, font="mono")
    text_fa(s, 1260, 67, "شماتیک رنگی مدار", "COLOURED CIRCUIT",
            size=18, fill=DIM, anchor="start")
    s.text(W - 45, 67, "2-layer THT  |  140 x 100 mm  |  STM32F411 + ESP32-C6",
           size=15, fill=DIM, anchor="end", font="mono")
    s.line(40, 88, W - 40, 88, stroke="#cbd8e8", sw=2)
    # global colour rails
    rails = [("VBAT", 122), ("+5V", 150), ("+3V3_A", 178), ("GND", 206)]
    for name, y in rails:
        col = net_color(name)
        s.line(40, y, W - 40, y, stroke=col, sw=5, opacity=0.85)
        pill(s, 62, y, name, col, anchor="start", fs=13, pad=9)
        pill(s, W - 62, y, name, col, anchor="end", fs=13, pad=9)
    s.text(45, 226, "Same-name net flags are connected.  Colours match netlist.csv / the PCB tracks.",
           size=12.5, fill=DIM, font="mono")


def block(s, key, title_en, title_fa=None):
    x, y, w, h, _, _ = BLOCKS[key]
    bg, col, en, fa = GROUP_STYLE[key]
    s.rect(x, y, w, h, fill=bg, stroke=col, sw=2.5, rx=12)
    s.rect(x, y, w, 40, fill=col, stroke="none", sw=0, rx=12)
    s.rect(x, y + 28, w, 12, fill=col, stroke="none", sw=0)
    s.text(x + 14, y + 27, title_en or en, size=17, fill="#ffffff", bold=True)
    if fa:
        text_fa(s, x + w - 12, y + 27, fa,
                "POWER" if key == "POWER" else key,
                size=14, fill="#ffffff", anchor="end")
    return x, y, w, h


BLOCK_NOTES = {
    "POWER": [
        "VBAT_IN -> F1 (PTC 4A) -> D2 (1N5408) -> VBAT.",
        "C2 + C3 + C4 = 9870 uF pulse-energy bank; C6 decouples HF.",
        "J8 sets 5.0 V from VBAT (measure BEFORE fitting the module!).",
        "+5V -> L2 ferrite -> +5V_ESP (WiFi current peaks: C7/C18/C19).",
        "+3V3 from BlackPill -> L1 ferrite -> clean +3V3_A for the AFE.",
        "R2 22K / R3 4K7 -> BAT_SENSE -> R4 1K -> BAT_ADC (PA4),",
        "scaled in firmware as mV = raw * 267 / 47 (3.3 V ADC reference).",
    ],
    "HV": [
        "J1 TX coil: VBAT -> coil -> SW -> drain of Q1 (IRF840).",
        "PA6 drives U1; U1 OUT -> R1 10R -> Q1 gate. Q1 source = GND.",
        "Flyback is clamped by D1 (P6KE18A, K to SW) + C1 4n7/1kV.",
        "R10 100R/2W taps the decay curve -> SW_SENSE -> JP2 -> C13.",
        "JP1 (when closed) connects R11 || R12 = 195R damping to GND.",
        "JP2 open = separate RX coil on J9; closed = single-coil PI.",
        "HIGH VOLTAGE: test the coil with a current-limited supply!",
    ],
    "DRIVER": [
        "Real TC4420 PDIP-8 pinout: 1/8 VDD, 2 IN, 3 NC, 4/5 GND, 6/7 OUT.",
        "VDD = VBAT (12-18 V); C5/C22 must sit next to the IC.",
        "R9 10K pulls IN low so the MOSFET stays OFF during MCU reset.",
    ],
    "AFE": [
        "AFE_RAW -> C13 -> AFE_IN; R14 1M biases to VREF = 1.65 V.",
        "D3/D4 BAT85 clamp AFE_IN to GND / +3V3_A (Schottky).",
        "U2A: non-inverting gain = 1 + R6/R5 = 101 around VREF.",
        "U2B is a voltage follower; R13 1K + C16 1nF feed PA1 (SIG).",
        "D5/D6 clamp SIG: the STM32 ADC accepts 3.3 V MAXIMUM.",
        "VREF = R7/R8 divider + C15. U2 VDD = filtered +3V3_A.",
    ],
    "UI": [
        "J6: +5V_ESP / GND / RXD(GPIO17) / TXD(GPIO16), UART 921600 8N1.",
        "R15/R16 = 1K series protection on the cross-wired UART lines.",
        "J7 angle pot: +3V3_A ... wiper ANGLE (PA5) ... GND, NEVER 5 V.",
        "PB10 -> R17 -> Q2 (BC337) -> J3 buzzer; D7 is the flyback diode.",
        "PC13 (active LOW) -> D8 LED <- R19 <- +3V3_A.",
        "J10 = panel KEY (parallel with PA0 onboard KEY); J11 = RESET.",
    ],
}


def block_notes(s, key, comps, used_rows, ch):
    x, y, w, h, cols, rows = BLOCKS[key]
    top = y + 48 + used_rows * ch + 8
    if top > y + h - 40:
        return
    notes = BLOCK_NOTES.get(key, [])
    bg, col, _, _ = GROUP_STYLE[key]
    s.rect(x + 12, top, w - 24, y + h - top - 12, fill="#ffffff",
           stroke=col, sw=1.4, rx=8)
    s.text(x + 26, top + 22, "CIRCUIT NOTES  /  " + key, size=13.5,
           fill=col, bold=True, font="mono")
    lh = min(24, max(15, (y + h - top - 40) / max(1, len(notes))))
    max_lines = max(1, int((y + h - top - 52) / lh))
    notes = notes[:max_lines]
    for i, n in enumerate(notes):
        s.text(x + 26, top + 42 + i * lh, n, size=11.8, fill=DIM,
               font="mono")


def draw_block_cells(s, key, comps, nets_used):
    x, y, w, h, cols, rows = BLOCKS[key]
    cw, ch = w / cols, (h - 48) / rows
    for i, c in enumerate(comps):
        cx = x + (i % cols) * cw
        cy = y + 48 + (i // cols) * ch
        cell(s, cx, cy, cw, ch, key)
        header_of_cell(s, cx, cy, cw, c)
        midx, midy = cx + cw / 2, cy + ch / 2 + 8
        if c.ref == "J7":
            sym_pot(s, c, midx, midy - 4, nets_used)
        elif c.fp == "DIP8":
            sym_multi(s, c, midx, midy, cw, ch, nets_used, "dip")
        elif c.fp.startswith("HDR1x"):
            sym_multi(s, c, midx, midy, cw, ch, nets_used, "hdr")
        elif c.fp == "TO220" or c.fp == "TO92":
            sym_transistor(s, c, midx, midy, cw, ch, nets_used)
        elif c.fp == "HDR4H":
            sym_multi(s, c, midx, midy, cw, ch, nets_used, "hdr")
        else:
            sym_two(s, c, midx, midy, style_for(c), nets_used)
    block_notes(s, key, comps, math.ceil(len(comps) / cols), ch)


def sym_transistor(s, c: Comp, cx, cy, w, h, nets_used):
    is_fet = c.ref == "Q1"
    s.circle(cx, cy, 26, fill="none", stroke=INK, sw=1.6, opacity=0.55)
    if is_fet:
        s.line(cx - 26, cy - 16, cx - 26, cy + 16, stroke=INK, sw=2.4)
        s.line(cx - 8, cy - 18, cx - 8, cy + 18, stroke=INK, sw=2.6)
        s.line(cx - 26, cy, cx - 42, cy, stroke=INK, sw=2.2)
        s.line(cx - 8, cy - 12, cx + 16, cy - 24, stroke=INK, sw=2.2)
        s.line(cx - 8, cy + 12, cx + 16, cy + 24, stroke=INK, sw=2.2)
        s.line(cx + 16, cy - 24, cx + 16, cy - 40, stroke=INK, sw=2.2)
        s.line(cx + 16, cy + 24, cx + 16, cy + 40, stroke=INK, sw=2.2)
        s.poly([(cx - 4, cy + 6), (cx + 4, cy + 12), (cx + 4, cy)],
               fill=INK, stroke="none", sw=0, close=True)
        anchors = [(cx - 42, cy, "1", "G"), (cx + 16, cy - 40, "2", "D"),
                   (cx + 16, cy + 40, "3", "S")]
        s.text(cx - 24, cy + 4, "G", size=9, fill=DIM, font="mono")
    else:
        s.line(cx - 14, cy - 18, cx - 14, cy + 18, stroke=INK, sw=2.6)
        s.line(cx - 40, cy, cx - 14, cy, stroke=INK, sw=2.2)
        s.line(cx - 14, cy - 10, cx + 16, cy - 26, stroke=INK, sw=2.2)
        s.line(cx - 14, cy + 10, cx + 16, cy + 26, stroke=INK, sw=2.2)
        s.line(cx + 16, cy - 26, cx + 16, cy - 40, stroke=INK, sw=2.2)
        s.line(cx + 16, cy + 26, cx + 16, cy + 40, stroke=INK, sw=2.2)
        s.poly([(cx + 4, cy + 20), (cx + 16, cy + 26), (cx + 10, cy + 14)],
               fill=INK, stroke="none", sw=0, close=True)
        anchors = [(cx - 40, cy, "1", "B"), (cx + 16, cy - 40, "3", "C"),
                   (cx + 16, cy + 40, "2", "E")]
    for (ax, ay, num, nm), p in zip(anchors, c.pads):
        col = net_color(p.net)
        s.circle(ax, ay, 3, fill=col, stroke="none", sw=0)
        s.text(ax, ay + (14 if ay > cy else -9), f"{num}:{nm}", size=9,
               fill=DIM, anchor="middle", font="mono")
        pill(s, ax, ay + (27 if ay > cy else -23), p.net, col, fs=8.4, pad=3.4)
        nets_used.add(p.net)


def draw_chain(s, x, y, w):
    """Signal-flow chain, drawn as real coloured arrows."""
    nodes = [
        ("PA6 PWM", "#a855f7"), ("U1 TC4420", "#9333ea"),
        ("Q1 IRF840", "#7c3aed"), ("J1 COIL", "#f59e0b"),
        ("R10 / J9 TAP", "#0d9488"), ("U2 MCP6002", "#16a34a"),
        ("PA1 ADC", "#46e08a"), ("PA2/PA3 UART", "#06b6d4"),
        ("ESP32-C6 LCD", "#0891b2"),
    ]
    n = len(nodes)
    step = w / n
    for i, (lab, col) in enumerate(nodes):
        cx = x + (i + 0.5) * step
        bw = min(step - 22, 200)
        s.rect(cx - bw / 2, y - 17, bw, 34, fill="#ffffff", stroke=col,
               sw=2, rx=8)
        s.text(cx, y + 5, lab, size=12.5, fill=col, anchor="middle",
               bold=True, font="mono")
        if i < n - 1:
            nx = x + (i + 1.5) * step
            arrow(s, cx + bw / 2 + 3, y, nx - min(step - 22, 200) / 2 - 6,
                  y, col, None, sw=2.4)
    s.text(x + w / 2, y - 26, "SIGNAL CHAIN  /  FROM PULSE TO DISPLAY",
           size=13.5, fill=INK, anchor="middle", bold=True)


def draw_table(s, comps, nets_used):
    x, y, w, h = TABLE
    s.rect(x, y, w, h, fill="#ffffff", stroke="#cbd8e8", sw=2, rx=12)
    s.rect(x, y, w, 38, fill="#152a42", stroke="none", sw=0, rx=12)
    s.rect(x, y + 26, w, 12, fill="#152a42", stroke="none", sw=0)
    s.text(x + 14, y + 26, "NET ROUTING TABLE  /  جدول کامل اتصالات",
           size=17, fill="#ffffff", bold=True)
    text_fa(s, x + w - 14, y + 26,
            "همرنگها در شماتیک و PCB به هم وصلاند",
            "same-colour nets are connected", size=13,
            fill="#c9d8ea", anchor="end")
    nets = sorted(hw.all_nets(comps))
    by_net = defaultdict(list)
    for c in comps:
        for p in c.pads:
            if p.net != "NC":
                by_net[p.net].append(f"{c.ref}.{p.num}")
    cols, per = 3, math.ceil(len(nets) / 3)
    colw = (w - 30) / cols
    for i, n in enumerate(nets):
        ci, ri = i // per, i % per
        cx = x + 12 + ci * colw
        cy = y + 50 + ri * ((h - 62) / per)
        col = net_color(n)
        s.rect(cx, cy, colw - 12, (h - 62) / per - 4,
               fill="#f8fafd" if ri % 2 == 0 else "#ffffff",
               stroke="#eef2f8", sw=1, rx=4)
        s.rect(cx + 5, cy + 4, 8, 14, fill=col, stroke="none", sw=0, rx=2)
        s.text(cx + 20, cy + 16, n, size=12.5, fill=INK, bold=True, font="mono")
        pads = " ".join(by_net[n])
        if len(pads) > 74:
            pads = pads[:71] + "..."
        s.text(cx + 20, cy + 30, f"[{len(by_net[n])}] {pads}", size=9.6,
               fill=DIM, font="mono")
        nets_used.add(n)
    return nets


def draw_footer(s, comps):
    x, y, w, h = FOOT
    s.rect(x, y, w, h, fill="#eef3fa", stroke="#cbd8e8", sw=2, rx=12)
    s.text(x + 18, y + 30, "HOW TO READ THIS SHEET", size=17,
           fill=INK, bold=True)
    text_fa(s, x + 430, y + 30, "راهنمای نقشه", "GUIDE", size=16,
            fill=INK, anchor="start")
    notes = [
        "1. Every coloured pill is a NET NAME.  Pills with the same name are connected, even in different blocks.",
        "2. Colours are identical to netlist.csv, the PCB copper and the wiring maps.  Rails are drawn across the top.",
        "3. The arrows between blocks show the real signal flow: PA6 -> TC4420 -> IRF840 -> COIL -> AFE -> PA1.",
        "4. ADC inputs are 3.3 V ONLY: J7 (ANGLE pot) is fed from +3V3_A, and D3/D4/D5/D6 clamp both analogue inputs.",
        "5. JP1 closes the 390R damping pair; JP2 selects one-coil operation (otherwise use a separate RX coil on J9).",
        "6. U1 uses the real TC4420 pinout: 1/8 VDD, 2 IN, 3 NC, 4/5 GND, 6/7 OUT.  U2 is a real MCP6002.",
    ]
    for i, t in enumerate(notes):
        s.text(x + 18, y + 58 + i * 25, t, size=12.5, fill=DIM, font="mono")
    s.line(x + 1500, y + 16, x + 1500, y + h - 16, stroke="#cbd8e8", sw=2)
    s.text(x + 1530, y + 30, "MCU PIN MAP  /  firmware v17 board.h", size=16,
           fill=INK, bold=True)
    mp = [
        ("PA1", "SIG", "ADC1_IN1 decay curve, 1 MSPS"),
        ("PA4", "BAT_ADC", "battery mV, 22K / 4K7 divider"),
        ("PA5", "ANGLE", "360 deg pot, 3.3 V max"),
        ("PA6", "TX_GATE_IN", "TIM3_CH1 TX pulse"),
        ("PA2 / PA3", "UART_TX / UART_RX", "921600 8N1 to ESP32-C6"),
        ("PB10 / PC13 / PA0", "BUZZ / LED_K / KEY", "buzzer / LED / key"),
    ]
    for i, (pin, net, desc) in enumerate(mp):
        yy = y + 58 + i * 24
        s.text(x + 1530, yy, pin, size=12.5, fill=INK, bold=True, font="mono")
        pill(s, x + 1830, yy - 3, net, net_color(net.split(" / ")[0]),
             anchor="start", fs=10.5, pad=5)
        s.text(x + 2100, yy, desc, size=11.5, fill=DIM, font="mono")
    draw_chain(s, x + 18, y + h - 48, w - 36)
    s.text(x + 18, y + h - 14,
           f"{len(comps)} components  |  all references + values printed on PCB F.Silkscreen  |  "
           "generated from pcb/v17-revB/hardware.py",
           size=12.5, fill=INK, font="mono")


# ---------------------------------------------------------------------------
def render(comps: list[Comp], out: Path):
    s = canvas.SVG(W, H, bg=PAPER)
    nets_used: set[str] = set()
    draw_frame(s)

    by_group: dict[str, list[Comp]] = defaultdict(list)
    for c in comps:
        key = c.group if c.group in BLOCKS else ("UI" if c.group == "LINK" else "UI")
        if key == "LINK":
            key = "UI"
        by_group[key].append(c)
    for k in by_group:
        by_group[k].sort(key=lambda c: c.ref)

    for key in ("POWER", "HV", "DRIVER", "AFE", "UI"):
        style = GROUP_STYLE[key]
        block(s, key, style[2], style[3])
        draw_block_cells(s, key, by_group.get(key, []), nets_used)

    # MCU block: two tall header symbols
    bx, by, bw, bh = BLOCKS["MCU"][:4]
    bg, col, en, fa = GROUP_STYLE["MCU"]
    s.rect(bx, by, bw, bh, fill=bg, stroke=col, sw=2.5, rx=12)
    s.rect(bx, by, bw, 40, fill=col, stroke="none", sw=0, rx=12)
    s.rect(bx, by + 28, bw, 12, fill=col, stroke="none", sw=0)
    s.text(bx + 14, by + 27, "STM32F411 BLACKPILL", size=17,
           fill="#ffffff", bold=True)
    s.text(bx + bw - 12, by + 27, "WeAct F411CE", size=13,
           fill="#ffffff", anchor="end")
    j5 = next(c for c in comps if c.ref == "J5")
    j4 = next(c for c in comps if c.ref == "J4")
    sym_mcu_header(s, j5, bx + 12, by + 50, bw / 2 - 18, bh - 64, nets_used)
    sym_mcu_header(s, j4, bx + bw / 2 + 6, by + 50, bw / 2 - 18, bh - 64,
                   nets_used)

    draw_table(s, comps, nets_used)
    draw_footer(s, comps)
    refs = {c.ref for c in comps}
    return s.save(out), refs, nets_used
