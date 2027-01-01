#!/usr/bin/env python3
"""FelezJoo PI v17 — Rev.B hardware description (single source of truth).

Everything downstream (KiCad board, Gerbers, silkscreen artwork, coloured
schematic, BOM, netlist, pin map) is generated from the tables in this file.

The circuit matches firmware/v17.0/stm32_blackpill/board.h and hw.cpp:
  PA1 SIG | PA4 BAT_ADC | PA5 ANGLE | PA6 TX_GATE_IN
  PA2 UART_TX -> ESP32 RXD(GPIO17) | PA3 UART_RX <- ESP32 TXD(GPIO16)
  PB10 BUZZ | PA0 KEY | PC13 LED_K | TIM3 1 MHz ADC
"""
from __future__ import annotations

from dataclasses import dataclass, field

BOARD_W, BOARD_H = 140.0, 100.0
REV = "Rev.B"
PROJECT = "FelezJoo PI v17"

# ---------------------------------------------------------------------------
# Net colours (used by the coloured schematic, the routing map and the legend)
# ---------------------------------------------------------------------------
NET_COLORS: dict[str, str] = {
    "VBAT_IN":   "#e0574f", "VBAT_RAW": "#e0574f", "VBAT": "#d8382f",
    "GND":       "#64748b", "+5V": "#f07b2f", "+5V_ESP": "#fb923c",
    "+3V3":      "#3b82f6", "+3V3_A": "#2563eb",
    "SW":        "#f59e0b", "SW_SENSE": "#eab308", "DAMP": "#ca8a04",
    "AFE_RAW":   "#0d9488", "AFE_IN": "#16a34a", "AMP_OUT": "#22c55e",
    "SIG0":      "#2dd47f", "SIG": "#46e08a", "VREF": "#84cc16",
    "DRV_OUT":   "#9333ea", "TX_GATE_IN": "#a855f7", "TX_GATE_Q": "#7c3aed",
    "BAT_SENSE": "#e5b505", "BAT_ADC": "#ffd45c", "ANGLE": "#b98cff",
    "UART_TX":   "#06b6d4", "UART_RX": "#22d3ee",
    "ESP_RXD":   "#0891b2", "ESP_TXD": "#0ea5e9",
    "BUZZ":      "#ff77c8", "BUZZ_BASE": "#f472b6", "BUZZ_OUT": "#ec4899",
    "KEY":       "#14b8a6", "LED_A": "#a3e635", "LED_K": "#65a30d",
    "NRST":      "#94a3b8", "NC": "#9ca3af",
}

NET_CLASS = {
    "power": ["VBAT_IN", "VBAT_RAW", "VBAT", "+5V", "+5V_ESP", "+3V3", "+3V3_A", "GND"],
    "hv":    ["SW", "SW_SENSE", "DAMP", "TX_GATE_IN", "DRV_OUT", "TX_GATE_Q"],
    "analog": ["AFE_RAW", "AFE_IN", "AMP_OUT", "SIG0", "SIG", "VREF",
               "BAT_SENSE", "BAT_ADC", "ANGLE"],
    "digital": ["UART_TX", "UART_RX", "ESP_RXD", "ESP_TXD", "BUZZ", "BUZZ_BASE",
                "BUZZ_OUT", "KEY", "LED_A", "LED_K", "NRST"],
}


def net_color(name: str) -> str:
    return NET_COLORS.get(name, "#94a3b8")


# ---------------------------------------------------------------------------
# Model
# ---------------------------------------------------------------------------
@dataclass
class Pad:
    num: str
    name: str
    net: str
    x: float = 0.0
    y: float = 0.0
    dia: float = 1.8
    drill: float = 0.8
    shape: str = "circle"          # circle | rect | oval
    rect: tuple[float, float] = (1.8, 1.8)


@dataclass
class Comp:
    ref: str
    value: str
    fp: str
    pins: list[tuple[str, str, str]]       # (pad number, pin name, net)
    x: float = 0.0
    y: float = 0.0
    rot: int = 0                          # 0 or 90 (degrees clockwise)
    note: str = ""
    group: str = ""
    fixed: bool = False
    pads: list[Pad] = field(default_factory=list)
    body: tuple = ("rect", 6.0, 2.4)      # ('rect',w,h) | ('circle',r) | ('dip8',...) etc.
    polar: bool = False                   # electrolytic / LED / diode polarity marking
    silk_extra: list[str] = field(default_factory=list)

    @property
    def bbox(self) -> tuple[float, float, float, float]:
        """Silk/keepout box including pads and a margin for ref/value text."""
        kind = self.body[0]
        if kind == "circle":
            hw = hh = self.body[1]
        elif kind == "dip8":
            hw, hh = 5.6, 6.4
        elif kind == "to220":
            hw, hh = 7.0, 4.5
        elif kind == "to92":
            hw, hh = 4.5, 4.0
        elif kind == "hdr":
            hw, hh = self.body[1] / 2 + 0.6, self.body[2] / 2 + 0.6
        else:
            hw, hh = self.body[1] / 2 + 0.6, self.body[2] / 2 + 0.6
        for p in self.pads:
            hw = max(hw, abs(p.x - self.x) + p.dia / 2)
            hh = max(hh, abs(p.y - self.y) + p.dia / 2)
        # vertical room for two silk text lines
        return (self.x - hw - 0.3, self.y - hh - 1.8,
                self.x + hw + 0.3, self.y + hh + 1.8)

    def pad_by_num(self, num: str) -> Pad:
        for p in self.pads:
            if p.num == num:
                return p
        raise KeyError(f"{self.ref}.{num}")


# ---------------------------------------------------------------------------
# Footprints: (pad offsets, body description)
# Home-fab friendly: all THT, >=1.8 mm pads, >=0.8 mm drills, >=2.54 mm pitch
# ---------------------------------------------------------------------------
def _p(dx, dy, dia=1.8, drill=0.8, shape="circle", rect=(1.8, 1.8)):
    return (dx, dy, dia, drill, shape, rect)


def footprint(code: str):
    if code.startswith("R"):                       # R7.62 / R10.16 / R15.24
        pitch = float(code[1:])
        offs = [_p(-pitch / 2, 0), _p(pitch / 2, 0)]
        body = ("rect", max(4.0, pitch - 2.6), 2.4 if pitch < 12 else 3.2)
        return offs, body
    if code.startswith("D") and code[1:2].isdigit():   # D7.62 / D10.16 diode
        pitch = float(code[1:])
        return [_p(-pitch / 2, 0), _p(pitch / 2, 0)], ("diode", pitch - 2.2, 2.6)
    if code.startswith("C") and code[1:2].isdigit():   # C2.54 / C5.08 / C7.5
        pitch = float(code[1:])
        return [_p(-pitch / 2, 0), _p(pitch / 2, 0)], ("cap", max(3.0, pitch - 1.0), 2.2)
    if code.startswith("CR"):                   # radial electrolytic, diameter mm
        d = float(code[2:])
        pitch = 5.0 if d <= 10 else (7.5 if d <= 18 else 10.0)
        return [_p(-pitch / 2, 0, 2.2, 1.0), _p(pitch / 2, 0, 2.2, 1.0)], ("circle", d / 2)
    if code == "LED3":
        return [_p(-1.27, 0), _p(1.27, 0)], ("circle", 2.2)
    if code == "F5.08":                         # PTC / polyfuse
        return [_p(-2.54, 0, 2.0, 0.9), _p(2.54, 0, 2.0, 0.9)], ("circle", 3.4)
    if code == "TO220":
        return [_p(-2.54, 0, 2.1, 1.0, "rect", (2.1, 1.7)),
                _p(0, 0, 2.1, 1.0, "rect", (2.1, 1.7)),
                _p(2.54, 0, 2.1, 1.0, "rect", (2.1, 1.7))], ("to220", 12.0, 6.0)
    if code == "TO92":
        return [_p(-2.54, 0, 1.8, 0.8), _p(0, 0, 1.8, 0.8),
                _p(2.54, 0, 1.8, 0.8)], ("to92", 7.0, 5.0)
    if code == "DIP8":
        offs = []
        for i in range(4):                      # pins 1..4 left, top -> bottom
            offs.append(_p(-3.81, -3.81 + i * 2.54, 1.9, 0.8))
        for i in range(4):                      # pins 5..8 right, bottom -> top
            offs.append(_p(3.81, 3.81 - i * 2.54, 1.9, 0.8))
        return offs, ("dip8", 10.2, 11.4)
    if code == "TERM2":                         # 5.08 mm screw terminal
        return [_p(-2.54, 0, 3.0, 1.3), _p(2.54, 0, 3.0, 1.3)], ("term", 10.2, 7.0)
    if code == "JP2":
        return [_p(-1.27, 0), _p(1.27, 0)], ("jumper", 5.4, 5.0)
    if code == "HDR4H":                         # 4-pin horizontal header
        return [_p(-3.81 + i * 2.54, 0, 1.8, 0.8) for i in range(4)], ("hdr", 10.2, 2.54)
    if code.startswith("HDR1x"):
        n = int(code.split("x")[1])
        offs = [_p(0, -(n - 1) * 1.27 + i * 2.54, 1.8, 0.8) for i in range(n)]
        return offs, ("hdr", 2.54, (n - 1) * 2.54 + 2.54)
    raise ValueError(f"unknown footprint {code}")


# ---------------------------------------------------------------------------
# Specifications.  `fixed` parts are placed by hand; the small 2-pin parts are
# auto-packed into the free placement grid by generate_pcb.py.
# ---------------------------------------------------------------------------
def S(ref, value, fp, pins, at=(0, 0), rot=0, note="", group="", fixed=False,
      polar=False, extra=None):
    return dict(ref=ref, value=value, fp=fp, pins=pins, at=at, rot=rot,
                note=note, group=group, fixed=fixed, polar=polar,
                extra=extra or [])


NC = "NC"

# -- fixed / large components ------------------------------------------------
LEFT_NAMES = ["B12", "B13", "B14", "B15", "A8", "A9", "A10", "A11",
              "A12", "A15", "B3", "B4", "B5", "B6", "B7", "B8", "B9"]

FIXED: list[dict] = [
    S("J1", "COIL 350-400uH", "TERM2",
      [("1", "COIL+", "VBAT"), ("2", "COIL-", "SW")], (8.0, 14.0),
      note="TX coil, max 1.8 ohm", group="HV", fixed=True),
    S("J2", "BAT 12-18V", "TERM2",
      [("1", "+IN", "VBAT_IN"), ("2", "-", "GND")], (8.0, 27.0),
      note="battery / DC input", group="POWER", fixed=True, extra=["18-24V MAX 4A"]),
    S("Q1", "IRF840", "TO220",
      [("1", "G", "TX_GATE_Q"), ("2", "D", "SW"), ("3", "S", "GND")], (24.0, 14.0),
      note="N-MOSFET 500V/8A, heatsink", group="HV", fixed=True, extra=["HEATSINK"]),
    S("U1", "TC4420", "DIP8",
      [("1", "VDD", "VBAT"), ("2", "IN", "TX_GATE_IN"), ("3", "NC", NC),
       ("4", "GND", "GND"), ("5", "GND", "GND"), ("6", "OUT", "DRV_OUT"),
       ("7", "OUT", "DRV_OUT"), ("8", "VDD", "VBAT")], (12.0, 46.0),
      note="6A gate driver, PDIP-8 real pinout (1/8 VDD, 4/5 GND, 6/7 OUT)",
      group="DRIVER", fixed=True),
    S("U2", "MCP6002", "DIP8",
      [("1", "OUTA", "AMP_OUT"), ("2", "INA-", "FB"), ("3", "INA+", "AFE_IN"),
       ("4", "VSS", "GND"), ("5", "INB+", "AMP_OUT"), ("6", "INB-", "SIG0"),
       ("7", "OUTB", "SIG0"), ("8", "VDD", "+3V3_A")], (12.0, 72.0),
      note="dual RRIO op-amp: gain stage A + buffer B", group="AFE", fixed=True),
    S("J5", "BLACKPILL L", "HDR1x20",
      [(str(i + 1), LEFT_NAMES[i], NC) for i in range(17)] +
      [("18", "5V", "+5V"), ("19", "G", "GND"), ("20", "3V3", "+3V3")],
      (48.76, 34.0), note="left row B12..B9 / 5V / G / 3V3",
      group="MCU", fixed=True),
    S("J4", "BLACKPILL R", "HDR1x20",
      [("1", "5V", "+5V"), ("2", "G", "GND"), ("3", "3V3", "+3V3"),
       ("4", "B10", "BUZZ"), ("5", "B2", NC), ("6", "B1", NC),
       ("7", "B0", NC), ("8", "A7", NC), ("9", "A6", "TX_GATE_IN"),
       ("10", "A5", "ANGLE"), ("11", "A4", "BAT_ADC"), ("12", "A3", "UART_RX"),
       ("13", "A2", "UART_TX"), ("14", "A1", "SIG"), ("15", "A0", "KEY"),
       ("16", "R", "NRST"), ("17", "C15", NC), ("18", "C14", NC),
       ("19", "C13", "LED_K"), ("20", "VB", NC)],
      (64.0, 34.0), note="right row, USB at top", group="MCU", fixed=True),
    S("J8", "BUCK 5V 3A", "HDR4H",
      [("1", "IN+", "VBAT"), ("2", "IN-", "GND"), ("3", "OUT+", "+5V"),
       ("4", "OUT-", "GND")], (86.0, 89.0),
      note="LM2596 / MP1584 module, set to 5.0V BEFORE fitting", group="POWER", fixed=True),
    S("J6", "ESP32-C6 LCD", "HDR4H",
      [("1", "5V", "+5V_ESP"), ("2", "G", "GND"), ("3", "RXD17", "ESP_RXD"),
       ("4", "TXD16", "ESP_TXD")], (79.0, 20.0),
      note="Waveshare ESP32-C6-LCD-1.47, UART 921600", group="LINK", fixed=True),
    S("J7", "ANGLE POT 10K", "HDR1x3",
      [("1", "3V3", "+3V3_A"), ("2", "WIPER", "ANGLE"), ("3", "G", "GND")],
      (79.0, 33.0), note="360 deg pot for 3D scan; NEVER 5V (ADC is 3.3V only)",
      group="UI", fixed=True),
    S("J3", "BUZZER", "TERM2",
      [("1", "+", "+5V"), ("2", "-", "BUZZ_OUT")], (79.0, 10.0),
      note="active/magnetic buzzer", group="UI", fixed=True),
    S("J9", "SENSE COIL", "TERM2",
      [("1", "SIG", "AFE_RAW"), ("2", "G", "GND")], (8.0, 89.0),
      note="RX coil / tap, see JP2", group="HV", fixed=True),
    S("J10", "EXT KEY", "HDR1x2",
      [("1", "KEY", "KEY"), ("2", "G", "GND")], (79.0, 45.0),
      note="optional panel key, parallel with onboard PA0 KEY", group="UI", fixed=True),
    S("JP1", "DAMP SEL", "JP2",
      [("1", "SW_S", "SW_SENSE"), ("2", "DAMP", "DAMP")], (27.0, 61.0),
      note="closed = 390R damping active", group="HV", fixed=True),
    S("JP2", "1-COIL SEL", "JP2",
      [("1", "SW_S", "SW_SENSE"), ("2", "RX", "AFE_RAW")], (37.0, 61.0),
      note="closed = single-coil PI, open = separate RX coil on J9",
      group="HV", fixed=True),
    S("J11", "RESET BTN", "HDR1x2",
      [("1", "NRST", "NRST"), ("2", "G", "GND")], (100.0, 89.0),
      note="optional panel reset, parallel with BlackPill NRST", group="UI",
      fixed=True),
    S("Q2", "BC337", "TO92",
      [("1", "B", "BUZZ_BASE"), ("2", "E", "GND"), ("3", "C", "BUZZ_OUT")],
      (93.0, 10.0), note="NPN buzzer driver, check B/E/C of your part",
      group="UI", fixed=True),
    S("F1", "PTC 4A", "F5.08",
      [("1", "A", "VBAT_IN"), ("2", "B", "VBAT_RAW")], (22.0, 29.0),
      note="resettable fuse", group="POWER", fixed=True),
    S("C2", "470uF/25V", "CR10",
      [("1", "+", "VBAT"), ("2", "-", "GND")], (39.0, 27.0),
      polar=True, note="local VBAT bulk", group="POWER", fixed=True),
    S("C3", "4700uF/25V", "CR18",
      [("1", "+", "VBAT"), ("2", "-", "GND")], (127.0, 20.0),
      polar=True, note="pulse energy bank A", group="POWER", fixed=True),
    S("C4", "4700uF/25V", "CR18",
      [("1", "+", "VBAT"), ("2", "-", "GND")], (127.0, 45.0),
      polar=True, note="pulse energy bank B", group="POWER", fixed=True),
    S("C7", "2200uF/16V", "CR16",
      [("1", "+", "+5V"), ("2", "-", "GND")], (127.0, 70.0),
      polar=True, note="5V rail bulk for ESP32 WiFi current peaks",
      group="POWER", fixed=True),
]

# -- small parts (auto-placed) -----------------------------------------------
SMALL: list[dict] = [
    # HV + coil protection
    S("C1", "4n7/1kV", "C7.5", [("1", "A", "SW"), ("2", "B", "VBAT")], group="HV",
      note="snubber across coil, MUST be 1kV"),
    S("D1", "P6KE18A", "D7.62", [("1", "A", "GND"), ("2", "K", "SW")], group="HV",
      note="TVS 18V, cathode to SW", polar=True),
    S("R10", "100R/2W", "R10.16", [("1", "A", "SW"), ("2", "B", "SW_SENSE")], group="HV",
      note="sense tap / damping feed"),
    S("R11", "390R/2W", "R10.16", [("1", "A", "DAMP"), ("2", "B", "GND")], group="HV",
      note="coil damping A"),
    S("R12", "390R/2W", "R10.16", [("1", "A", "DAMP"), ("2", "B", "GND")], group="HV",
      note="coil damping B"),
    S("C13", "100nF", "C5.08", [("1", "A", "SW_SENSE"), ("2", "B", "AFE_RAW")],
      group="HV", note="AC coupling of the decay curve"),
    S("C14", "1nF", "C2.54", [("1", "A", "AFE_IN"), ("2", "B", "GND")], group="AFE",
      note="RF filter at op-amp input"),
    # Power input / rails
    S("D2", "1N5408", "D10.16", [("1", "A", "VBAT_RAW"), ("2", "K", "VBAT")],
      group="POWER", polar=True, note="reverse polarity protection"),
    S("C6", "100nF", "C2.54", [("1", "A", "VBAT"), ("2", "B", "GND")],
      group="POWER", note="HF decoupling on VBAT"),
    S("L2", "FB 600R", "R7.62", [("1", "A", "+5V"), ("2", "B", "+5V_ESP")],
      group="POWER", note="ferrite: isolates ESP32 WiFi noise"),
    S("C8", "100nF", "C2.54", [("1", "A", "+5V"), ("2", "B", "GND")],
      group="POWER", note="5V decoupling"),
    S("C18", "100nF", "C2.54", [("1", "A", "+5V_ESP"), ("2", "B", "GND")],
      group="LINK", note="ESP32 HF decoupling"),
    S("C19", "10uF/16V", "C5.08", [("1", "+", "+5V_ESP"), ("2", "-", "GND")],
      group="LINK", polar=True, note="ESP32 local bulk"),
    S("L1", "FB 600R", "R7.62", [("1", "A", "+3V3"), ("2", "B", "+3V3_A")],
      group="POWER", note="ferrite: clean analogue 3V3"),
    S("C9", "100nF", "C2.54", [("1", "A", "+3V3_A"), ("2", "B", "GND")],
      group="POWER", note="analogue decoupling"),
    S("C10", "10uF/16V", "C5.08", [("1", "+", "+3V3_A"), ("2", "-", "GND")],
      group="POWER", polar=True, note="analogue bulk"),
    S("C5", "100nF", "C2.54", [("1", "A", "VBAT"), ("2", "B", "GND")],
      group="DRIVER", note="TC4420 local decoupling (place close to U1)"),
    S("C22", "10uF/25V", "C5.08", [("1", "+", "VBAT"), ("2", "-", "GND")],
      group="DRIVER", polar=True, note="gate driver bulk"),
    # gate driver
    S("R1", "10R", "R7.62", [("1", "A", "DRV_OUT"), ("2", "B", "TX_GATE_Q")],
      group="DRIVER", note="gate series resistor / ringing control"),
    S("R9", "10K", "R7.62", [("1", "A", "TX_GATE_IN"), ("2", "B", "GND")],
      group="DRIVER", note="gate-driver input pulldown: MOSFET OFF at reset"),
    # battery measurement
    S("R2", "22K", "R7.62", [("1", "A", "VBAT"), ("2", "B", "BAT_SENSE")],
      group="POWER", note="divider high, firmware scale 267/47"),
    S("R3", "4K7", "R7.62", [("1", "A", "BAT_SENSE"), ("2", "B", "GND")],
      group="POWER", note="divider low"),
    S("C11", "100nF", "C2.54", [("1", "A", "BAT_SENSE"), ("2", "B", "GND")],
      group="POWER", note="ADC filter"),
    S("R4", "1K", "R7.62", [("1", "A", "BAT_SENSE"), ("2", "B", "BAT_ADC")],
      group="POWER", note="ADC series protection"),
    S("C12", "1nF", "C2.54", [("1", "A", "BAT_ADC"), ("2", "B", "GND")],
      group="POWER", note="ADC HF filter"),
    # analogue front end
    S("R14", "1M", "R7.62", [("1", "A", "AFE_IN"), ("2", "B", "VREF")],
      group="AFE", note="input bias to mid-rail"),
    S("D3", "BAT85", "D7.62", [("1", "A", "GND"), ("2", "K", "AFE_IN")],
      group="AFE", polar=True, note="lower clamp, protects PA1 path"),
    S("D4", "BAT85", "D7.62", [("1", "A", "AFE_IN"), ("2", "K", "+3V3_A")],
      group="AFE", polar=True, note="upper clamp"),
    S("R5", "1K", "R7.62", [("1", "A", "FB"), ("2", "B", "VREF")],
      group="AFE", note="gain 1 + R6/R5 = 101x"),
    S("R6", "100K", "R7.62", [("1", "A", "FB"), ("2", "B", "AMP_OUT")],
      group="AFE", note="feedback"),
    S("R7", "10K", "R7.62", [("1", "A", "+3V3_A"), ("2", "B", "VREF")],
      group="AFE", note="VREF divider high (1.65V)"),
    S("R8", "10K", "R7.62", [("1", "A", "VREF"), ("2", "B", "GND")],
      group="AFE", note="VREF divider low"),
    S("C15", "100nF", "C2.54", [("1", "A", "VREF"), ("2", "B", "GND")],
      group="AFE", note="VREF decoupling"),
    S("R13", "1K", "R7.62", [("1", "A", "SIG0"), ("2", "B", "SIG")],
      group="AFE", note="ADC series protection"),
    S("C16", "1nF", "C2.54", [("1", "A", "SIG"), ("2", "B", "GND")],
      group="AFE", note="anti-alias / ADC charge bucket"),
    S("D5", "BAT85", "D7.62", [("1", "A", "GND"), ("2", "K", "SIG")],
      group="AFE", polar=True, note="ADC lower clamp"),
    S("D6", "BAT85", "D7.62", [("1", "A", "SIG"), ("2", "K", "+3V3_A")],
      group="AFE", polar=True, note="ADC upper clamp, 3.3V MAX on PA1"),
    # UI, link, LED, buzzer
    S("R15", "1K", "R7.62", [("1", "A", "UART_TX"), ("2", "B", "ESP_RXD")],
      group="LINK", note="UART series, PA2 -> GPIO17"),
    S("R16", "1K", "R7.62", [("1", "A", "ESP_TXD"), ("2", "B", "UART_RX")],
      group="LINK", note="UART series, GPIO16 -> PA3"),
    S("C20", "100nF", "C2.54", [("1", "A", "ANGLE"), ("2", "B", "GND")],
      group="UI", note="pot wiper filter"),
    S("R17", "1K", "R7.62", [("1", "A", "BUZZ"), ("2", "B", "BUZZ_BASE")],
      group="UI", note="NPN base resistor"),
    S("R18", "10K", "R7.62", [("1", "A", "BUZZ_BASE"), ("2", "B", "GND")],
      group="UI", note="base pulldown"),
    S("D7", "1N4148", "D7.62", [("1", "A", "BUZZ_OUT"), ("2", "K", "+5V")],
      group="UI", polar=True, note="flyback, cathode to +5V"),
    S("R19", "1K", "R7.62", [("1", "A", "+3V3_A"), ("2", "B", "LED_A")],
      group="UI", note="status LED resistor"),
    S("D8", "LED GREEN", "LED3", [("1", "A", "LED_A"), ("2", "K", "LED_K")],
      group="UI", polar=True, note="PC13 active-low LED"),
    S("C21", "100nF", "C2.54", [("1", "A", "KEY"), ("2", "B", "GND")],
      group="UI", note="key debounce"),
]

ALL_SPECS = FIXED + SMALL

# Restrict each group to a sensible board area so functional blocks stay apart.
GROUP_REGIONS: dict[str, tuple[float, float, float, float]] = {
    "HV":     (4.0, 9.0, 45.0, 66.0),
    "POWER":  (4.0, 18.0, 45.0, 96.0),
    "DRIVER": (4.0, 34.0, 45.0, 58.0),
    "AFE":    (4.0, 58.0, 45.0, 96.0),
    "MCU":    (45.0, 62.0, 70.0, 96.0),
    "LINK":   (70.0, 9.0, 120.0, 42.0),
    "UI":     (70.0, 9.0, 120.0, 62.0),
    "ANY":    (4.0, 9.0, 120.0, 96.0),
}


def make_comp(spec: dict) -> Comp:
    offs, body = footprint(spec["fp"])
    c = Comp(ref=spec["ref"], value=spec["value"], fp=spec["fp"],
             pins=spec["pins"], x=spec["at"][0], y=spec["at"][1],
             rot=spec["rot"], note=spec["note"], group=spec["group"],
             fixed=spec["fixed"], body=body, polar=spec["polar"],
             silk_extra=spec["extra"])
    assert len(offs) == len(spec["pins"]), (c.ref, len(offs), len(spec["pins"]))
    c._offs = []                                # type: ignore[attr-defined]
    for (num, name, netname), (dx, dy, dia, drill, shape, rect) in zip(spec["pins"], offs):
        if c.rot == 90:
            dx, dy = -dy, dx
        c._offs.append((dx, dy))                # type: ignore[attr-defined]
        c.pads.append(Pad(num, name, netname, c.x + dx, c.y + dy,
                          dia, drill, shape, rect))
    return c


def move(c: Comp, x: float, y: float) -> None:
    """Re-anchor a component (used by the auto-placer)."""
    c.x, c.y = x, y
    for p, (dx, dy) in zip(c.pads, c._offs):    # type: ignore[attr-defined]
        p.x, p.y = x + dx, y + dy


def build_components(place_small=True) -> list[Comp]:
    comps = [make_comp(s) for s in FIXED]
    small = [make_comp(s) for s in SMALL]
    if place_small:
        from placement import pack_small     # local module, avoids circular import
        pack_small(comps, small)
    return comps + small


def all_nets(comps: list[Comp]) -> list[str]:
    out: list[str] = []
    for c in comps:
        for p in c.pads:
            if p.net != "NC" and p.net not in out:
                out.append(p.net)
    return sorted(out)


def net_pads(comps: list[Comp]) -> dict[str, list[tuple[Comp, Pad]]]:
    out: dict[str, list[tuple[Comp, Pad]]] = {}
    for c in comps:
        for p in c.pads:
            if p.net != "NC":
                out.setdefault(p.net, []).append((c, p))
    return out


if __name__ == "__main__":
    cs = build_components()
    print(f"{len(cs)} components, {sum(len(c.pads) for c in cs)} pads, "
          f"{len(all_nets(cs))} nets")
    for c in cs:
        print(f"  {c.ref:5s} {c.value:16s} {c.fp:8s} ({c.x:6.2f},{c.y:6.2f})")
