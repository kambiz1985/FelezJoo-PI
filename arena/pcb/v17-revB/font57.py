#!/usr/bin/env python3
"""Reuse the firmware's 5x7 bitmap font to stroke silkscreen text in Gerber."""
from __future__ import annotations

import re
from pathlib import Path

HEADER = (Path(__file__).resolve().parents[2] /
          "firmware/v17.0/common/fj_font57.h")


def _load() -> list[list[int]]:
    text = HEADER.read_text(encoding="utf-8", errors="replace") if HEADER.exists() else ""
    rows = re.findall(r"\{\s*(0x[0-9A-Fa-f]{2}\s*,\s*){4}0x[0-9A-Fa-f]{2}\s*\}", text)
    out = []
    for m in re.finditer(r"\{([^}]*)\}", text):
        vals = [int(v, 16) for v in re.findall(r"0x([0-9A-Fa-f]{2})", m.group(1))]
        if len(vals) == 5:
            out.append(vals)
    return out or [[0] * 5 for _ in range(74)]


FONT = _load()


def glyph(ch: str) -> list[int]:
    c = ch.upper()
    i = ord(c) - 32
    if 0 <= i < len(FONT):
        return FONT[i]
    return [0] * 5


def text_width(s: str, size: float) -> float:
    p = size / 7.0
    return max(0.0, len(s) * 6 * p - p)


def pixels(s: str, x: float, y: float, size: float, anchor: str = "start",
           flip_rows: bool = False):
    """Yield (px, py, side) for every lit pixel.  y is the text baseline."""
    p = size / 7.0
    w = text_width(s, size)
    if anchor == "middle":
        x -= w / 2
    elif anchor == "end":
        x -= w
    for i, ch in enumerate(s):
        g = glyph(ch)
        for col in range(5):
            for row in range(7):
                if g[col] & (1 << row):
                    src_row = 6 - row if flip_rows else row
                    yield (x + (i * 6 + col) * p,
                           y - size + src_row * p,
                           p * 0.98)
