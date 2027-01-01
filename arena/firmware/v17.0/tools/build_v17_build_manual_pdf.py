#!/usr/bin/env python3
"""build_v17_build_manual_pdf.py — Persian (RTL) PDF build manual for the
FelezJoo PI v17 metal detector.

Why a hand-rolled PDF writer: the repo has no reportlab/weasyprint and the
sandbox has no system package manager.  This module writes a PDF 1.4 file
directly, embedding the Vazirmatn TrueType subset, and does Persian
shaping itself:

  * text is shaped with arabic_reshaper + python-bidi (already a build
    dependency of the web dashboard tooling),
  * every glyph is drawn as a filled path built from the TrueType
    quadratic outlines (Q -> two cubic segments), which avoids needing a
    full text-shaping-free PDF font pipeline and keeps the file small.

Wiring figures are drawn with the same primitive set, so the whole book is
one self-contained, printable A5/portrait document.

Usage:  python3 tools/build_v17_build_manual_pdf.py docs/FelezJoo_v17_Build_Manual_FA.pdf
"""
from __future__ import annotations

import struct
import sys
import zlib
from pathlib import Path

# ---------------------------------------------------------------------------
# TrueType loading (only what this manual needs: cmap 4, glyf, loca, hmtx)
# ---------------------------------------------------------------------------


class TTF:
    def __init__(self, path: Path):
        self.data = path.read_bytes()
        self.tables = {}
        num = struct.unpack(">H", self.data[4:6])[0]
        for i in range(num):
            off = 12 + 16 * i
            tag = self.data[off:off + 4].decode("latin-1")
            toff, tlen = struct.unpack(">II", self.data[off + 8:off + 16])
            self.tables[tag] = (toff, tlen)

        head = self.tables["head"][0]
        self.units_per_em = struct.unpack(">H", self.data[head + 18:head + 20])[0]
        self.index_to_loc = struct.unpack(">h", self.data[head + 50:head + 52])[0]

        hhea = self.tables["hhea"][0]
        self.ascent = struct.unpack(">h", self.data[hhea + 4:hhea + 6])[0]
        self.descent = struct.unpack(">h", self.data[hhea + 6:hhea + 8])[0]
        self.num_hmetrics = struct.unpack(">H", self.data[hhea + 34:hhea + 36])[0]

        maxp = self.tables["maxp"][0]
        self.num_glyphs = struct.unpack(">H", self.data[maxp + 4:maxp + 6])[0]

        self._read_cmap()
        self._read_loca()
        self._read_hmtx()
        self._cache: dict[int, tuple] = {}

    def _read_cmap(self):
        off = self.tables["cmap"][0]
        n = struct.unpack(">H", self.data[off + 2:off + 4])[0]
        best = None
        for i in range(n):
            pid, eid, sub = struct.unpack(">HHI", self.data[off + 4 + 8 * i:off + 12 + 8 * i])
            fmt = struct.unpack(">H", self.data[off + sub:off + sub + 2])[0]
            if (pid, eid) in ((3, 1), (3, 10), (0, 3), (0, 4)) and fmt == 4:
                best = sub
                break
            if fmt == 4 and best is None:
                best = sub
        if best is None:
            raise RuntimeError("no cmap format 4 subtable")
        t = off + best
        segx2 = struct.unpack(">H", self.data[t + 6:t + 8])[0]
        seg = segx2 // 2
        end = t + 14
        start = end + segx2 + 2
        delta = start + segx2
        range_off = delta + segx2
        self.cmap = {}
        for i in range(seg):
            e = struct.unpack(">H", self.data[end + 2 * i:end + 2 * i + 2])[0]
            s = struct.unpack(">H", self.data[start + 2 * i:start + 2 * i + 2])[0]
            d = struct.unpack(">h", self.data[delta + 2 * i:delta + 2 * i + 2])[0]
            ro = struct.unpack(">H", self.data[range_off + 2 * i:range_off + 2 * i + 2])[0]
            for cp in range(s, min(e, 0xFFFF) + 1):
                if ro == 0:
                    g = (cp + d) & 0xFFFF
                else:
                    gi = range_off + 2 * i + ro + 2 * (cp - s)
                    g = struct.unpack(">H", self.data[gi:gi + 2])[0]
                    if g:
                        g = (g + d) & 0xFFFF
                if g:
                    self.cmap[cp] = g

    def _read_loca(self):
        off = self.tables["loca"][0]
        n = self.num_glyphs + 1
        if self.index_to_loc == 0:
            self.loca = [2 * struct.unpack(">H", self.data[off + 2 * i:off + 2 * i + 2])[0]
                         for i in range(n)]
        else:
            self.loca = [struct.unpack(">I", self.data[off + 4 * i:off + 4 * i + 4])[0]
                         for i in range(n)]

    def _read_hmtx(self):
        off = self.tables["hmtx"][0]
        self.adv = []
        last = 0
        for i in range(self.num_glyphs):
            if i < self.num_hmetrics:
                last = struct.unpack(">H", self.data[off + 4 * i:off + 4 * i + 2])[0]
            self.adv.append(last)

    def gid(self, ch: str) -> int:
        return self.cmap.get(ord(ch), 0)

    def advance(self, ch: str) -> float:
        return self.adv[self.gid(ch)] / self.units_per_em

    def contours(self, ch: str):
        """Return list of contours, each a list of (x, y, on_curve) in em units."""
        g = self.gid(ch)
        if g in self._cache:
            return self._cache[g]
        start = self.loca[g]
        end = self.loca[g + 1] if g + 1 < len(self.loca) else start
        if start >= end:
            self._cache[g] = []
            return []
        off = self.tables["glyf"][0] + start
        ncont = struct.unpack(">h", self.data[off:off + 2])[0]
        if ncont < 0:
            return self.contours_by_gid(g)
        return self._parse_simple(g, off, ncont)

    # -- composite glyphs (needed for the Arabic presentation forms) -------
    def _composite(self, g: int, p: int):
        d = self.data
        out = []
        more = True
        while more:
            flags, gidx = struct.unpack(">HH", d[p:p + 4])
            p += 4
            dx = dy = 0
            a, b, c, e = 1.0, 0.0, 0.0, 1.0             # x' = a*x + c*y + dx
            if flags & 0x0001:                           # ARG_1_AND_2_ARE_WORDS
                if flags & 0x0002:
                    a1, a2 = struct.unpack(">hh", d[p:p + 4])
                else:
                    a1, a2 = struct.unpack(">HH", d[p:p + 4])
                p += 4
            else:
                if flags & 0x0002:
                    a1, a2 = struct.unpack(">bb", d[p:p + 2])
                else:
                    a1, a2 = struct.unpack(">BB", d[p:p + 2])
                p += 2
            if flags & 0x0008:                           # WE_HAVE_A_SCALE
                sc = struct.unpack(">h", d[p:p + 2])[0] / 16384.0
                p += 2
                a = e = sc
            elif flags & 0x0040:                         # X_AND_Y_SCALE
                sx, sy = struct.unpack(">hh", d[p:p + 4])
                p += 4
                a, e = sx / 16384.0, sy / 16384.0
            elif flags & 0x0080:                         # 2x2 transform
                vals = struct.unpack(">hhhh", d[p:p + 8])
                p += 8
                a, b, c, e = [v / 16384.0 for v in vals]
            # component offsets are in font units already
            for con in self.contours_by_gid(gidx):
                out.append([(a * px + c * py + a1 / self.units_per_em,
                             b * px + e * py + a2 / self.units_per_em, on)
                            for px, py, on in con])
            more = bool(flags & 0x0020)                  # MORE_COMPONENTS
        return out

    def contours_by_gid(self, g: int):
        if g in self._cache:
            return self._cache[g]
        start = self.loca[g]
        end = self.loca[g + 1] if g + 1 < len(self.loca) else start
        if start >= end:
            self._cache[g] = []
            return []
        off = self.tables["glyf"][0] + start
        ncont = struct.unpack(">h", self.data[off:off + 2])[0]
        if ncont < 0:
            r = self._composite(g, off + 10)
            self._cache[g] = r
            return r
        # simple glyph: reuse the main path with a fake char by temporarily
        # inserting a cmap entry, easiest is to re-run the parser inline
        return self._parse_simple(g, off, ncont)

    def _parse_simple(self, g, off, ncont):
        d = self.data
        p = off + 10
        endpts = [struct.unpack(">H", d[p + 2 * i:p + 2 * i + 2])[0] for i in range(ncont)]
        p += 2 * ncont
        npts = (endpts[-1] + 1) if endpts else 0
        ilen = struct.unpack(">H", d[p:p + 2])[0]
        p += 2 + ilen
        flags = []
        while len(flags) < npts:
            f = d[p]
            p += 1
            flags.append(f)
            if f & 8:
                r = d[p]
                p += 1
                flags.extend([f] * r)
        flags = flags[:npts]
        xs, v = [], 0
        for f in flags:
            if f & 2:
                dx = d[p]; p += 1
                v += dx if f & 16 else -dx
            elif not (f & 16):
                v += struct.unpack(">h", d[p:p + 2])[0]; p += 2
            xs.append(v)
        ys, v = [], 0
        for f in flags:
            if f & 4:
                dy = d[p]; p += 1
                v += dy if f & 32 else -dy
            elif not (f & 32):
                v += struct.unpack(">h", d[p:p + 2])[0]; p += 2
            ys.append(v)
        out, i0 = [], 0
        for e in endpts:
            out.append([(xs[i] / self.units_per_em, ys[i] / self.units_per_em,
                         flags[i] & 1) for i in range(i0, e + 1)])
            i0 = e + 1
        self._cache[g] = out
        return out


# ---------------------------------------------------------------------------
# PDF writer with RTL text and vector figures
# ---------------------------------------------------------------------------


def pdf_escape(s: str) -> str:
    return s.replace("\\", "\\\\").replace("(", "\\(").replace(")", "\\)")


class PDF:
    PAGE_W, PAGE_H = 419.53, 595.28          # A5 portrait in points

    def __init__(self, regular: TTF, bold: TTF):
        self.fonts = {"F1": regular, "F2": bold}
        self.pages: list[bytes] = []
        self.ops: list[str] = []

    # -- drawing primitives -------------------------------------------------
    def _c(self, *a):
        self.ops.append(" ".join("%.3f" % v for v in a))

    def rect(self, x, y, w, h, fill=None, stroke=None, width=1.0, r=0):
        if r > 0:
            self._c_roundrect(x, y, w, h, r, fill, stroke, width)
            return
        path = f"{x:.3f} {y:.3f} {w:.3f} {h:.3f} re"
        self._paint(path, fill, stroke, width)

    def _c_roundrect(self, x, y, w, h, r, fill, stroke, width):
        k = 0.5523 * r
        p = (f"{x + r:.3f} {y:.3f} m "
             f"{x + w - r:.3f} {y:.3f} l "
             f"{x + w - r + k:.3f} {y:.3f} {x + w:.3f} {y + r - k:.3f} {x + w:.3f} {y + r:.3f} c "
             f"{x + w:.3f} {y + h - r:.3f} l "
             f"{x + w:.3f} {y + h - r + k:.3f} {x + w - r + k:.3f} {y + h:.3f} {x + w - r:.3f} {y + h:.3f} c "
             f"{x + r:.3f} {y + h:.3f} l "
             f"{x + r - k:.3f} {y + h:.3f} {x:.3f} {y + h - r + k:.3f} {x:.3f} {y + h - r:.3f} c "
             f"{x:.3f} {y + r:.3f} l "
             f"{x:.3f} {y + r - k:.3f} {x + r - k:.3f} {y:.3f} {x + r:.3f} {y:.3f} c h")
        self._paint(p, fill, stroke, width)

    def _paint(self, path, fill, stroke, width):
        self.ops.append("q")
        if fill:
            self.ops.append("%.3f %.3f %.3f rg" % fill)
        if stroke:
            self.ops.append("%.3f %.3f %.3f RG" % stroke)
            self.ops.append("%.2f w" % width)
        self.ops.append(path)
        self.ops.append("B" if (fill and stroke) else ("f" if fill else "S"))
        self.ops.append("Q")

    def line(self, x0, y0, x1, y1, color=(0.3, 0.4, 0.5), width=0.6, dash=None):
        d = "[%s] 0 d" % (" ".join(str(v) for v in dash)) if dash else "[] 0 d"
        self.ops.append("q %s %.3f %.3f %.3f RG %.2f w %.3f %.3f m %.3f %.3f l S Q"
                        % (d, *color, width, x0, y0, x1, y1))

    def circle(self, cx, cy, r, fill=None, stroke=None, width=0.7):
        k = 0.5523 * r
        p = (f"{cx + r:.3f} {cy:.3f} m "
             f"{cx + r:.3f} {cy + k:.3f} {cx + k:.3f} {cy + r:.3f} {cx:.3f} {cy + r:.3f} c "
             f"{cx - k:.3f} {cy + r:.3f} {cx - r:.3f} {cy + k:.3f} {cx - r:.3f} {cy:.3f} c "
             f"{cx - r:.3f} {cy - k:.3f} {cx - k:.3f} {cy - r:.3f} {cx:.3f} {cy - r:.3f} c "
             f"{cx + k:.3f} {cy - r:.3f} {cx + r:.3f} {cy - k:.3f} {cx + r:.3f} {cy:.3f} c h")
        self._paint(p, fill, stroke, width)

    # -- text ---------------------------------------------------------------
    def _glyph_path(self, font: TTF, ch: str, x: float, y: float, size: float) -> str:
        """Filled path for one glyph, baseline at (x, y)."""
        parts = []
        for con in font.contours(ch):
            pts = [(x + px * size, y + py * size, on) for px, py, on in con]
            # close degenerate contour
            n = len(pts)
            if n < 2:
                continue
            start_idx, start_pt = self._find_start(pts)
            parts.append(self._contour_path(pts, start_idx, start_pt))
        return "\n".join(parts)

    @staticmethod
    def _mid(a, b):
        return ((a[0] + b[0]) / 2, (a[1] + b[1]) / 2, True)

    def _find_start(self, pts):
        n = len(pts)
        for i, p in enumerate(pts):
            if p[2]:
                return i, p
        # all off-curve: implicit on-curve midpoint of first two
        return 0, self._mid(pts[0], pts[1])

    def _contour_path(self, pts, start_idx, start_pt):
        n = len(pts)
        seq = [pts[(start_idx + i) % n] for i in range(1, n + 1)]
        out = ["%.2f %.2f m" % (start_pt[0], start_pt[1])]
        i = 0
        prev = start_pt
        while i < len(seq):
            p = seq[i]
            if p[2]:
                out.append("%.2f %.2f l" % (p[0], p[1]))
                prev = p
                i += 1
            else:
                nxt = seq[(i + 1) % len(seq)]
                end = nxt if nxt[2] else self._mid(p, nxt)
                c1 = (prev[0] + 2 / 3 * (p[0] - prev[0]), prev[1] + 2 / 3 * (p[1] - prev[1]))
                c2 = (end[0] + 2 / 3 * (p[0] - end[0]), end[1] + 2 / 3 * (p[1] - end[1]))
                out.append("%.2f %.2f %.2f %.2f %.2f %.2f c" % (*c1, *c2, *end[:2]))
                prev = end
                i += 2 if nxt[2] else 1
        out.append("h")
        return "\n".join(out)

    def text(self, x, y, s, size=9, font="F1", color=(0.1, 0.1, 0.12), align="right"):
        """Draws Persian-correct text using glyph outlines (no viewer needed).

        align='right' -> the run ENDS at x (RTL normal case)
        align='center'-> the run is centred on x
        align='left'  -> the run STARTS at x
        """
        f = self.fonts[font]
        total = sum(f.advance(c) for c in s) * size
        if align == "right":
            x0 = x - total
        elif align == "center":
            x0 = x - total / 2
        else:
            x0 = x
        path = []
        cx = x0
        for ch in s:
            if f.gid(ch):
                path.append(self._glyph_path(f, ch, cx, y, size))
            cx += f.advance(ch) * size
        if not path:
            return
        self.ops.append("q %.3f %.3f %.3f rg" % color)
        self.ops.append("\n".join(path))
        self.ops.append("f Q")

    def latin(self, x, y, s, size=8, font="F1", color=(0.1, 0.1, 0.12), align="left"):
        self.text(x, y, s, size, font, color, align)

    # -- page management ----------------------------------------------------
    def new_page(self):
        if self.ops:
            self.pages.append("\n".join(self.ops).encode("latin-1", "replace"))
        self.ops = []
        return self

    def save(self, path: Path):
        if self.ops:
            self.pages.append("\n".join(self.ops).encode("latin-1", "replace"))
            self.ops = []

        objs = [b"", b""]                          # 1 catalog, 2 pages
        page_ids = []
        for content in self.pages:
            content_id = len(objs) + 2
            page_id = len(objs) + 1
            objs.append(("<< /Type /Page /Parent 2 0 R /MediaBox [0 0 %.2f %.2f] "
                         "/Resources << /Font << /F1 %d 0 R /F2 %d 0 R >> >> "
                         "/Contents %d 0 R >>" %
                         (self.PAGE_W, self.PAGE_H,
                          len(objs) + 4, len(objs) + 5, content_id)).encode())
            packed = zlib.compress(content, 9)
            objs.append(("<< /Length %d /Filter /FlateDecode >>\nstream\n" % len(packed)).encode()
                        + packed + b"\nendstream")
            page_ids.append(page_id)
        # fonts are declared as empty Type0 placeholders replaced below
        objs[0] = b"<< /Type /Catalog /Pages 2 0 R >>"
        objs[1] = ("<< /Type /Pages /Kids [%s] /Count %d >>" %
                   (" ".join("%d 0 R" % p for p in page_ids), len(page_ids))).encode()

        # The glyphs are vector paths, so the PDF needs no font program at
        # all; drop the /Font resources to keep the file tiny.
        fixed = []
        for o in objs:
            if b"/Font << /F1" in o:
                head, rest = o.split(b"/Font << /F1", 1)
                tail = rest.split(b" >> >>", 1)[1]
                o = head + b">> " + tail
            fixed.append(o)
        objs = fixed

        out = bytearray(b"%PDF-1.4\n%\xe2\xe3\xcf\xd3\n")
        offsets = [0]
        for i, obj in enumerate(objs, 1):
            offsets.append(len(out))
            out += f"{i} 0 obj\n".encode() + obj + b"\nendobj\n"
        xref = len(out)
        out += f"xref\n0 {len(objs) + 1}\n".encode() + b"0000000000 65535 f \n"
        for off in offsets[1:]:
            out += f"{off:010d} 00000 n \n".encode()
        out += ("trailer\n<< /Size %d /Root 1 0 R >>\nstartxref\n%d\n%%%%EOF\n"
                % (len(objs) + 1, xref)).encode()
        path.write_bytes(out)
        return len(self.pages), len(out)


# ---------------------------------------------------------------------------
# Shape helper: reshaper + bidi, then a tiny cache
# ---------------------------------------------------------------------------
try:
    import arabic_reshaper
    from bidi.algorithm import get_display
except ImportError:  # pragma: no cover
    print("install arabic_reshaper + python-bidi first (see tools/README)")
    raise


def fa(s: str) -> str:
    return get_display(arabic_reshaper.reshape(s))


def main():
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from build_manual_content import build_book            # local sibling module

    here = Path(__file__).resolve().parent
    fonts = here / "fonts"
    pdf = PDF(TTF(fonts / "Vazirmatn-Regular.ttf"),
              TTF(fonts / "Vazirmatn-Bold.ttf"))
    build_book(pdf, fa)
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("docs/FelezJoo_v17_Build_Manual_FA.pdf")
    pages, size = pdf.save(out)
    print(f"wrote {out} — {pages} pages, {size/1024:.0f} KB")


if __name__ == "__main__":
    main()
