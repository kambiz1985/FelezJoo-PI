#!/usr/bin/env python3
"""Wrap a JPEG wiring diagram in a single-page A3 landscape PDF.

No third-party modules needed — the JPEG is embedded with /DCTDecode.

Usage: python3 tools/make_pdf.py input.jpg output.pdf
"""
import subprocess
import sys
from pathlib import Path


def jpeg_size(path: Path) -> tuple[int, int]:
    out = subprocess.check_output(
        ["identify", "-format", "%w %h", str(path)], text=True
    ).strip().split()
    return int(out[0]), int(out[1])


def main():
    src = Path(sys.argv[1])
    dst = Path(sys.argv[2])
    w, h = jpeg_size(src)
    data = src.read_bytes()

    page_w, page_h = 1190.55, 841.89      # A3 landscape, points
    margin = 24.0
    scale = min((page_w - 2 * margin) / w, (page_h - 2 * margin) / h)
    ox = (page_w - w * scale) / 2
    oy = (page_h - h * scale) / 2

    content = (
        f"q\n{scale:.6f} 0 0 {scale:.6f} {ox:.3f} {oy:.3f} cm\n"
        f"/Im0 Do\nQ\n"
    ).encode()

    objects = [
        b"<< /Type /Catalog /Pages 2 0 R >>",
        b"<< /Type /Pages /Kids [3 0 R] /Count 1 >>",
        ("<< /Type /Page /Parent 2 0 R /MediaBox [0 0 %.2f %.2f] "
         "/Resources << /XObject << /Im0 4 0 R >> >> /Contents 5 0 R >>"
         % (page_w, page_h)).encode(),
        ("<< /Type /XObject /Subtype /Image /Width %d /Height %d "
         "/ColorSpace /DeviceRGB /BitsPerComponent 8 /Filter /DCTDecode "
         "/Length %d >>" % (w, h, len(data))).encode(),
        ("<< /Length %d >>" % len(content)).encode(),
    ]

    out = bytearray(b"%PDF-1.4\n%\xe2\xe3\xcf\xd3\n")
    offsets = [0]
    for i, obj in enumerate(objects, 1):
        offsets.append(len(out))
        out += f"{i} 0 obj\n".encode() + obj + b"\n"
        if i == 4:
            out += b"stream\n" + data + b"\nendstream\n"
        elif i == 5:
            out += b"stream\n" + content + b"endstream\n"
        out += b"endobj\n"

    xref_pos = len(out)
    out += f"xref\n0 {len(objects)+1}\n".encode()
    out += b"0000000000 65535 f \n"
    for off in offsets[1:]:
        out += f"{off:010d} 00000 n \n".encode()
    out += ("trailer\n<< /Size %d /Root 1 0 R >>\nstartxref\n%d\n%%%%EOF\n"
            % (len(objects) + 1, xref_pos)).encode()

    dst.write_bytes(out)
    print(f"wrote {dst} ({w}x{h} jpeg -> {page_w:.0f}x{page_h:.0f} pt page)")


if __name__ == "__main__":
    main()
