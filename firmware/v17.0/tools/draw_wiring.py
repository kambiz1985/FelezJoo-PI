#!/usr/bin/env python3
"""Draw a colour wiring map for the direct-wired (no new PCB) v17 build.

Output:
  firmware/v17.0/docs/wiring_v17_direct.svg
  firmware/v17.0/docs/wiring_v17_direct.png   (rendered with sharp)

Run:
  python3 firmware/v17.0/tools/draw_wiring.py
  cd /tmp/svgrender && node -e "require('sharp')('<svg path>').png().toFile('<png path>')"
"""
from html import escape
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "docs"
OUT.mkdir(exist_ok=True)

W, H = 2400, 1750
BG = "#071018"
PANEL = "#0d1b26"
PANEL2 = "#112533"
LINE = "#1d3a4d"
TXT = "#e6f2f7"
DIM = "#8aa9ba"

C = {
    "vbat": "#ff5d5d",
    "gnd": "#9aa9b3",
    "5v": "#ff8f3f",
    "3v3": "#5aa9ff",
    "gate": "#ff9f43",
    "sig": "#46e08a",
    "bat": "#ffd45c",
    "angle": "#b98cff",
    "uart": "#29d3d3",
    "buzz": "#ff77c8",
    "sw": "#ff5da2",
}

svg: list[str] = []


def add(s: str):
    svg.append(s)


def rect(x, y, w, h, fill=PANEL, stroke=LINE, rx=14, width=2):
    add(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{rx}" '
        f'fill="{fill}" stroke="{stroke}" stroke-width="{width}"/>')


def text(x, y, s, fill=TXT, size=20, anchor="start", weight="normal", mono=False):
    fam = "monospace" if mono else "sans-serif"
    add(f'<text x="{x}" y="{y}" fill="{fill}" font-family="{fam}" font-size="{size}" '
        f'font-weight="{weight}" text-anchor="{anchor}">{escape(str(s))}</text>')


def line(x1, y1, x2, y2, color, width=4, dash=None, opacity=1):
    d = f' stroke-dasharray="{dash}"' if dash else ""
    add(f'<line x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" stroke="{color}" '
        f'stroke-width="{width}" stroke-linecap="round" stroke-linejoin="round" '
        f'opacity="{opacity}"{d}/>')


def poly(points, color, width=5, label=None, label_pos=None, dash=None):
    d = " ".join(f"{'M' if i == 0 else 'L'}{x},{y}" for i, (x, y) in enumerate(points))
    da = f' stroke-dasharray="{dash}"' if dash else ""
    add(f'<path d="{d}" fill="none" stroke="{color}" stroke-width="{width}" '
        f'stroke-linecap="round" stroke-linejoin="round"{da}/>')
    if label:
        lx, ly = label_pos or points[len(points) // 2]
        rect(lx - 4, ly - 22, max(70, len(label) * 11 + 14), 26, BG, color, 6, 1.5)
        text(lx + 3, ly - 4, label, color, 16, weight="bold", mono=True)


def circle(x, y, r, fill=BG, stroke=TXT, width=2):
    add(f'<circle cx="{x}" cy="{y}" r="{r}" fill="{fill}" stroke="{stroke}" stroke-width="{width}"/>')


def pin(x, y, label, color=None, anchor="start", dx=12):
    circle(x, y, 7, BG, color or DIM, 2.5)
    text(x + dx, y + 6, label, color or DIM, 16, anchor=anchor, mono=True)


def chip(x, y, w, h, name, pins_left, pins_right):
    rect(x, y, w, h, PANEL2, TXT, 8, 2)
    text(x + w / 2, y + 28, name, TXT, 18, "middle", "bold", mono=True)
    n = max(len(pins_left), len(pins_right))
    for i in range(n):
        py = y + 52 + i * 26
        if i < len(pins_left):
            pin(x, py, str(pins_left[i]), DIM, "end", -12)
        if i < len(pins_right):
            pin(x + w, py, str(pins_right[i]), DIM, "start", 12)


def title(x, y, s, color="#29d3d3"):
    text(x, y, s, color, 26, weight="bold")


# ---------------------------------------------------------------- canvas
add(f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}">')
rect(0, 0, W, H, BG, BG, 0, 0)
text(70, 70, "فلزجو PI v17 — اتصال مستقیم روی ماژولهای توسعه (بدون PCB جدید)", TXT, 38, weight="bold")
text(70, 105, "Direct-wiring map · BlackPill F411 + ESP32-C6-LCD-1.47 · رنگها مطابق نتهای بورد v17", DIM, 22)

# ---------------------------------------------------------------- buses (behind panels)
# power / ground buses drawn first so component wires overlay them
poly([(140, 860), (2050, 860)], C["vbat"], 6, "VBAT 12V", (300, 845))
poly([(140, 1170), (2200, 1170)], C["gnd"], 6, "GND (اتصال مشترک)", (700, 1155))
poly([(580, 930), (580, 820), (1720, 820)], C["5v"], 6, "+5V buck", (900, 805))
poly([(600, 298), (700, 298), (700, 800), (1630, 800)], C["3v3"], 5, "+3V3 (از BlackPill)", (1050, 785))

# ---------------------------------------------------------------- BlackPill panel
rect(70, 140, 660, 650, PANEL, LINE, 16)
title(100, 180, "ماژول WeAct BlackPill F411CE")
rect(140, 210, 520, 550, "#0a1720", "#2a5a70", 10, 2)
text(400, 245, "USB-C", DIM, 16, "middle", mono=True)

RIGHT = {
    1: ("5V", "#ff8f3f"), 2: ("GND", C["gnd"]), 3: ("3V3", C["3v3"]),
    4: ("PB10 / BUZZ", C["buzz"]),
    9: ("PA6 / TX_GATE_IN", C["gate"]), 10: ("PA5 / ANGLE", C["angle"]),
    11: ("PA4 / BAT_SENSE", C["bat"]), 12: ("PA3 / UART_RX", C["uart"]),
    13: ("PA2 / UART_TX", C["uart"]), 14: ("PA1 / SIG", C["sig"]),
    19: ("PC13 / LED", "#7CFC9B"), 20: ("VBAT (NC)", DIM),
}
LEFT_USED = {18: ("5V", "#ff8f3f"), 19: ("GND", C["gnd"]), 20: ("3V3", C["3v3"])}

y0, pitch = 280, 24
for i in range(1, 21):
    y = y0 + (i - 1) * pitch
    # right row pins
    lab, col = RIGHT.get(i, ("—", DIM))
    pin(600, y, f"{i:02d} {lab}", col, "start", 14)
    # left row pins
    lab2, col2 = LEFT_USED.get(i, ("NC", DIM))
    pin(180, y, f"{i:02d} {lab2}", col2, "end", -14)

text(390, 770, "ردیف راست (A6,A5,A4,A3,A2,A1,…) همانی است که در کد v17 استفاده میشود", DIM, 16, "middle")

# ---------------------------------------------------------------- ESP32 panel
rect(1660, 140, 680, 650, PANEL, LINE, 16)
title(1690, 180, "ماژول Waveshare ESP32-C6-LCD-1.47")
rect(1700, 210, 600, 470, "#0a1720", "#2a5a70", 10, 2)
text(2000, 245, "ESP32-C6 + ST7789 172×320", DIM, 18, "middle", mono=True)
rect(1760, 270, 250, 340, "#06121a", "#29d3d3", 8, 2)
text(1885, 430, "LCD 1.47\"", "#29d3d3", 26, "middle", mono=True)
text(1885, 465, "172 × 320", DIM, 18, "middle", mono=True)

for k, (name, col, x) in enumerate([
    ("5V", "#ff8f3f", 1740), ("GND", C["gnd"], 1820),
    ("TXD GPIO16", C["uart"], 1900), ("RXD GPIO17", C["uart"], 1980),
]):
    pin(x, 610, "", col, "middle", 0)
    text(x, 645, name, col, 15, "middle", mono=True)

text(2040, 290, "پینهای LCD روی ماژول:", TXT, 17, weight="bold")
for i, s in enumerate(["MOSI  = GPIO6", "SCLK  = GPIO7", "LCD_CS= GPIO14",
                       "LCD_DC= GPIO15", "LCD_RST=GPIO21", "LCD_BL =GPIO22"]):
    text(2040, 325 + i * 28, s, DIM, 16, mono=True)
text(2040, 520, "RF: WiFi AP  FLEZJOO-17", "#29d3d3", 17, mono=True)
text(2040, 552, "IP: 192.168.4.1", "#29d3d3", 17, mono=True)
text(2040, 600, "TXD → RXD و RXD ← TXD", C["uart"], 16)

# ---------------------------------------------------------------- external panels
rect(70, 830, 720, 350, PANEL, LINE)
title(100, 870, "۱) تغذیه و کویل ولتاژ بالا")
# battery
rect(110, 910, 130, 70, PANEL2, DIM, 8)
line(125, 930, 125, 960, C["vbat"], 6); line(145, 925, 145, 965, C["vbat"], 3)
line(175, 930, 175, 960, C["gnd"], 6); line(195, 925, 195, 965, C["gnd"], 3)
text(175, 995, "BAT 12V", DIM, 16, "middle", mono=True)
# diode / buck
rect(300, 900, 120, 60, PANEL2, C["vbat"], 8)
text(360, 935, "D2 1N5408", C["vbat"], 15, "middle", mono=True)
rect(490, 900, 150, 70, PANEL2, C["5v"], 8)
text(565, 935, "J8  BUCK 5V", C["5v"], 16, "middle", mono=True)
text(565, 960, "IN / OUT / GND", DIM, 13, "middle", mono=True)
# coil
rect(110, 1020, 150, 80, PANEL2, C["vbat"], 8)
text(185, 1060, "J1  COIL", TXT, 18, "middle", mono=True)
pin(185, 1090, "SW", C["sw"], "middle", 0)
# Q1
rect(370, 1020, 180, 80, PANEL2, TXT, 8)
text(460, 1050, "Q1 IRF840", TXT, 17, "middle", mono=True)
for x, lab in [(400, "G"), (460, "D"), (520, "S")]:
    pin(460 - 60 + (x - 400), 1090, lab, C["gate"] if lab == "G" else (C["sw"] if lab == "D" else C["gnd"]), "middle", 0)
# TVS + snubber + bulk
rect(610, 1030, 140, 50, PANEL2, C["sw"], 8)
text(680, 1060, "D1 TVS 18V", C["sw"], 14, "middle", mono=True)
rect(610, 1090, 140, 50, PANEL2, C["vbat"], 8)
text(680, 1120, "C1 4n7/1kV", C["vbat"], 14, "middle", mono=True)
rect(300, 1090, 140, 50, PANEL2, C["vbat"], 8)
text(370, 1120, "C2 470uF", C["vbat"], 14, "middle", mono=True)

rect(830, 830, 620, 350, PANEL, LINE)
title(860, 870, "۲) درایور گیت")
chip(900, 900, 100, 210, "U1 TC4420", ["NC", "IN", "GND", "GND"], ["NC", "VDD", "OUT", "VDD"])
rect(1140, 920, 130, 60, PANEL2, C["gate"], 8)
text(1205, 955, "R1 10R", C["gate"], 16, "middle", mono=True)
text(1130, 1040, "VDD = VBAT (12V)", C["vbat"], 17, mono=True)
text(1130, 1070, "MCU چنین مستقیم gate نزند!", C["gate"], 17)

rect(1490, 830, 850, 350, PANEL, LINE)
title(1520, 870, "۳) آپ امپ، تقسیم باتری و زاویه")
chip(1560, 900, 100, 210, "U2 MCP6002", ["OUT→PA1", "GND", "AFE_IN", "GND"], ["AFE_IN", "NC", "OUT", "3V3"])
rect(1560, 1080, 150, 60, PANEL2, C["sig"], 8)
text(1635, 1115, "J9 SENSE COIL", C["sig"], 14, "middle", mono=True)
rect(1840, 900, 130, 50, PANEL2, C["bat"], 8)
text(1905, 930, "R2 22k", C["bat"], 15, "middle", mono=True)
rect(1840, 960, 130, 50, PANEL2, C["bat"], 8)
text(1905, 990, "R3 4k7", C["bat"], 15, "middle", mono=True)
rect(1840, 1055, 170, 60, PANEL2, C["angle"], 8)
text(1925, 1090, "J7 POT 10k / 360°", C["angle"], 14, "middle", mono=True)
text(1925, 1130, "5V — WIPER — GND", DIM, 14, "middle", mono=True)
text(1700, 1150, "U2 تغذیه 3V3 است؛ ورودی حتماً clamp شود", DIM, 15)

rect(70, 1230, 2270, 450, PANEL, LINE)
title(100, 1270, "۴) بیزر، LED، راهنمای رنگها و نکات")
# buzzer
rect(110, 1310, 380, 120, PANEL2, C["buzz"], 8)
text(300, 1345, "PB10 → 1k → NPN (2N2222)", C["buzz"], 17, "middle", mono=True)
text(300, 1375, "Buzzer → VBAT  |  Emitter → GND", DIM, 16, "middle", mono=True)
text(300, 1405, " collector → buzzer", DIM, 15, "middle", mono=True)
# led
rect(520, 1310, 300, 120, PANEL2, "#7CFC9B", 8)
text(670, 1345, "PC13 → LED → R4 1k → 3V3", "#7CFC9B", 16, "middle", mono=True)
text(670, 1380, "LED روی ماژول BlackPill هم هست", DIM, 15, "middle", mono=True)

legend = [
    ("vbat", "VBAT 12V", "باتری → D2 → کویل/باک/درایور"),
    ("gnd", "GND", "همه ماژولها حتماً به هم وصل شوند"),
    ("5v", "+5V", "خروجی buck → BlackPill 5V + ESP 5V"),
    ("3v3", "+3V3", "BlackPill 3V3 → U2 و R4 (ADC فقط 3.3V)"),
    ("gate", "TX_GATE", "PA6 → U1 IN؛ U1 OUT → R1 → Q1 G"),
    ("sw", "SW", "کویل ↔ Q1 Drain + TVS + اسنابر"),
    ("sig", "SIG", "J9 → U2 OUT → PA1"),
    ("bat", "BAT_SENSE", "R2/R3 → PA4"),
    ("angle", "ANGLE", "پتانسیومتر 360° → PA5"),
    ("uart", "UART", "PA2 ↔ ESP RXD(GPIO17) / PA3 ↔ TXD(GPIO16)"),
    ("buzz", "BUZZ", "PB10 → ترانزیستور → بیزر"),
]
for i, (key, name, desc) in enumerate(legend):
    col = i % 3
    row = i // 3
    x = 900 + col * 470
    y = 1315 + row * 48
    rect(x, y - 18, 20, 20, C[key], C[key], 4, 1)
    text(x + 30, y, name, C[key], 17, mono=True, weight="bold")
    text(x + 30, y + 20, desc, DIM, 13)

text(100, 1505, "نکات حیاتی:", TXT, 22, weight="bold")
notes = [
    "۱) GND ماژولها، باتری، کویل و آپ امپ حتماً به یک نقطه مشترک وصل شوند؛ در غیر اینصورت ADC و UART نویز میگیرند.",
    "۲) پایه PA0 دکمه onboard است و نباید بهعنوان ADC استفاده شود. ADCها PA1/PA4/PA5اند و فقط 3.3V تحمل میکنند.",
    "۳) IRF840 gate خود مستقیم از PA6 تغذیه نکنید؛ حتماً TC4420 + R1 10R بگذارید.",
    "۴) ESP32-C6LCD را دور از کویل نصب کنید و تغذیهاش را با 100nF + فریت جدا کنید.",
    "۵) اسکن سهبعدی واقعی فقط با پتانسیومتر/انکودر متصل به PA5 معنا دارد؛ بدون آن فقط جارو ساده است.",
]
for i, s in enumerate(notes):
    text(100, 1540 + i * 32, s, DIM, 18)

# ---------------------------------------------------------------- wires
# VBAT branches
for x in [140, 380, 520, 1850, 680, 320, 970]:
    if x == 140:
        poly([(140, 900), (140, 860)], C["vbat"], 5)
    elif x == 380:
        poly([(440, 900), (440, 860)], C["vbat"], 5)  # D2 out ~440
    elif x == 520:
        poly([(520, 900), (520, 860)], C["vbat"], 5)
    elif x == 1850:
        poly([(1850, 900), (1850, 860)], C["vbat"], 5)
    elif x == 680:
        poly([(680, 1090), (680, 860)], C["vbat"], 5)
    elif x == 320:
        poly([(320, 1090), (320, 860)], C["vbat"], 5)
    else:
        poly([(1000, 900), (1000, 860)], C["vbat"], 5)
poly([(660, 860), (660, 1050), (680, 1050)], C["vbat"], 5)

# GND branches
for pts in [
    [(600, 274), (640, 274), (640, 1170)],
    [(1800, 610), (1800, 1170)],
    [(900, 952), (900, 1170)],
    [(1560, 952), (1560, 1170)],
    [(520, 1090), (520, 1170)],
    [(680, 1080), (680, 1170)],
    [(1990, 1085), (1990, 1170)],
    [(1905, 985), (1905, 1170)],
    [(565, 970), (565, 1170)],
    [(175, 960), (175, 1170)],
]:
    poly(pts, C["gnd"], 4)

# +5V to modules
poly([(565, 930), (565, 820), (600, 820), (600, 280)], C["5v"], 6, "+5V → BP", (720, 810))
poly([(565, 820), (1740, 820), (1740, 610)], C["5v"], 6, "+5V → ESP", (1250, 810))

# +3V3 to U2
poly([(600, 328), (700, 328), (700, 800), (1660, 800), (1660, 900)], C["3v3"], 5)

# TX gate
poly([(600, 448), (760, 448), (760, 880), (900, 880), (900, 924)], C["gate"], 6, "PA6 → U1 IN", (790, 870))
poly([(1000, 924), (1140, 924)], C["gate"], 6)
poly([(1270, 924), (1270, 1010), (400, 1010), (400, 1090)], C["gate"], 6, "U1 OUT → R1 → Q1 G", (850, 1000))
# SW node
poly([(185, 1090), (185, 1060), (460, 1060), (460, 1090)], C["sw"], 6, "SW node", (330, 1045))
poly([(680, 1030), (680, 1060), (460, 1060)], C["sw"], 5)

# UART
poly([(600, 538), (760, 538), (760, 760), (1980, 760), (1980, 610)], C["uart"], 6, "PA2 TX → ESP RXD", (1150, 745))
poly([(600, 514), (790, 514), (790, 790), (1900, 790), (1900, 610)], C["uart"], 5, "PA3 RX ← ESP TXD", (1300, 775), dash="10 8")

# SIG
poly([(1560, 900), (1490, 900), (1490, 700), (600, 700), (600, 562)], C["sig"], 6, "U2 OUT → PA1", (1050, 685))
poly([(1635, 1140), (1635, 960), (1660, 960)], C["sig"], 5, "J9 → U2 IN", (1650, 1030))

# BAT_SENSE
poly([(1970, 900), (1970, 960), (1970, 730), (600, 730), (600, 490)], C["bat"], 5, "R2/R3 → PA4", (1250, 715))

# ANGLE
poly([(1925, 1055), (1925, 705), (600, 705), (600, 466)], C["angle"], 5, "POT WIPER → PA5", (1200, 695))

# BUZZ + LED
poly([(600, 328), (700, 328), (700, 1280), (110, 1280), (110, 1340), (180, 1340)], C["buzz"], 5, "PB10 → NPN → Buzzer", (430, 1270))
poly([(600, 682), (700, 682), (700, 1360), (670, 1360)], "#7CFC9B", 4, "PC13 → LED", (720, 1350))

add("</svg>")

svg_path = OUT / "wiring_v17_direct.svg"
svg_path.write_text("\n".join(svg), encoding="utf-8")
print(f"wrote {svg_path}")
