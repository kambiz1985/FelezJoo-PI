/* =====================================================================
 * FelezJoo PI v17.3 — on-device HUD (ST7789 172x320, portrait)
 * ---------------------------------------------------------------------
 * This file is the *layout brain* of the new first screen.  It is plain
 * C++17 with no Arduino headers:
 *
 *   - the ESP32 firmware renders it into a framebuffer and pushes it with
 *     TFT_eSPI (a 40-row band mode keeps RAM at ~14 KB if needed),
 *   - tools/hud_preview.cpp renders the very same code to PNG on the PC,
 *     so the design can be reviewed and diffed without hardware,
 *   - tests/test_v17.cpp unit-tests the model derivation (meter scale,
 *     battery %, class names, overload rules) so the phone app and the
 *     device always show identical numbers.
 *
 * Coordinates are absolute screen pixels (0..171 x, 0..319 y).  A Surface
 * is a horizontal band: it knows its first absolute row (y0) and silently
 * clips everything outside, so the same draw calls work for the banded
 * device path and for whole-frame previews.
 * ===================================================================== */
#ifndef FJ_HUD_H
#define FJ_HUD_H

#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

#include "fj_font57.h"

namespace fjhud {

/* ------------------------------------------------------------------ */
/* RGB565 helpers                                                     */
/* ------------------------------------------------------------------ */
static inline uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
    return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}
static inline uint16_t hex565(uint32_t v) {
    return rgb565((uint8_t)(v >> 16), (uint8_t)(v >> 8), (uint8_t)v);
}
/* t = 0 -> a, t = 255 -> b */
static inline uint16_t mix565(uint16_t a, uint16_t b, int t) {
    if (t <= 0) return a;
    if (t >= 255) return b;
    const int r = ((a >> 11) & 0x1F) * (255 - t) / 255 + ((b >> 11) & 0x1F) * t / 255;
    const int g = ((a >> 5) & 0x3F) * (255 - t) / 255 + ((b >> 5) & 0x3F) * t / 255;
    const int bl = (a & 0x1F) * (255 - t) / 255 + (b & 0x1F) * t / 255;
    return (uint16_t)((r << 11) | (g << 5) | bl);
}
static inline int clampi(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

/* ------------------------------------------------------------------ */
/* Theme                                                              */
/* ------------------------------------------------------------------ */
struct Theme {
    uint16_t bg, panel, panel2, line;
    uint16_t txt, dim, dimmer;
    uint16_t cyan, green, yellow, orange, red, blue, violet, white;
    uint16_t ingotIron, ingotNonfe, ingotGold, ingotVoid;
};

static const Theme THEME_DARK = {
    /* bg       panel    panel2   line */
    hex565(0x050A0F), hex565(0x0B161F), hex565(0x10222E), hex565(0x16323F),
    /* txt      dim      dimmer */
    hex565(0xE8F6FB), hex565(0x7F9BAB), hex565(0x44606E),
    /* cyan     green    yellow   orange   red      blue     violet   white */
    hex565(0x2EE6E6), hex565(0x3EE089), hex565(0xFFCF4D), hex565(0xFF9A3C),
    hex565(0xFF5D5D), hex565(0x5AA9FF), hex565(0xB98CFF), hex565(0xFFFFFF),
    /* ingots */
    hex565(0x8A99A3), hex565(0x27B5B5), hex565(0xE5B93A), hex565(0x8E6CFF),
};
static const Theme THEME_LIGHT = {
    hex565(0xEDF2F5), hex565(0xFFFFFF), hex565(0xE3ECF0), hex565(0xC7D8DF),
    hex565(0x0A1A24), hex565(0x4E6B79), hex565(0x8AA4B0),
    hex565(0x0E8F8F), hex565(0x1B9A52), hex565(0xB77900), hex565(0xD9660C),
    hex565(0xD01F1F), hex565(0x1F6FD0), hex565(0x6E43D8), hex565(0x0F2A38),
    hex565(0x6E7C85), hex565(0x118C8C), hex565(0xC79A12), hex565(0x6A49E0),
};
static inline const Theme &theme(int idx) { return idx == 1 ? THEME_LIGHT : THEME_DARK; }

/* ------------------------------------------------------------------ */
/* Surface — clipped band framebuffer                                 */
/* ------------------------------------------------------------------ */
class Surface {
public:
    Surface(uint16_t *px, int w, int h, int y0) : px_(px), w_(w), h_(h), y0_(y0) {}

    int W() const { return w_; }
    int H() const { return h_; }
    int Y0() const { return y0_; }

    void clear(uint16_t c) {
        for (int i = 0; i < w_ * h_; ++i) px_[i] = c;
    }

    void px(int x, int y, uint16_t c, uint8_t a = 255) {
        const int ry = y - y0_;
        if (x < 0 || x >= w_ || ry < 0 || ry >= h_) return;
        uint16_t *p = &px_[ry * w_ + x];
        *p = (a >= 255) ? c : mix565(*p, c, a);
    }

    void rect(int x, int y, int w, int h, uint16_t c, uint8_t a = 255) {
        for (int yy = y; yy < y + h; ++yy) hline(x, yy, w, c, a);
    }

    void hline(int x, int y, int w, uint16_t c, uint8_t a = 255) {
        const int ry = y - y0_;
        if (ry < 0 || ry >= h_ || w <= 0) return;
        int x0 = x, x1 = x + w;
        if (x0 < 0) x0 = 0;
        if (x1 > w_) x1 = w_;
        if (x1 <= x0) return;
        uint16_t *row = &px_[ry * w_];
        if (a >= 255) {
            for (int i = x0; i < x1; ++i) row[i] = c;
        } else {
            for (int i = x0; i < x1; ++i) row[i] = mix565(row[i], c, a);
        }
    }

    void vline(int x, int y, int h, uint16_t c, uint8_t a = 255) {
        for (int yy = y; yy < y + h; ++yy) px(x, yy, c, a);
    }

    void frame(int x, int y, int w, int h, uint16_t c, uint8_t a = 255) {
        if (w <= 0 || h <= 0) return;
        hline(x, y, w, c, a); hline(x, y + h - 1, w, c, a);
        vline(x, y, h, c, a); vline(x + w - 1, y, h, c, a);
    }

    /* Filled rounded rectangle (r <= 0 = square corners). */
    void roundRect(int x, int y, int w, int h, int r, uint16_t c, uint8_t a = 255) {
        if (r <= 0) { rect(x, y, w, h, c, a); return; }
        if (r * 2 > h) r = h / 2;
        if (r * 2 > w) r = w / 2;
        for (int yy = 0; yy < h; ++yy) {
            int inset = 0;
            if (yy < r || yy >= h - r) {
                const int dy = (yy < r) ? (r - yy - 1) : (yy - (h - r));
                inset = r - (int)(sqrtf((float)(r * r - dy * dy)) + 0.5f);
            }
            hline(x + inset, y + yy, w - 2 * inset, c, a);
        }
    }

    /* 1 px rounded outline. */
    void roundFrame(int x, int y, int w, int h, int r, uint16_t c, uint8_t a = 255) {
        if (r <= 0) { frame(x, y, w, h, c, a); return; }
        if (r * 2 > h) r = h / 2;
        if (r * 2 > w) r = w / 2;
        hline(x + r, y, w - 2 * r, c, a);
        hline(x + r, y + h - 1, w - 2 * r, c, a);
        vline(x, y + r, h - 2 * r, c, a);
        vline(x + w - 1, y + r, h - 2 * r, c, a);
        for (int k = 0; k <= r; ++k) {
            const int dx = r - (int)(sqrtf((float)(r * r - k * k)) + 0.5f);
            px(x + dx, y + k, c, a);
            px(x + w - 1 - dx, y + k, c, a);
            px(x + dx, y + h - 1 - k, c, a);
            px(x + w - 1 - dx, y + h - 1 - k, c, a);
        }
    }

    void disc(int cx, int cy, int r, uint16_t c, uint8_t a = 255) {
        if (r <= 0) return;
        for (int dy = -r; dy <= r; ++dy) {
            const int span = (int)(sqrtf((float)(r * r - dy * dy)) + 0.5f);
            hline(cx - span, cy + dy, span * 2 + 1, c, a);
        }
    }

    void circle(int cx, int cy, int r, uint16_t c, uint8_t a = 255, int th = 1) {
        if (th <= 1) {
            int x = r, y = 0, err = 1 - r;
            while (x >= y) {
                px(cx + x, cy + y, c, a); px(cx + y, cy + x, c, a);
                px(cx - y, cy + x, c, a); px(cx - x, cy + y, c, a);
                px(cx - x, cy - y, c, a); px(cx - y, cy - x, c, a);
                px(cx + y, cy - x, c, a); px(cx + x, cy - y, c, a);
                ++y;
                if (err < 0) { err += 2 * y + 1; }
                else { --x; err += 2 * (y - x) + 1; }
            }
        } else {
            for (int dy = -r; dy <= r; ++dy) {
                const int yo = (int)(sqrtf((float)(r * r - dy * dy)) + 0.5f);
                const int ri = r - th;
                int yi = -1;
                if (dy > -ri && dy < ri) yi = (int)(sqrtf((float)(ri * ri - dy * dy)) + 0.5f);
                if (yi < 0) hline(cx - yo, cy + dy, yo * 2 + 1, c, a);
                else {
                    hline(cx - yo, cy + dy, yo - yi, c, a);
                    hline(cx + yi, cy + dy, yo - yi, c, a);
                }
            }
        }
    }

    void line(int x0, int y0, int x1, int y1, int th, uint16_t c, uint8_t a = 255) {
        int dx = x1 - x0, dy = y1 - y0;
        const int adx = dx < 0 ? -dx : dx, ady = dy < 0 ? -dy : dy;
        const int steps = adx > ady ? adx : ady;
        if (th <= 1) {
            if (steps == 0) { px(x0, y0, c, a); return; }
            for (int i = 0; i <= steps; ++i)
                px(x0 + dx * i / steps, y0 + dy * i / steps, c, a);
            return;
        }
        /* thick line = soft brush (round caps make the gauge needle clean) */
        const int rad = th / 2;
        if (steps == 0) { disc(x0, y0, rad, c, a); return; }
        for (int i = 0; i <= steps; ++i) {
            const int x = x0 + dx * i / steps;
            const int y = y0 + dy * i / steps;
            if (!rad) px(x, y, c, a); else disc(x, y, rad, c, a);
        }
    }

    /* Angular wedge (slice of an annulus). a0..a1 radians, 0 = +x, y grows down. */
    void wedge(int cx, int cy, int rOut, int rIn, float a0, float a1,
               uint16_t c, uint8_t a = 255, int th = 0) {
        if (a1 < a0) { const float tt = a0; a0 = a1; a1 = tt; }
        if (rOut <= 0) return;
        if (rIn >= rOut) rIn = rOut - 1;
        const int steps = clampi((int)((a1 - a0) * (float)rOut * 1.3f) + 2, 8, 520);
        for (int i = 0; i <= steps; ++i) {
            const float ang = a0 + (a1 - a0) * (float)i / (float)steps;
            const float cs = cosf(ang), sn = sinf(ang);
            const int xo = cx + (int)(cs * (float)rOut + 0.5f);
            const int yo = cy + (int)(sn * (float)rOut + 0.5f);
            const int xi = cx + (int)(cs * (float)rIn + 0.5f);
            const int yi = cy + (int)(sn * (float)rIn + 0.5f);
            if (th > 0) {
                /* radial tick of thickness th (for the scale ticks) */
                line(xi, yi, xo, yo, th, c, a);
            } else {
                line(xi, yi, xo, yo, 1, c, a);
                line(xi + 1, yi, xo + 1, yo, 1, c, a);
            }
        }
    }

    /* Scanline polygon fill (even-odd), pts = x0,y0,x1,y1,... */
    void poly(const int16_t *pts, int n, uint16_t c, uint8_t a = 255) {
        if (n < 3) return;
        int yMin = pts[1], yMax = pts[1];
        for (int i = 1; i < n; ++i) {
            const int y = pts[i * 2 + 1];
            if (y < yMin) yMin = y;
            if (y > yMax) yMax = y;
        }
        if (yMax < y0_ - 1 || yMin > y0_ + h_) return;
        for (int y = yMin; y <= yMax; ++y) {
            int xs[16];
            int nx = 0;
            for (int i = 0; i < n && nx < 15; ++i) {
                const int j = (i + 1) % n;
                const int yi = pts[i * 2 + 1], yj = pts[j * 2 + 1];
                if ((yi <= y && yj > y) || (yj <= y && yi > y)) {
                    const int xi = pts[i * 2], xj = pts[j * 2];
                    xs[nx++] = xi + (y - yi) * (xj - xi) / (yj - yi);
                }
            }
            for (int i = 1; i < nx; i += 2) {
                int x0 = xs[i - 1], x1 = xs[i];
                if (x0 > x1) { const int tt = x0; x0 = x1; x1 = tt; }
                hline(x0, y, x1 - x0 + 1, c, a);
            }
        }
    }

private:
    uint16_t *px_;
    int w_, h_, y0_;
};

/* ------------------------------------------------------------------ */
/* 5x7 text                                                           */
/* ------------------------------------------------------------------ */
static inline int textW(const char *s, int scale) {
    int n = 0;
    while (s && *s++) ++n;
    return n ? n * 6 * scale - scale : 0;
}

static inline void text(Surface &s, int x, int y, int scale, uint16_t c,
                        const char *str, uint8_t a = 255) {
    for (; str && *str; ++str) {
        const uint8_t *g = FONT5X7[FONT5X7_MAP[(unsigned char)*str & 0x7F]];
        for (int cx = 0; cx < 5; ++cx) {
            const uint8_t col = g[cx];
            if (!col) continue;
            for (int cy = 0; cy < 7; ++cy) {
                if (col & (1u << cy)) s.rect(x + cx * scale, y + cy * scale, scale, scale, c, a);
            }
        }
        x += 6 * scale;
    }
}
static inline void textCenter(Surface &s, int cx, int y, int scale, uint16_t c,
                              const char *str, uint8_t a = 255) {
    text(s, cx - textW(str, scale) / 2, y, scale, c, str, a);
}
static inline void textRight(Surface &s, int xr, int y, int scale, uint16_t c,
                             const char *str, uint8_t a = 255) {
    text(s, xr - textW(str, scale), y, scale, c, str, a);
}

/* 1-bit sprite blit (Persian wordmarks and other pre-rendered art). */
static inline void blit1bpp(Surface &s, int x, int y, const uint8_t *bits,
                            int w, int h, uint16_t c, uint8_t a = 255) {
    const int stride = (w + 7) / 8;
    for (int cy = 0; cy < h; ++cy) {
        const uint8_t *row = bits + cy * stride;
        for (int cx = 0; cx < w; ++cx) {
            if (row[cx >> 3] & (0x80 >> (cx & 7))) s.px(x + cx, y + cy, c, a);
        }
    }
}

/* Persian wordmarks — pre-rendered by tools/gen_hud_brand.py (fj_brand.h) */
void brandFJ(Surface &s, int x, int y, uint16_t c, uint8_t a = 255);
void brandPI(Surface &s, int x, int y, uint16_t c, uint8_t a = 255);

/* ------------------------------------------------------------------ */
/* Model — the single place that turns telemetry into screen values   */
/* ------------------------------------------------------------------ */
struct Input {
    bool     linked = false;
    uint32_t age_ms = 99999;
    int32_t  strength = 0;
    int32_t  threshold = 8;
    int32_t  noise = 4;
    int16_t  id10 = -1;
    int16_t  fe = -1;
    int16_t  depth_cm = -1;
    int16_t  battery_mv = 0;
    int16_t  snr_x10 = 0;
    uint8_t  cls = 0;
    uint8_t  flags = 0;
    uint8_t  sens = 10;
    uint8_t  confidence = 0;
    uint8_t  mode = 0;          /* 0=PI 1=3D 2=GEO */
    bool     scanning = false;
    bool     wifi = true;
    int16_t  points = 0;
    const uint16_t *curve = 0;  /* 40 ET samples (nullable) */
    bool     curve_active = false;
};

enum : uint8_t { CLS_NONE = 0, CLS_IRON = 1, CLS_NONFE = 2, CLS_GOLD = 3,
                 CLS_VOID = 4, CLS_OVER = 5, CLS_UNKNOWN = 6, CLS_SOIL = 7 };

struct Model {
    int  sigPct = 0, thrPct = 0;
    int  noiseLvl = 0;        /* 0 low, 1 medium, 2 high */
    int  snr10 = 0;
    int  cls = 0;
    int  id10 = -1;
    int  depthCm = -1;
    int  conf = 0;
    int  batteryPct = -1;     /* -1 = unknown */
    int  sens = 10;
    bool linked = false, scanning = false, overload = false, lowBat = false;
    bool wifi = true, golden = false, haveTarget = false;
    const char *clsName = "NONE";
    const char *model = "PI";
    uint8_t mode = 0;
};

/* Signal scale shared with the phone app (see meterScale() in index.html). */
static inline int meterScale(int32_t threshold) {
    const int v = (int)threshold * 6;
    return v > 120 ? v : 120;
}
/* 3S pack: 9.0 V empty .. 12.6 V full (3.0..4.2 V per cell). */
/* 12 V pack model: 9.0 V = empty (0 %), 12.6 V = full (100 %).
 * Anything outside 3.0..21.0 V is treated as "no battery reading" so the
 * HUD shows --.- instead of inventing a percentage for a floating pin. */
static const int BAT_MIN_MV = 3000;
static const int BAT_MAX_MV = 21000;
static inline int batteryPercent(int mv) {
    if (mv < BAT_MIN_MV || mv > BAT_MAX_MV) return -1;
    return clampi((mv * 100 - 900000) / 3600, 0, 100);
}

inline Model derive(const Input &in) {
    Model m;
    const int fs = meterScale(in.threshold);
    m.sigPct = clampi((int)in.strength * 100 / fs, 0, 100);
    m.thrPct = clampi((int)in.threshold * 100 / fs, 0, 100);
    m.noiseLvl = in.noise < 64 ? 0 : (in.noise < 256 ? 1 : 2);
    m.snr10 = (int)in.snr_x10;
    m.cls = in.cls > (int)CLS_SOIL ? (int)CLS_UNKNOWN : (int)in.cls;
    m.id10 = in.id10;
    m.depthCm = in.depth_cm;
    m.conf = clampi((int)in.confidence, 0, 100);
    m.batteryPct = batteryPercent(in.battery_mv);
    m.sens = in.sens;
    m.linked = in.linked && in.age_ms < 2000;
    m.scanning = in.scanning;
    m.overload = ((in.flags & 0x01) != 0) || in.cls == CLS_OVER;
    m.lowBat = (in.battery_mv > 3000 && in.battery_mv < 10500);
    m.wifi = in.wifi;
    m.mode = in.mode > 2 ? 0 : in.mode;
    m.golden = (m.cls == CLS_GOLD);
    m.haveTarget = m.linked && m.cls != CLS_NONE && m.sigPct >= m.thrPct;
    static const char *NAMES[8] = {"NONE", "IRON", "NON-FE", "GOLD",
                                   "VOID", "OVERLOAD", "UNKNOWN", "SOIL"};
    m.clsName = NAMES[m.cls];
    static const char *MODES[3] = {"PI", "3D", "GEO"};
    m.model = MODES[m.mode];
    return m;
}

/* Color of a meter zone for a percentage (0..100). */
static inline uint16_t meterColor(const Theme &t, int pct) {
    if (pct >= 88) return t.red;
    if (pct >= 66) return t.orange;
    if (pct >= 40) return t.yellow;
    return t.green;
}
/* Confidence color. */
static inline uint16_t confColor(const Theme &t, int conf) {
    if (conf >= 75) return t.green;
    if (conf >= 45) return t.yellow;
    if (conf > 0) return t.orange;
    return t.dimmer;
}

/* ------------------------------------------------------------------ */
/* User-adjustable screen settings (Settings.reserved[5..6])          */
/* ------------------------------------------------------------------ */
struct UiSettings {
    uint8_t theme = 0;          /* 0 dark, 1 light (sunlight)              */
    uint8_t brightness = 100;   /* 40..100, PWM on LCD backlight           */
    uint8_t alerts = 1;         /* visual overload / low-battery emphasis  */
    uint8_t reserved = 0;
};

/* ------------------------------------------------------------------ */
/* Screens                                                            */
/* ------------------------------------------------------------------ */
void renderHud(Surface &s, const Input &in, int themeIdx = 0);
void renderBoot(Surface &s, int stage, int progressPct, int mode, int themeIdx = 0);
/* Banded variant: draw one horizontal band (see HUD_BAND_H).  The
 * Surface already clips to its rows, so every band calls the same code. */
void renderHudBand(Surface &band, const Input &in, const UiSettings &ui);
static const int HUD_BAND_H = 32;      /* 5 bands cover 320 rows          */

} /* namespace fjhud */
#endif /* FJ_HUD_H */
