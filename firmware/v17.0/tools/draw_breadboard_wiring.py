#!/usr/bin/env python3
"""Colour breadboard wiring map for direct-wired FelezJoo v17.

Output: firmware/v17.0/docs/wiring_v17_breadboard.svg / .png
Run: python3 firmware/v17.0/tools/draw_breadboard_wiring.py
Render: sharp (see README in that folder).
"""
from html import escape
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "docs"
OUT.mkdir(exist_ok=True)

W, H = 2600, 1500
BG = "#071018"
PANEL = "#0d1b26"
PANEL2 = "#112533"
LINE = "#1d3a4d"
TXT = "#e6f2f7"
DIM = "#8aa9ba"

C = {
    "vbat": "#ff5d5d", "gnd": "#9aa9b3", "5v": "#ff8f3f",
    "3v3": "#5aa9ff", "gate": "#ff9f43", "sig": "#46e08a",
    "bat": "#ffd45c", "angle": "#b98cff", "uart": "#29d3d3",
    "buzz": "#ff77c8", "sw": "#ff5da2", "led": "#7CFC9B",
}

svg: list[str] = []


def add(s):
    svg.append(s)


def rect(x, y, w, h, fill=PANEL, stroke=LINE, rx=10, width=2, dash=None):
    d = f' stroke-dasharray="{dash}"' if dash else ""
    add(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{rx}" fill="{fill}" '
        f'stroke="{stroke}" stroke-width="{width}"{d}/>')


def text(x, y, s, fill=TXT, size=18, anchor="start", weight="normal", mono=False, rotate=None):
    fam = "monospace" if mono else "sans-serif"
    rot = f' transform="rotate({rotate} {x} {y})"' if rotate else ""
    add(f'<text x="{x}" y="{y}" fill="{fill}" font-family="{fam}" font-size="{size}" '
        f'font-weight="{weight}" text-anchor="{anchor}"{rot}>{escape(str(s))}</text>')


def line(x1, y1, x2, y2, color, width=3, dash=None, opacity=1):
    d = f' stroke-dasharray="{dash}"' if dash else ""
    add(f'<line x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" stroke="{color}" '
        f'stroke-width="{width}" opacity="{opacity}" stroke-linecap="round"{d}/>')


def wire(points, color, width=5, label=None, lpos=None, dash=None):
    d = " ".join(f"{'M' if i == 0 else 'L'}{x},{y}" for i, (x, y) in enumerate(points))
    da = f' stroke-dasharray="{dash}"' if dash else ""
    add(f'<path d="{d}" fill="none" stroke="{BG}" stroke-width="{width+7}" '
        f'stroke-linecap="round" stroke-linejoin="round"/>')
    add(f'<path d="{d}" fill="none" stroke="{color}" stroke-width="{width}" '
        f'stroke-linecap="round" stroke-linejoin="round"{da}/>')
    if label:
        lx, ly = lpos or points[len(points) // 2]
        rect(lx - 5, ly - 26, max(90, len(label) * 11 + 16), 28, BG, color, 6, 1.5)
        text(lx + 3, ly - 6, label, color, 16, weight="bold", mono=True)


def hole(x, y, color=None, label=None, r=6, dylabel=0):
    circle(x, y, r, BG, color or DIM, 2.5)
    if label:
        text(x, y + 26 + dylabel, label, color or DIM, 14, "middle", mono=True)


def circle(x, y, r, fill=BG, stroke=TXT, width=2):
    add(f'<circle cx="{x}" cy="{y}" r="{r}" fill="{fill}" stroke="{stroke}" stroke-width="{width}"/>')


P = 30
X = lambda row: 180 + (row - 1) * P
Y_UP = {"f": 300, "g": 330, "h": 360, "i": 390, "j": 420}
Y_LO = {"a": 510, "b": 540, "c": 570, "d": 600, "e": 630}

# ---------------------------------------------------------------- canvas
add(f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}">')
rect(0, 0, W, H, BG, BG, 0, 0)
text(70, 60, "فلزجو PI v17 — سیمکشی دقیق روی Breadboard (بدون PCB)", TXT, 36, weight="bold")
text(70, 95, "هر نقطه = یک سوراخ breadboard · فاصله ردیفها 2.54mm · رنگها مطابق نت v17", DIM, 21)

# breadboard body
rect(120, 210, 1900, 520, "#0b1922", "#2a5a70", 12, 3)
rect(120, 210, 1900, 36, "#10212d", LINE, 8, 2)
rect(120, 694, 1900, 36, "#10212d", LINE, 8, 2)
line(140, 240, 2000, 240, C["5v"], 5)
line(140, 265, 2000, 265, C["gnd"], 5)
line(140, 680, 2000, 680, C["vbat"], 5)
line(140, 705, 2000, 705, C["gnd"], 5)
text(150, 234, "+ 5V rail", C["5v"], 15, mono=True)
text(150, 259, "− GND rail", C["gnd"], 15, mono=True)
text(150, 674, "+ VBAT rail", C["vbat"], 15, mono=True)
text(150, 699, "− GND rail", C["gnd"], 15, mono=True)

# holes
for n in range(1, 61):
    x = X(n)
    for col, y in Y_UP.items():
        hole(x, y, "#27445a", None, 4)
    for col, y in Y_LO.items():
        hole(x, y, "#27445a", None, 4)
    if n % 5 == 0 or n == 1:
        text(x, 218, str(n), DIM, 13, "middle", mono=True)
        text(x, 720, str(n), DIM, 13, "middle", mono=True)
for col, y in {**Y_UP, **Y_LO}.items():
    text(150, y + 5, col, DIM, 16, "middle", "bold", mono=True)
    text(1980, y + 5, col, DIM, 16, "middle", "bold", mono=True)
text(1030, 455, "شیار مرکزی (center trench)", DIM, 16, "middle")

# ---------------------------------------------------------------- BlackPill
rect(270, 275, 630, 320, "#0d2230", "#29d3d3", 10, 2)
text(585, 300, "WeAct BlackPill F411CE", "#29d3d3", 20, "middle", "bold", mono=True)
text(585, 325, "USB-C بالا · ردیف راست=j · ردیف چپ=c", DIM, 15, "middle")

BP_RIGHT = {
    1: ("5V", C["5v"]), 2: ("GND", C["gnd"]), 3: ("3V3", C["3v3"]),
    4: ("PB10 BUZZ", C["buzz"]), 9: ("PA6 GATE", C["gate"]),
    10: ("PA5 ANGLE", C["angle"]), 11: ("PA4 BAT", C["bat"]),
    12: ("PA3 RX", C["uart"]), 13: ("PA2 TX", C["uart"]),
    14: ("PA1 SIG", C["sig"]), 19: ("PC13 LED", C["led"]),
}
BP_LEFT = {18: ("5V", C["5v"]), 19: ("GND", C["gnd"]), 20: ("3V3", C["3v3"])}

for i in range(1, 21):
    x = X(i + 4)   # pin1 at row5
    lab, col = BP_RIGHT.get(i, ("NC", DIM))
    hole(x, Y_UP["f"], col, f"f{i+4}:{lab}", 6)
    lab2, col2 = BP_LEFT.get(i, ("NC", DIM))
    hole(x, Y_LO["c"], col2, f"c{i+4}:{lab2}", 6)

# ---------------------------------------------------------------- ESP32 module
rect(1150, 235, 330, 210, "#0d2230", "#29d3d3", 10, 2)
text(1315, 265, "ESP32-C6-LCD-1.47", "#29d3d3", 19, "middle", "bold", mono=True)
text(1315, 295, "ST7789 172×320", DIM, 15, "middle", mono=True)
text(1315, 320, "AP FLEZJOO-17", DIM, 15, "middle", mono=True)
ESP = [(35, "5V", C["5v"]), (36, "GND", C["gnd"]),
       (37, "TXD16", C["uart"]), (38, "RXD17", C["uart"])]
for i, (row, lab, col) in enumerate(ESP):
    x = X(row)
    hole(x, Y_UP["j"], col, f"j{row}:{lab}", 7)

# ---------------------------------------------------------------- components on board
def block(x, y, w, h, name, sub, color):
    rect(x, y, w, h, PANEL2, color, 7, 2)
    text(x + w / 2, y + 24, name, color, 16, "middle", "bold", mono=True)
    text(x + w / 2, y + 46, sub, DIM, 13, "middle", mono=True)

# buck
block(900, 500, 150, 120, "BUCK 5V", "J8  IN/OUT/GND", C["5v"])
hole(X(26), Y_LO["a"], C["vbat"], "a26 VBAT", 6)
hole(X(27), Y_LO["a"], C["gnd"], "a27 GND", 6)
hole(X(26), Y_LO["b"], C["5v"], "b26 +5V", 6)

# buzzer / led in free lower holes
block(300, 485, 120, 90, "BUZZER", "via NPN", C["buzz"])
hole(X(6), Y_LO["a"], C["buzz"], "a6 BASE", 6)
hole(X(6), Y_LO["b"], C["vbat"], "b6 VBAT", 6)
hole(X(6), Y_LO["c"], C["gnd"], "c6 GND", 6)
block(450, 485, 110, 90, "LED+R4", "1k", C["led"])
hole(X(10), Y_LO["e"], C["led"], "e10 LED", 6)
hole(X(10), Y_LO["d"], C["3v3"], "d10 3V3", 6)

# Q1 and snubber
block(1080, 500, 150, 120, "Q1 IRF840", "G / D / S", C["sw"])
hole(X(32), Y_LO["c"], C["gate"], "c32 GATE", 6)
hole(X(33), Y_LO["d"], C["sw"], "d33 SW", 6)
hole(X(34), Y_LO["e"], C["gnd"], "e34 GND", 6)
block(1250, 500, 120, 90, "D1 TVS", "18V", C["sw"])
block(1380, 500, 120, 90, "C1 SNUB", "4n7 1kV", C["vbat"])

# U1 gate driver
block(1520, 485, 170, 130, "U1 TC4420", "IN / OUT / VDD / GND", C["gate"])
hole(X(40), Y_LO["a"], C["gate"], "a40 IN", 6)
hole(X(42), Y_LO["a"], C["gate"], "a42 OUT", 6)
hole(X(39), Y_LO["a"], C["vbat"], "a39 VDD", 6)
hole(X(44), Y_LO["a"], C["gnd"], "a44 GND", 6)
hole(X(45), Y_LO["b"], C["gate"], "b45 R1", 6)

# U2 AFE
block(1690, 485, 160, 130, "U2 MCP6002", "3V3 rail-to-rail", C["sig"])
hole(X(48), Y_LO["a"], C["sig"], "a48 OUT", 6)
hole(X(49), Y_LO["a"], C["sig"], "a49 IN", 6)
hole(X(50), Y_LO["a"], C["gnd"], "a50 GND", 6)
hole(X(52), Y_LO["a"], C["3v3"], "a52 3V3", 6)

# divider + pot
block(1860, 485, 120, 90, "R2/R3", "22k/4k7", C["bat"])
hole(X(54), Y_LO["b"], C["bat"], "b54 BAT_S", 6)
block(1990, 485, 120, 90, "POT 10k", "360° ANGLE", C["angle"])
hole(X(57), Y_LO["d"], C["5v"], "d57 5V", 6)
hole(X(58), Y_LO["d"], C["angle"], "d58 WIPER", 6)
hole(X(59), Y_LO["d"], C["gnd"], "d59 GND", 6)

# ---------------------------------------------------------------- wires
# power rails to modules
wire([(X(26), Y_LO["b"]), (X(26), 240), (X(5), 240), (X(5), Y_UP["f"])],
     C["5v"], 6, "+5V → BlackPill 5V", (X(15), 232))
wire([(X(26), 240), (X(35), 240), (X(35), Y_UP["j"])], C["5v"], 5, "+5V → ESP", (X(30), 232))
wire([(X(27), Y_LO["a"]), (X(27), 265), (X(2), 265), (X(2), Y_UP["f"])], C["gnd"], 5)
wire([(X(36), Y_UP["j"]), (X(36), 265), (X(27), 265)], C["gnd"], 5)
wire([(X(26), Y_LO["a"]), (X(26), 680), (X(33), 680), (X(33), Y_LO["d"])],
     C["vbat"], 6, "VBAT → Q1 Drain / snubber", (X(29), 672))
wire([(X(26), 680), (X(6), 680), (X(6), Y_LO["b"])], C["vbat"], 5, "VBAT → بیزر", (X(14), 672))
wire([(X(39), Y_LO["a"]), (X(39), 680)], C["vbat"], 5, "VDD درایور = 12V", (X(37), 672))

# 3V3 from BlackPill to U2
wire([(X(3), Y_UP["f"]), (X(3), 285), (X(52), 285), (X(52), Y_LO["a"])],
     C["3v3"], 5, "3V3 → U2", (X(28), 278))
wire([(X(10), Y_LO["d"]), (X(52), 285)], C["3v3"], 3, dash="8 6")

# TX gate chain
wire([(X(13), Y_UP["f"]), (X(13), 460), (X(40), 460), (X(40), Y_LO["a"])],
     C["gate"], 6, "PA6 → U1 IN", (X(26), 452))
wire([(X(42), Y_LO["a"]), (X(42), 490), (X(45), 490), (X(45), Y_LO["b"]),
      (X(45), 495), (X(32), 495), (X(32), Y_LO["c"])],
     C["gate"], 6, "U1 OUT → R1 → Q1 G", (X(38), 488))
wire([(X(33), Y_LO["d"]), (X(35), Y_LO["d"]), (X(35), Y_LO["d"])], C["sw"], 5)
wire([(X(33), Y_LO["d"]), (X(33), 660), (X(34), 660), (X(34), Y_LO["e"])], C["gnd"], 5)

# UART: PA2 -> ESP RXD17, PA3 <- ESP TXD16
wire([(X(17), Y_UP["f"]), (X(17), 440), (X(38), 440), (X(38), Y_UP["j"])],
     C["uart"], 6, "PA2 TX → j38 RXD", (X(27), 432))
wire([(X(16), Y_UP["f"]), (X(16), 415), (X(37), 415), (X(37), Y_UP["j"])],
     C["uart"], 5, "PA3 RX ← j37 TXD", (X(28), 407), dash="10 8")

# SIG / BAT / ANGLE
wire([(X(48), Y_LO["a"]), (X(48), 480), (X(18), 480), (X(18), Y_UP["f"])],
     C["sig"], 6, "U2 OUT → PA1", (X(32), 472))
wire([(X(54), Y_LO["b"]), (X(54), 470), (X(15), 470), (X(15), Y_UP["f"])],
     C["bat"], 5, "BAT_SENSE → PA4", (X(34), 462))
wire([(X(58), Y_LO["d"]), (X(58), 450), (X(14), 450), (X(14), Y_UP["f"])],
     C["angle"], 5, "POT WIPER → PA5", (X(36), 442))
wire([(X(49), Y_LO["a"]), (X(49), 620), (X(49), 640)], C["sig"], 4, "J9 → U2 IN", (X(49), 615))

# buzzer & LED
wire([(X(8), Y_UP["f"]), (X(8), 485), (X(6), 485), (X(6), Y_LO["a"])],
     C["buzz"], 5, "PB10 → NPN", (X(7), 477))
wire([(X(23), Y_UP["f"]), (X(23), 500), (X(10), 500), (X(10), Y_LO["e"])],
     C["led"], 4, "PC13 → LED", (X(16), 492))

# ---------------------------------------------------------------- side legend
rect(2050, 210, 480, 1110, PANEL, LINE, 14)
text(2080, 250, "راهنما و نکات", "#29d3d3", 26, weight="bold")
legend = [
    ("vbat", "VBAT 12V", "باتری → D2 → ردیف بالای قرمز"),
    ("gnd", "GND", "هر دو ریل آبی + تمام GNDها"),
    ("5v", "+5V", "باک → ریل قرمز بالا → 5V دو ماژول"),
    ("3v3", "+3V3", "BlackPill 3V3 → U2 (ADC فقط 3.3V)"),
    ("gate", "TX_GATE", "PA6 → U1 → R1 → گیت IRF840"),
    ("sw", "SW", "کویل ↔ Drain + TVS + C1"),
    ("sig", "SIG", "J9 → U2 OUT → PA1"),
    ("bat", "BAT_SENSE", "R2/R3 → PA4"),
    ("angle", "ANGLE", "پتانسیومتر → PA5"),
    ("uart", "UART", "PA2→RXD17 / PA3←TXD16"),
    ("buzz", "BUZZ", "PB10 → NPN → بیزر"),
    ("led", "LED", "PC13 → R4 → LED"),
]
for i, (key, name, desc) in enumerate(legend):
    y = 290 + i * 62
    rect(2080, y - 18, 22, 22, C[key], C[key], 4, 1)
    text(2115, y, name, C[key], 17, mono=True, weight="bold")
    text(2115, y + 22, desc, DIM, 14)

notes = [
    "نحوه خواندن تصویر:",
    "• مثال f13 یعنی سوراخ ردیف 13 در ردیف بالایی (f).",
    "• مثال c32 یعنی سوراخ ردیف 32 در ردیف پایینی (c).",
    "• پنج سوراخ همنام در یک ردیف (a..e یا f..j) با هم متصلاند.",
    "• ردیفهای بالا و پایین با همان شماره، روبهروی هماند.",
    "",
    "هشدارها:",
    "1) GND دو ماژول، باتری و buck حتماً مشترک شود.",
    "2) PA0 دکمه onboard است؛ ADCها PA1/PA4/PA5اند.",
    "3) گیت IRF840 را مستقیم از MCU تغذیه نکنید.",
    "4) ESP32 را دور از کویل قرار دهید.",
]
for i, s in enumerate(notes):
    text(2080, 1050 + i * 30, s, TXT if i in (0, 6) else DIM, 16,
         weight="bold" if i in (0, 6) else "normal")

# ---------------------------------------------------------------- wiring order panel
rect(120, 780, 1900, 520, PANEL, LINE, 14)
text(160, 830, "ترتیب پیشنهادی سیمکشی", "#29d3d3", 28, weight="bold")
steps = [
    "۱) ریلها را بکشید: بالا قرمز = +5V، بالا آبی = GND، پایین قرمز = VBAT، پایین آبی = GND.",
    "۲) ماژول buck را در ردیف ۲۶ بگذارید: خروجی 5V را به ریل قرمز بالا، GND را به ریل آبی و ورودی VBAT را به ریل قرمز پایین وصل کنید.",
    "۳) BlackPill را طوری قرار دهید که ردیف راست آن روی f5…f24 و ردیف چپ آن روی c5…c24 بیفتد (فاصله ۹ سوراخ = 22.86mm).",
    "۴) ESP32-C6LCD را با چهار پایه 5V/GND/TXD/RXD روی j35…j38 قرار دهید؛ TXD→PA3 و RXD←PA2.",
    "۵) مدار قدرت: VBAT → D2 → کویل → SW → Drain/Q1؛ TVS و C1 را بین SW و GND/VBAT بگذارید؛ خروجی U1 از R1 10Ω به گیت Q1.",
    "۶) مدار آنالوگ و سنسورها: J9→U2(3V3)→PA1، R2/R3→PA4، پتانسیومتر 360°→PA5، PB10→بیزر و PC13→LED.",
    "۷) آخر از همه برق را وصل کنید و با مولتیمتر چک کنید که بین GND دو ماژول و ریلها اتصال کوتاه وجود ندارد.",
]
for i, st in enumerate(steps):
    text(160, 880 + i * 56, st, TXT if i == 0 else DIM, 18, weight="bold" if i == 0 else "normal")

add("</svg>")
svg_path = OUT / "wiring_v17_breadboard.svg"
svg_path.write_text("\n".join(svg), encoding="utf-8")
print(f"wrote {svg_path}")
