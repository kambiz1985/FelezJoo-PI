#!/usr/bin/env python3
"""Convert app/index.html into a PROGMEM C header for the ESP32 sketch.

Usage: python3 tools/gen_webheader.py
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "app" / "index.html"
DST = ROOT / "esp32c6_lcd" / "web_app.h"


def c_escape(data: bytes) -> str:
    out = []
    for b in data:
        if b == 0x22:
            out.append('\\"')
        elif b == 0x5C:
            out.append('\\\\')
        elif b == 0x0A:
            out.append('\\n')
        elif b == 0x0D:
            continue
        elif b == 0x09:
            out.append('\\t')
        elif 0x20 <= b < 0x7F:
            out.append(chr(b))
        else:
            # Octal \NNN (always exactly 3 digits): unlike \xNN, C never
            # greedily consumes a following hex digit (e.g. "\xC2" + "A").
            out.append('\\%03o' % b)
    return ''.join(out)


def c_tokens(body):
    """Split escaped output into C-string tokens (literal char or one escape).
    A chunk boundary must never land inside an escape (\\xNN, \\n, \\\", ...) —
    otherwise the closing quote gets escaped and the header stops compiling."""
    i, n, toks = 0, len(body), []
    while i < n:
        if body[i] == '\\':
            nxt = body[i + 1:i + 2]
            if nxt == 'x' or nxt in '01234567':
                toks.append(body[i:i + 4]); i += 4   # \xNN or octal \NNN
            else:
                toks.append(body[i:i + 2]); i += 2   # \n \t \" \\
        else:
            toks.append(body[i]); i += 1
    return toks


def main():
    data = SRC.read_bytes()
    body = c_escape(data)
    # Split long literal so compilers with small string limits still work,
    # keeping escape tokens intact inside each chunk.
    chunks, cur, size = [], '', 0
    for tok in c_tokens(body):
        if size + len(tok) > 900 and cur:
            chunks.append(cur); cur, size = '', 0
        cur += tok; size += len(tok)
    if cur:
        chunks.append(cur)
    lines = '\n'.join('    "' + c + '"' for c in chunks)
    header = f'''/* AUTO-GENERATED from app/index.html — do not edit by hand.
 * Regenerate with: python3 firmware/v17.0/tools/gen_webheader.py
 * Size: {len(data)} bytes
 */
#ifndef FJ_WEB_APP_H
#define FJ_WEB_APP_H
#ifndef PROGMEM
#define PROGMEM
#endif

static const char WEB_APP_HTML[] PROGMEM =
{lines};

#endif /* FJ_WEB_APP_H */
'''
    DST.write_text(header, encoding="utf-8")
    print(f"wrote {DST} ({len(data)} bytes of HTML)")


if __name__ == "__main__":
    main()
