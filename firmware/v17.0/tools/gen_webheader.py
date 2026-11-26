#!/usr/bin/env python3
"""Convert app/index.html into a PROGMEM C header for the ESP32 sketch.

Two things this must get right, because both used to be broken:

1.  **Never split an escape sequence.**  A C string literal that ends with
    a bare backslash and then a closing quote is an *escaped quote*, not a
    terminator, so the next chunk silently becomes part of the same string
    and the file stops compiling ("missing terminating \" character").
    Chunks are therefore cut on raw *byte* boundaries and escaped
    afterwards, never in the middle of an escape.

2.  **Never let a hex escape absorb the next character.**  C99 lets \\xNN
    consume as many hex digits as it can find, so "\\xD8" followed by the
    letter "a" is one escape (0xD8a) and the compiler rejects it.  Octal
    escapes (\\ooo) are exactly three digits, unambiguous, and supported by
    every C compiler - so the payload uses those.

Usage: python3 tools/gen_webheader.py
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "app" / "index.html"
DST = ROOT / "esp32c6_lcd" / "web_app.h"

CHUNK = 900          # bytes of HTML per C string literal


def c_escape(data: bytes) -> str:
    out = []
    for b in data:
        if b == 0x22:                       # "
            out.append('\\"')
        elif b == 0x5C:                     # backslash
            out.append('\\\\')
        elif b == 0x0A:                     # \n
            out.append('\\n')
        elif b == 0x0D:                     # drop CR
            continue
        elif b == 0x09:                     # \t
            out.append('\\t')
        elif 0x20 <= b < 0x7F:
            out.append(chr(b))
        else:
            out.append('\\%03o' % b)        # exact 3 digits, no ambiguity
    return ''.join(out)


def split_utf8(data: bytes, size: int):
    """Yield chunks of at most `size` bytes, never cutting a UTF-8 char."""
    i = 0
    n = len(data)
    while i < n:
        end = min(i + size, n)
        # walk back so we do not land inside a multi-byte sequence
        while end < n and end > i and (data[end] & 0xC0) == 0x80:
            end -= 1
        if end == i:                        # pathological, just take one byte
            end = min(i + 1, n)
        yield data[i:end]
        i = end


def main():
    data = SRC.read_bytes()
    chunks = [c_escape(c) for c in split_utf8(data, CHUNK)]
    lines = '\n'.join('    "' + c + '"' for c in chunks)
    header = f'''/* AUTO-GENERATED from app/index.html - do not edit by hand.
 * Regenerate with: python3 firmware/v17.0/tools/gen_webheader.py
 * Size: {len(data)} bytes in {len(chunks)} chunks.
 * Non-ASCII bytes use octal escapes on purpose: \\xNN would merge with a
 * following hex digit and break the build (see the generator's docstring).
 */
#ifndef FJ_WEB_APP_H
#define FJ_WEB_APP_H
#ifndef PROGMEM
#define PROGMEM
#endif
#include <stddef.h>

static const char WEB_APP_HTML[] PROGMEM =
{lines};

static const size_t WEB_APP_HTML_LEN = sizeof(WEB_APP_HTML) - 1;

#endif /* FJ_WEB_APP_H */
'''
    DST.write_text(header, encoding="utf-8")
    print(f"wrote {DST} ({len(data)} bytes of HTML, {len(chunks)} chunks)")


if __name__ == "__main__":
    main()
