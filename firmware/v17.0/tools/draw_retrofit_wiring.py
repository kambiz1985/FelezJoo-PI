#!/usr/bin/env python3
"""Draw the CORRECTED coloured retrofit wiring map:
old FelezJoo PI (ATmega328P) 18 V board -> WeAct BlackPill F411 + ESP32-C6-LCD-1.47.

The original attachment wired signals to BlackPill pins that do NOT match the
v17 firmware (analogue -> PA0, battery -> PA1, TX gate -> PA8, buzzer -> PA6,
D-pad on PB12..15, UART on "GP2/GP3", no angle potentiometer). This script
draws the reviewed, firmware-accurate map instead:

  signal -> PA1  |  battery -> PA4  |  angle pot -> PA5
  pulse  -> PA6 (TIM3_CH1)  |  buzzer -> PB10 (TIM2_CH3)
  UART   -> PA2/PA3 (TX=GPIO16 -> PA3, RX=GPIO17 <- PA2, 921600 8N1)
  key OK -> parallel with onboard KEY on PA0 (optional, active LOW)
  D-pad  -> not supported by the v17 firmware (left unconnected)

Output: docs/wiring_v17_retrofit.png (+ .jpg and .pdf) — light infographic
style on purpose, matching the attached diagram it replaces.

Run:  python3 firmware/v17.0/tools/draw_retrofit_wiring.py
Requires: pillow, arabic-reshaper, python-bidi. Fonts: tools/fonts/Vazirmatn-*.ttf
(OFL licensed, see tools/fonts/OFL.txt). Falls back to DejaVu if missing.
"""

import math
from pathlib import Path

import arabic_reshaper
from bidi.algorithm import get_display
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
OUT_PNG = ROOT / "docs" / "wiring_v17_retrofit.png"
OUT_JPG = ROOT / "docs" / "wiring_v17_retrofit.jpg"
OUT_PDF = ROOT / "docs" / "wiring_v17_retrofit.pdf"
FONT_DIR = Path(__file__).resolve().parent / "fonts"

W, H = 2600, 1780
BG = "#f2eee1"                # warm paper
PANEL = "#fffdf4"             # warm near-white panel
PANEL_EDGE = "#d9d2bf"
INK = "#20313f"               # dark slate text
DIM = "#5f6f7a"               # secondary text
NAVY = "#16283e"              # BlackPill body
NAVY_EDGE = "#0d1a29"
BAND = "#101f30"              # board header band
PURPLE = "#241a3d"            # ESP32 body
PURPLE_EDGE = "#4c3a78"
PURPLE_BAND = "#33254f"

C = {
    "sig": "#f2994a",     # orange  - analogue
    "bat": "#eab308",     # yellow  - battery
    "angle": "#a78bfa",   # violet  - 360 deg pot
    "gate": "#ef4444",    # red     - TX gate
    "buzz": "#ec4899",    # pink    - buzzer
    "key": "#14b8a6",     # teal    - OK key
    "uart": "#22c55e",    # green   - UART
    "gnd": "#1f2937",     # near-black
    "v5": "#e2483d",      # 5 V red
    "nc": "#9ca3af",      # grey    - not connected
}

_resh = arabic_reshaper.ArabicReshaper()
_font_cache = {}


def font(name, size):
    key = (name, size)
    if key not in _font_cache:
        cand = FONT_DIR / f"Vazirmatn-{name}.ttf"
        if not cand.exists():
            cand = Path("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")
        _font_cache[key] = ImageFont.truetype(str(cand), size)
    return _font_cache[key]


def fa(s):
    return get_display(_resh.reshape(str(s)))


def text(d, x, y, s, fnt, fill=INK, anchor="la"):
    d.text((x, y), fa(s), font=fnt, fill=fill, anchor=anchor)


def text_ltr(d, x, y, s, fnt, fill=INK, anchor="la"):
    d.text((x, y), str(s), font=fnt, fill=fill, anchor=anchor)


def wrap_fa(d, s, fnt, max_w):
    words = str(s).split()
    lines, cur = [], ""
    for w_ in words:
        trial = (cur + " " + w_).strip()
        if d.textlength(fa(trial), font=fnt) <= max_w or not cur:
            cur = trial
        else:
            lines.append(cur)
            cur = w_
    if cur:
        lines.append(cur)
    return lines


def rrect(d, box, radius, fill=None, outline=None, width=2):
    d.rounded_rectangle(box, radius=radius, fill=fill, outline=outline, width=width)


def dot(d, x, y, r, fill):
    d.ellipse((x - r, y - r, x + r, y + r), fill=fill, outline="#00000055", width=2)


def dashed_line(d, p0, p1, color, width=5, dash=13, gap=9):
    x0, y0 = p0
    x1, y1 = p1
    dx, dy = x1 - x0, y1 - y0
    dist = math.hypot(dx, dy)
    if dist == 0:
        return
    ux, uy = dx / dist, dy / dist
    t = 0.0
    while t < dist:
        t_end = min(t + dash, dist)
        d.line((x0 + ux * t, y0 + uy * t, x0 + ux * t_end, y0 + uy * t_end),
               fill=color, width=width)
        t = t_end + gap


def wire(d, points, color, width=5, dash=False):
    for i in range(len(points) - 1):
        if dash:
            dashed_line(d, points[i], points[i + 1], color, width)
        else:
            d.line([points[i], points[i + 1]], fill=color, width=width)


img = Image.new("RGB", (W, H), BG)
d = ImageDraw.Draw(img)

F = {
    "title": font("ExtraBold", 35),
    "sub": font("Regular", 19),
    "badge": font("Bold", 15),
    "panel_title": font("Bold", 22),
    "panel_title_sm": font("Bold", 20),
    "chip_1": font("Medium", 15),
    "chip_2": font("Bold", 13),
    "board_title": font("ExtraBold", 28),
    "board_sub": font("Regular", 15),
    "pin": font("Bold", 20),
    "pin_s": font("Regular", 12),
    "esp_title": font("ExtraBold", 22),
    "esp_sub": font("Regular", 13),
    "note": font("Regular", 15),
    "note_b": font("Bold", 15),
    "h": font("Bold", 21),
    "item": font("Regular", 15),
    "item_num": font("Bold", 15),
    "legend": font("Medium", 16),
    "footer": font("Medium", 14),
}

# ============================ header ============================
text(d, W // 2, 22, "نقشه سیم‌کشی (اصلاح‌شده): برد فعلی FelezJoo PI + BlackPill + ESP32-C6-LCD-1.47",
     F["title"], "#16324a", anchor="ma")
text(d, W // 2, 74, "سیم‌کشی از روی سوکت DIP28 برد قدیمی · مطابقت‌داده‌شده با فریمور v17 · مدار آنالوگ و مرحلهٔ TX تغذیه بدون تغییر می‌ماند",
     F["sub"], DIM, anchor="ma")
rrect(d, (W - 338, 26, W - 28, 66), 20, fill="#e3f5e8", outline="#2e9e5b", width=2)
text(d, W - 183, 46, "✔ نسخهٔ اصلاح‌شده (v17)", F["badge"], "#1e7a44", anchor="mm")

# ============================ left panel ============================
rrect(d, (26, 112, 1620, 1370), 18, fill=PANEL, outline=PANEL_EDGE, width=2)
text(d, 1600, 132, "سیم‌کشی (شماره‌ها = پایه‌های سوکت DIP28 روی برد)", F["panel_title"], "#16324a", anchor="ra")

CHIP_X, CHIP_W, CHIP_H, CHIP_GAP = 52, 448, 62, 9
Y0 = 275
PITCH = CHIP_H + CHIP_GAP

nets = [
    ("sig",  "خروجی آنالوگ LF357 (R7/R8) — (PC0) پین ۲۳", "PA1 · ADC1_IN1 · +100nF +2×BAT85", C["sig"]),
    ("bat",  "ولتاژ باتری — محل R19/R20 — (PC1) پین ۲۴",  "PA4 · ADC1_IN4 · +100nF",           C["bat"]),
    ("angle","پتانسیومتر ۱۰K زاویه ۳۶۰° — جدید روی پنل",   "PA5 · ADC1_IN5 · بین 3V3 و GND",    C["angle"]),
    ("gate", "گیت BS170 (T1) — (PB2) پین ۱۶",               "PA6 · TIM3_CH1 · +1K",              C["gate"]),
    ("buzz", "بوق — (BC337 به R18) — (PB3) پین ۱۷",         "PB10 · TIM2_CH3 · +1K",             C["buzz"]),
    ("key",  "کلید OK پنل (اختیاری) — (PB5) پین ۱۹",        "PA0 · موازی KEY خود BlackPill",     C["key"]),
    ("uart1","TXD ماژول ESP32 (GPIO16)",                    "PA3 · USART2_RX · +1K · 921600",    C["uart"]),
    ("uart2","RXD ماژول ESP32 (GPIO17)",                    "PA2 · USART2_TX · +1K",             C["uart"]),
    ("gnd",  "GND (منفی) — (پین ۸ یا ۲۲)",                  "GND مشترک ۱۲V / ۵V / ۳٫۳V",         C["gnd"]),
    ("v5",   "خروجی VCC5 برد — LM2576S-5.0 — پین ۷",        "پس از ۱N5819 → 5V دو ماژول",        C["v5"]),
    ("nc",   "کلیدهای جهتی (PB12–PB15) — پین‌های ۲۵–۲۸",    "در فریمور v17 بی‌استفاده — بدون اتصال", C["nc"]),
]

row_cy = []
for i, (_, l1, l2, color) in enumerate(nets):
    y = Y0 + i * PITCH
    row_cy.append(y + CHIP_H // 2)
    nc = (i == len(nets) - 1)
    if nc:
        # dashed grey border for the unconnected row
        dashed_line(d, (CHIP_X, y), (CHIP_X + CHIP_W, y), C["nc"], 2, 10, 6)
        dashed_line(d, (CHIP_X, y + CHIP_H), (CHIP_X + CHIP_W, y + CHIP_H), C["nc"], 2, 10, 6)
        dashed_line(d, (CHIP_X, y), (CHIP_X, y + CHIP_H), C["nc"], 2, 10, 6)
        dashed_line(d, (CHIP_X + CHIP_W, y), (CHIP_X + CHIP_W, y + CHIP_H), C["nc"], 2, 10, 6)
    else:
        rrect(d, (CHIP_X, y, CHIP_X + CHIP_W, y + CHIP_H), 12,
              fill="#ffffff", outline=color, width=3)
        d.rectangle((CHIP_X + CHIP_W - 9, y + 8, CHIP_X + CHIP_W, y + CHIP_H - 8), fill=color)
    lines = wrap_fa(d, l1, F["chip_1"], CHIP_W - 46)
    lines = lines[:2]
    ty = y + (6 if len(lines) > 1 else 11)
    for ln in lines:
        text(d, CHIP_X + CHIP_W - 20, ty, ln, F["chip_1"], INK, anchor="ra")
        ty += 18
    text(d, CHIP_X + CHIP_W - 20, y + CHIP_H - 6, l2, F["chip_2"], color if not nc else "#6b7280", anchor="rd")

# ---- BlackPill board
BP_X, BP_Y, BP_W, BP_H = 790, 206, 405, 879
rrect(d, (BP_X, BP_Y, BP_X + BP_W, BP_Y + BP_H), 16, fill=NAVY, outline=NAVY_EDGE, width=3)
# header band
d.rectangle((BP_X, BP_Y, BP_X + BP_W, BP_Y + 62), fill=BAND)
rrect(d, (BP_X, BP_Y, BP_X + BP_W, BP_Y + 62), 16, fill=BAND, outline=NAVY_EDGE, width=3)
d.rectangle((BP_X, BP_Y + 34, BP_X + BP_W, BP_Y + 62), fill=BAND)
text(d, BP_X + BP_W // 2, BP_Y + 8, "Black Pill", F["board_title"], "#ffffff", anchor="ma")
text(d, BP_X + BP_W // 2, BP_Y + 40, "WeAct · STM32F411CEU6", F["board_sub"], "#9fc4d8", anchor="ma")

# left-side pins (attach straight to rows 0..5, 8, 9)
left_map = {0: ("PA1", "ADC1_IN1"), 1: ("PA4", "ADC1_IN4"), 2: ("PA5", "ADC1_IN5"),
            3: ("PA6", "TIM3_CH1"), 4: ("PB10", "TIM2_CH3"), 5: ("PA0", "KEY · فعال LOW"),
            8: ("GND", "مشترک"), 9: ("5V", "از LM2576S-5.0")}
for idx, (pin, note) in left_map.items():
    py = row_cy[idx]
    wire(d, [(CHIP_X + CHIP_W, py), (BP_X, py)], nets[idx][3], width=5)
    dot(d, BP_X, py, 7, nets[idx][3])
    text_ltr(d, BP_X + 16, py - 22, pin, F["pin"], "#ffffff")
    text(d, BP_X + 16, py + 2, note, F["pin_s"], "#8fa9b8")

# right-side pins (UART cross + 5V/GND for the ESP32 module)
right_map = {6: ("PA3", "USART2_RX"), 7: ("PA2", "USART2_TX"), 8: ("5V", "ورودی 5V"), 9: ("GND", "مشترک")}
for idx, (pin, note) in right_map.items():
    py = row_cy[idx]
    dot(d, BP_X + BP_W, py, 7, nets[idx][3])
    text_ltr(d, BP_X + BP_W - 16, py - 22, pin, F["pin"], "#ffffff", anchor="ra")
    text(d, BP_X + BP_W - 16, py + 2, note, F["pin_s"], "#8fa9b8", anchor="ra")

# notes inside board bottom
text(d, BP_X + BP_W // 2, BP_Y + BP_H - 118, "کلید OK پنل موازی با KEY خود BlackPill روی PA0", F["pin_s"], "#8fa9b8", anchor="ma")
text(d, BP_X + BP_W // 2, BP_Y + BP_H - 92, "LED وضعیت: PC13 (هنگام اسکن روشن می‌شود)", F["pin_s"], "#8fa9b8", anchor="ma")
rrect(d, (BP_X + 26, BP_Y + BP_H - 66, BP_X + BP_W - 26, BP_Y + BP_H - 14), 10,
      fill="#10301f", outline="#2b6f4a", width=2)
text(d, BP_X + BP_W // 2, BP_Y + BP_H - 40, "3V3: تغذیهٔ آپ‌امپ و پتانسیومتر", F["pin_s"], "#7fe3a3", anchor="mm")

# ---- ESP32-C6-LCD-1.47 module
ESP_X, ESP_Y, ESP_W, ESP_H = 1280, 630, 330, 460
ESP_CX = ESP_X + ESP_W // 2
rrect(d, (ESP_X, ESP_Y, ESP_X + ESP_W, ESP_Y + ESP_H), 16, fill=PURPLE, outline=PURPLE_EDGE, width=3)
d.rectangle((ESP_X, ESP_Y, ESP_X + ESP_W, ESP_Y + 56), fill=PURPLE_BAND)
rrect(d, (ESP_X, ESP_Y, ESP_X + ESP_W, ESP_Y + 56), 16, fill=PURPLE_BAND, outline=PURPLE_EDGE, width=3)
d.rectangle((ESP_X, ESP_Y + 28, ESP_X + ESP_W, ESP_Y + 56), fill=PURPLE_BAND)
text(d, ESP_CX, ESP_Y + 8, "ESP32-C6-LCD-1.47", F["esp_title"], "#efe6ff", anchor="ma")
text(d, ESP_CX, ESP_Y + 33, "نمایشگر + WiFi AP", F["esp_sub"], "#b9a8d9", anchor="ma")

# LCD glyph
rrect(d, (ESP_CX - 60, ESP_Y + 78, ESP_CX + 60, ESP_Y + 190), 8, fill="#050d13", outline="#55486e", width=2)
d.rectangle((ESP_CX - 42, ESP_Y + 106, ESP_CX + 42, ESP_Y + 116), fill="#123c5a")
d.rectangle((ESP_CX - 42, ESP_Y + 126, ESP_CX + 16, ESP_Y + 136), fill="#1f6f8b")
text_ltr(d, ESP_CX, ESP_Y + 168, "v17", F["esp_sub"], "#29d3d3", anchor="mm")
text(d, ESP_CX, ESP_Y + 208, "WiFi: FLEZJOO-17", F["esp_sub"], "#cabcf0", anchor="ma")
text_ltr(d, ESP_CX, ESP_Y + 232, "آدرس: 192.168.4.1", F["esp_sub"], "#cabcf0", anchor="ma")
text_ltr(d, ESP_CX, ESP_Y + 256, "UART0 · 921600 8N1", F["esp_sub"], "#cabcf0", anchor="ma")

# ESP pins on the left edge (aligned to rows 6..9)
esp_pins = [(6, "GPIO16 · TXD", "→ PA3"), (7, "GPIO17 · RXD", "← PA2"),
            (8, "5V", "تغذیه ماژول"), (9, "GND", "مشترک")]
for idx, pin, note in esp_pins:
    py = row_cy[idx]
    wire(d, [(BP_X + BP_W, py), (ESP_X, py)], nets[idx][3], width=5, dash=(idx in (6, 7)))
    dot(d, ESP_X, py, 7, nets[idx][3])
    text_ltr(d, ESP_X + 14, py - 22, pin, F["pin"], "#ffffff")
    text(d, ESP_X + 14, py + 2, note, F["pin_s"], "#b9a8d9")

# 1k series resistors on the UART lines
for idx in (6, 7):
    py = row_cy[idx]
    rx = (BP_X + BP_W + ESP_X) // 2
    rrect(d, (rx - 24, py - 13, rx + 24, py + 13), 5, fill="#ffffff", outline="#16324a", width=2)
    text_ltr(d, rx, py, "1K", F["pin_s"], "#16324a", anchor="mm")

# module bottom notes
d.line((ESP_X + 14, ESP_Y + ESP_H - 96, ESP_X + ESP_W - 14, ESP_Y + ESP_H - 96), fill=PURPLE_EDGE, width=2)
text(d, ESP_CX, ESP_Y + ESP_H - 78, "جایگزین LCD کاراکتری 16×2", F["esp_sub"], "#b9a8d9", anchor="ma")
text(d, ESP_CX, ESP_Y + ESP_H - 50, "TXD ماژول → PA3 · RXD ماژول ← PA2", F["esp_sub"], "#b9a8d9", anchor="ma")
text(d, ESP_CX, ESP_Y + ESP_H - 24, "ماژول 5V را خودش به 3.3V رگوله می‌کند", F["esp_sub"], "#b9a8d9", anchor="ma")

# ---- bottom notes inside left panel
rrect(d, (52, 1104, 1596, 1206), 12, fill="#fff7dc", outline="#e0c97a", width=2)
warn_lines = wrap_fa(d, "⚠ نسخهٔ قبلی این نقشه: آنالوگ→PA0، باتری→PA1، گیت TX→PA8 و بوق→PA6 وصل شده بود — همه با فریمور v17 ناسازگارند. این نسخه پین‌های فریمور را می‌کشد.", F["note"], 1290)
ty = 1122
for ln in warn_lines:
    text(d, 78, ty, ln, F["note"], "#7a5b00", anchor="la")
    ty += 24
rrect(d, (52, 1220, 1596, 1352), 12, fill="#eef7ff", outline="#9ec9e2", width=2)
tip_lines = wrap_fa(d, "نکات: هر دو خط UART و راه‌انداز TX باید 1K سری داشته باشند · جهت دیود 1N5819 از VCC5 به سمت 5V است (کاتد به 5V) · پتانسیومتر باید بین 3V3 و GND باشد، نه 5V · کلیدهای جهت‌دار در فریمور v17 پشتیبانی نمی‌شوند", F["note"], 1290)
ty = 1234
for ln in tip_lines:
    text(d, 78, ty, ln, F["note"], "#17445c", anchor="la")
    ty += 24

print("left panel + boards done")

# ============================ right column ============================
RC_X0, RC_X1 = 1646, 2574

# ---------- Panel A: board placement ----------
rrect(d, (RC_X0, 112, RC_X1, 786), 18, fill=PANEL, outline=PANEL_EDGE, width=2)
text(d, (RC_X0 + RC_X1) // 2, 132, "جانمایی قطعات روی برد (تقریبی، با مقیاس)", F["panel_title_sm"], "#16324a", anchor="ma")

# PCB
PCB_X0, PCB_Y0, PCB_X1, PCB_Y1 = RC_X0 + 40, 205, RC_X1 - 40, 530
rrect(d, (PCB_X0, PCB_Y0, PCB_X1, PCB_Y1), 14, fill="#1e5a3c", outline="#133a26", width=3)
text_ltr(d, PCB_X1 - 14, PCB_Y1 - 24, "80 × 80 mm", F["pin_s"], "#cfe8d8", anchor="ra")

def pcb_box(box, fill, label_lines, text_fill, label_fnt=None, heights=None):
    label_fnt = label_fnt or F["pin_s"]
    rrect(d, box, 5, fill=fill, outline="#00000088", width=2)
    cx = (box[0] + box[2]) // 2
    if len(label_lines) == 1:
        text_ltr(d, cx, (box[1] + box[3]) // 2, label_lines[0], label_fnt, text_fill, anchor="mm")
    else:
        text_ltr(d, cx, box[1] + 14, label_lines[0], label_fnt, text_fill, anchor="ma")
        text_ltr(d, cx, box[1] + 34, label_lines[1], F["pin_s"], text_fill, anchor="ma")

pcb_box((PCB_X0 + 26, 235, PCB_X0 + 150, 340), "#232323", ["U2", "LF357"], "#f3f3f3")
pcb_box((PCB_X0 + 300, 238, PCB_X0 + 400, 283), "#d4b13c", ["COIL"], "#3a2f08")
pcb_box((PCB_X0 + 300, 297, PCB_X0 + 445, 352), "#232323", ["U3", "LM2576-5.0"], "#f3f3f3")
pcb_box((PCB_X0 + 468, 236, PCB_X0 + 516, 286), "#181818", ["T2"], "#f3f3f3")
pcb_box((PCB_X0 + 585, 225, PCB_X0 + 716, 340), "#2b2b2b", ["C15", "470µF"], "#f3f3f3")
pcb_box((PCB_X0 + 585, 366, PCB_X0 + 715, 408), "#181818", ["78L12"], "#f3f3f3")
pcb_box((PCB_X0 + 22, 380, PCB_X0 + 132, 432), "#0f766e", ["KEYS"], "#ffffff")
# DIP28 socket
SK = (PCB_X0 + 165, 362, PCB_X0 + 555, 478)
rrect(d, SK, 6, fill="#ece7d9", outline="#b9b3a0", width=2)
for row in (SK[1] + 22, SK[3] - 22):
    for k in range(14):
        cx = SK[0] + 26 + k * 19
        dot(d, cx, row, 4, "#4a463c")
text_ltr(d, (SK[0] + SK[2]) // 2, SK[1] + 52, "DIP28 · U1 (ATmega328)", F["pin_s"], "#3a362c", anchor="mm")
text_ltr(d, (SK[0] + SK[2]) // 2, SK[1] + 74, "سوکت — تراشه برداشته می‌شود", F["pin_s"], "#6b675c", anchor="mm")
pcb_box((PCB_X0 + 590, 428, PCB_X0 + 716, 482), "#b3312c", ["BAT"], "#ffffff")

# module placeholder boxes under the PCB
mod_y0, mod_y1 = 556, 660
rrect(d, (RC_X0 + 40, mod_y0, RC_X0 + 445, mod_y1), 12, fill=NAVY, outline="#29d3d3", width=2)
text_ltr(d, RC_X0 + 242, mod_y0 + 16, "Black Pill · 53 × 21 mm", F["board_sub"], "#ffffff", anchor="ma")
text(d, RC_X0 + 242, mod_y0 + 44, "سمت USB بیرون از جعبه", F["esp_sub"], "#9fc4d8", anchor="ma")
rrect(d, (RC_X0 + 465, mod_y0, RC_X1 - 40, mod_y1), 12, fill=PURPLE, outline=PURPLE_EDGE, width=2)
text_ltr(d, (RC_X0 + 465 + RC_X1 - 40) // 2, mod_y0 + 16, "ESP32-C6-LCD-1.47 · 39 × 20", F["esp_sub"], "#efe6ff", anchor="ma")
text(d, (RC_X0 + 465 + RC_X1 - 40) // 2, mod_y0 + 44, "LCD به سمت بیرون جعبه", F["esp_sub"], "#b9a8d9", anchor="ma")
hint = wrap_fa(d, "ماژول‌ها را دور از کویل و LF357 نصب کنید (حداقل ۸ سانتی‌متر) — روی برد کمکی یا لب جعبه", F["note"], RC_X1 - RC_X0 - 60)
ty = mod_y1 + 18
for ln in hint:
    text(d, (RC_X0 + RC_X1) // 2, ty, ln, F["note"], DIM, anchor="ma")
    ty += 24

# ---------- Panel B: required changes ----------
rrect(d, (RC_X0, 802, RC_X1, 1370), 18, fill=PANEL, outline=PANEL_EDGE, width=2)
text(d, (RC_X0 + RC_X1) // 2, 822, "تغییرات لازم روی برد (شماره‌ها با جانمایی)", F["panel_title_sm"], "#16324a", anchor="ma")

items = [
    "خروجی آپ‌امپ را از R7/R8 (پین ۲۳ سوکت) به PA1 ببرید — نه PA0! روی همان نقطه 100nF و دو دیود BAT85 (به 3V3 و GND) بگذارید.",
    "ولتاژ باتری را از محل R19/R20 (پین ۲۴) به PA4 ببرید + 100nF — همان تقسیم 22K/4K7 کافی است (≈2.1V در ۱۲V).",
    "پتانسیومتر ۱۰K جدید را بین 3V3 و GND ببندید و وایپر را به PA5 وصل کنید — بدون آن اسکن سه‌بعدی کار نمی‌کند.",
    "گیت BS170 (T1) را از PA6 با مقاومت 1K تغذیه کنید (TIM3_CH1) — پین قدیمی TX (پایهٔ ۱۶) آزاد می‌شود.",
    "بوق را به‌جای PB3 قدیمی، از PB10 با مقاومت 1K تغذیه کنید (TIM2_CH3) — قطبیت را رعایت کنید.",
    "کلید OK اختیاری است: موازی KEY خود BlackPill روی PA0 (فعال LOW). کلیدهای جهت‌دار در فریمور v17 تعریف نشده‌اند.",
    "UART را ضربدری وصل کنید و هر دو خط 1K سری داشته باشند: PA2 به GPIO17 (RXD ماژول) و PA3 از GPIO16 (TXD ماژول) — سرعت 921600 8N1.",
    "LM2576S-5.0 برد (۳ آمپر) برای ESP32 کافی است و جایگزینی با 7805 لازم نیست (اگر 7805 واقعی جا خورده، هیت‌سینک لازم است). قبل از روشن کردن: 12V، 5V و 3V3 را با مولتی‌متر چک کنید.",
]

item_y = 880
for i, it in enumerate(items, start=1):
    lines = wrap_fa(d, it, F["item"], RC_X1 - RC_X0 - 130)
    cy = item_y + 10
    dot(d, RC_X1 - 44, cy, 15, "#d62828")
    text_ltr(d, RC_X1 - 44, cy, str(i), F["item_num"], "#ffffff", anchor="mm")
    ty = item_y
    for ln in lines:
        text(d, RC_X1 - 74, ty, ln, F["item"], INK, anchor="ra")
        ty += 23
    item_y = ty + 13
print("right column done, items end at", item_y)

# ============================ bottom legend panel ============================
rrect(d, (26, 1390, W - 26, 1704), 18, fill=PANEL, outline=PANEL_EDGE, width=2)
text(d, W // 2, 1406, "راهنمای رنگ‌ها", F["h"], "#16324a", anchor="ma")

swatches = [
    ("آنالوگ / ADC", C["sig"], False),
    ("باتری", C["bat"], False),
    ("زاویه ۳۶۰°", C["angle"], False),
    ("TX گیت", C["gate"], False),
    ("بوق", C["buzz"], False),
    ("کلید OK", C["key"], False),
    ("UART", C["uart"], True),
    ("GND", C["gnd"], False),
    ("5V", C["v5"], False),
    ("3V3", "#3b82f6", False),
]
col_x = [80, 600, 1120, 1640, 2130]
row_ys = [1462, 1520]
for k, (label, color, dash) in enumerate(swatches):
    col = k % 5
    row = k // 5
    x, y = col_x[col], row_ys[row]
    if dash:
        dashed_line(d, (x, y + 15), (x + 150, y + 15), color, 6, 12, 7)
    else:
        rrect(d, (x, y, x + 150, y + 30), 8, fill=color)
    text(d, x + 165, y + 15, label, F["legend"], INK, anchor="lm")

text(d, W // 2, 1574, "مقدار 1K روی خطوط UART و راه‌انداز TX · دیود 1N5819 روی 5V · دو دیود BAT85 روی PA1 — قطعات جدید هستند · شماره‌های روی سوکت = پین‌های DIP28 برد قدیم",
     F["note"], DIM, anchor="ma")
text(d, W // 2, 1606, "این نقشه فقط نحوهٔ اتصال ماژول‌ها را نشان می‌دهد — مدار آنالوگ، آپ‌امپ و مرحلهٔ TX تغذیه تغییری نمی‌کنند",
     F["note"], DIM, anchor="ma")
text(d, W // 2, 1638, "⚠ نسخهٔ قبلی: آنالوگ→PA0، باتری→PA1، گیت TX→PA8، بوق→PA6 — همه ناسازگار با فریمور v17 بودند و اصلاح شدند",
     F["note_b"], "#c0392b", anchor="ma")

# ============================ footer ============================
text_ltr(d, W // 2, 1732, "FelezJoo PI · Black Pill F411CE · ESP32-C6-LCD-1.47 · Wiring retrofit reviewed for firmware v17 · Nov 2026",
         F["footer"], "#8a8471", anchor="mm")

img.save(OUT_PNG)
img.save(OUT_JPG, quality=92)
img.save(OUT_PDF, "PDF", resolution=150.0)
print("saved", OUT_PNG)
print("saved", OUT_JPG)
print("saved", OUT_PDF)
