/* =====================================================================
 * FelezJoo PI v17.3 — HUD implementation (see fj_hud.h)
 * ---------------------------------------------------------------------
 * Pure C++17, no Arduino headers: compiled unchanged into the ESP32
 * firmware, the PC preview tool and the host unit tests.
 *
 * Screen map (172 x 320, portrait) — an instrument face, not a text dump:
 *   0 .. 37    header   brand, link LED, Wi-Fi AP arcs, battery + volts
 *   40 .. 178  dial     semicircle (180<->0 deg), zone bands, threshold
 *                       tick, glowing value cursor, big readout inside
 *   182 .. 214 chips    SENS / SNR / NOISE (3 x 52 px cards)
 *   218 .. 268 cards    class+ID | DEPTH | CONF (+ tiny bars)
 *   272 .. 292 decay    mini equivalent-time curve (40 bins, 1 us)
 *   296 .. 318 footer   mode chip + AP SSID + phone IP on two rows
 *
 * There is no needle through the readout: the live value is a glowing
 * cursor riding the arc (modern VDI style), so the centre stays legible.
 * ===================================================================== */
#include "fj_hud.h"
#include "fj_brand.h"

#include <math.h>
#include <stdlib.h>

namespace fjhud {

void brandFJ(Surface &s, int x, int y, uint16_t c, uint8_t a) {
    blit1bpp(s, x, y, BRAND_FJ_BITS, BRAND_FJ_W, BRAND_FJ_H, c, a);
}
void brandPI(Surface &s, int x, int y, uint16_t c, uint8_t a) {
    blit1bpp(s, x, y, BRAND_PI_BITS, BRAND_PI_W, BRAND_PI_H, c, a);
}

/* ------------------------------------------------------------------ */
/* icons (all inside a 12x12 box anchored at x,y)                     */
/* ------------------------------------------------------------------ */
static void iconBattery(Surface &s, int x, int y, int pct, const Theme &t) {
    s.roundFrame(x, y + 1, 17, 10, 2, t.dim);
    s.rect(x + 17, y + 4, 2, 4, t.dim);
    if (pct > 0) {
        const uint16_t c = pct > 55 ? t.green : (pct > 22 ? t.yellow : t.red);
        const int fillW = clampi((pct * 13 + 50) / 100, 1, 13);
        s.rect(x + 2, y + 3, fillW, 6, c);
    }
}
static void iconWifi(Surface &s, int x, int y, bool on, const Theme &t) {
    const uint16_t c = on ? t.green : t.dimmer;
    s.disc(x + 6, y + 9, 1, c);
    if (on) {
        s.circle(x + 6, y + 9, 4, c, 180);
        s.circle(x + 6, y + 9, 8, c, 110);
    } else {
        s.line(x + 1, y + 2, x + 11, y + 10, 1, t.red, 210);
    }
}
static void iconLink(Surface &s, int x, int y, bool on, const Theme &t) {
    const uint16_t c = on ? t.green : t.red;
    s.circle(x + 3, y + 6, 3, c);
    s.circle(x + 9, y + 6, 3, c);
    s.hline(x + 4, y + 6, 5, c);
}

/* Every tile uses the same anatomy: rounded panel, 1 px outline, a 18x2
 * accent bar and a small dim label — one design system, not random boxes. */
static void card(Surface &s, int x, int y, int w, int h, const Theme &t,
                 uint16_t accent, const char *label) {
    s.roundRect(x, y, w, h, 7, t.panel);
    s.roundFrame(x, y, w, h, 7, t.line);
    s.roundRect(x + 4, y + 3, 18, 2, 1, accent, 220);
    if (label) text(s, x + 5, y + 7, 1, t.dim, label);
}

/* Target ingot: trapezoid body + top face, colour by class. */
static void drawIngot(Surface &s, int cx, int baseY, int sc, int cls, const Theme &t,
                      uint8_t a = 255) {
    uint16_t body = t.line, top = t.panel2;
    switch (cls) {
        case CLS_IRON:  body = t.ingotIron;  top = mix565(t.ingotIron, t.white, 95); break;
        case CLS_NONFE: body = t.ingotNonfe; top = mix565(t.ingotNonfe, t.white, 80); break;
        case CLS_GOLD:  body = t.ingotGold;  top = mix565(t.ingotGold, t.white, 130); break;
        case CLS_VOID:  body = t.ingotVoid;  top = mix565(t.ingotVoid, t.white, 85); break;
        case CLS_OVER:  body = t.orange;     top = t.yellow; break;
        default: break;
    }
    const int w = 8 * sc, h = 4 * sc, k = 3 * sc;
    int16_t base[8] = { (int16_t)(cx - w), (int16_t)baseY,
                        (int16_t)(cx + w), (int16_t)baseY,
                        (int16_t)(cx + w - k), (int16_t)(baseY - h),
                        (int16_t)(cx - w + k), (int16_t)(baseY - h) };
    int16_t topP[8] = { (int16_t)(cx - w + k), (int16_t)(baseY - h),
                        (int16_t)(cx + w - k), (int16_t)(baseY - h),
                        (int16_t)(cx + w - k - sc), (int16_t)(baseY - h - 2 * sc),
                        (int16_t)(cx - w + k + sc), (int16_t)(baseY - h - 2 * sc) };
    s.poly(base, 4, body, a);
    s.poly(topP, 4, top, a);
}

/* Short class names that fit a 44 px card. */
static const char *shortClassName(int cls) {
    static const char *SHORT[8] = {"NONE", "IRON", "N-FE", "GOLD",
                                   "VOID", "OVLD", "UNK", "SOIL"};
    return SHORT[cls < 0 || cls > 7 ? 6 : cls];
}

/* ------------------------------------------------------------------ */
/* HUD — first screen                                                 */
/* ------------------------------------------------------------------ */
void renderHud(Surface &s, const Input &in, int themeIdx) {
    const Theme &t = theme(themeIdx);
    const Model m = derive(in);
    const int W = s.W();
    const int cx = W / 2;
    char buf[24];

    s.clear(t.bg);

    /* ================= HEADER (0..37) ============================= */
    s.rect(0, 0, W, 38, t.panel);
    s.hline(0, 38, W, t.line);
    s.roundRect(6, 8, 21, 21, 6, t.cyan);
    text(s, 10, 11, 2, t.bg, "FJ");
    brandFJ(s, 32, 0, t.txt);
    text(s, 32, 27, 1, t.dim, "V17.3");

    /* right side: link LED, Wi-Fi arcs, battery bar + volts */
    iconLink(s, 92, 7, m.linked, t);
    iconWifi(s, 108, 8, m.wifi, t);
    const int batPct = m.batteryPct < 0 ? 0 : (m.batteryPct < 8 ? 8 : m.batteryPct);
    const uint16_t batCol = m.batteryPct < 0 ? t.dimmer
        : (batPct > 55 ? t.green : (batPct > 22 ? t.yellow : t.red));
    snprintf(buf, sizeof buf, "%d.%d", in.battery_mv / 1000, (in.battery_mv % 1000) / 100);
    textRight(s, 167, 3, 1, batCol, m.batteryPct >= 0 ? buf : "--.-");
    iconBattery(s, 149, 11, batPct, t);
    if (m.lowBat) textRight(s, 167, 24, 1, t.red, "LOW BAT");

    /* ================= DIAL (40..178) ============================= */
    const int my = 150;                  /* arc centre, near the card bottom */
    const int R_OUT = 68;
    const int R_IN = 58;
    const float PI_F = 3.14159265f;
    const float A0 = PI_F;                /* 180 deg: left, on the horizontal */
    const float A1 = 2.0f * PI_F;         /* 360 deg: right                  */
    const float span = A1 - A0;

    s.roundRect(5, 42, W - 10, 136, 10, t.panel);
    s.roundFrame(5, 42, W - 10, 136, 10, t.line);

    /* ticks: 50 minor (2 %), 11 major (10 %), numbers 0/20/.../100 outside */
    for (int i = 0; i <= 50; ++i) {
        const float a = A0 + span * (float)i / 50.0f;
        const float cs = cosf(a), sn = sinf(a);
        const int major = (i % 5 == 0);
        const int r0 = R_OUT + 2, r1 = R_OUT + (major ? 7 : 4);
        s.line(cx + (int)(cs * r0 + 0.5f), my + (int)(sn * r0 + 0.5f),
               cx + (int)(cs * r1 + 0.5f), my + (int)(sn * r1 + 0.5f), 1,
               major ? t.dim : t.dimmer, major ? 235 : 130);
        if (major && (i / 5) % 2 == 0 && i != 0 && i != 50) {
            snprintf(buf, sizeof buf, "%d", i * 2);
            textCenter(s, cx + (int)(cs * (float)(R_OUT + 11) + 0.5f),
                       my + (int)(sn * (float)(R_OUT + 11) + 0.5f) - 3, 1, t.dim, buf);
        }
    }
    /* track, inner zone bands, live arc */
    s.wedge(cx, my, R_OUT, R_IN, A0, A1, t.panel2);
    {
        struct Band { int lo, hi; uint16_t c; };
        const Band bands[4] = {{0, 40, t.green}, {40, 66, t.yellow},
                               {66, 88, t.orange}, {88, 100, t.red}};
        for (int b = 0; b < 4; ++b) {
            s.wedge(cx, my, R_IN + 1, R_IN - 3,
                    A0 + span * bands[b].lo / 100.0f, A0 + span * bands[b].hi / 100.0f,
                    bands[b].c, 205);
        }
    }
    if (m.sigPct > 0) {
        const float a1 = A0 + span * (float)m.sigPct / 100.0f;
        const uint16_t col = meterColor(t, m.sigPct);
        s.wedge(cx, my, R_OUT - 2, R_IN + 2, A0, a1, mix565(t.panel, col, 80));
        s.wedge(cx, my, R_OUT - 5, R_IN + 5, A0, a1, col);
        if (themeIdx == 0) {
            s.wedge(cx, my, R_OUT - 10, R_IN + 9, A0, a1,
                    mix565(col, t.white, 60), 90);
        }
    }
    /* threshold tick across the track */
    {
        const float a = A0 + span * (float)m.thrPct / 100.0f;
        const float cs = cosf(a), sn = sinf(a);
        s.line(cx + (int)(cs * (R_IN - 3) + 0.5f), my + (int)(sn * (R_IN - 3) + 0.5f),
               cx + (int)(cs * (R_OUT + 1) + 0.5f), my + (int)(sn * (R_OUT + 1) + 0.5f),
               2, t.txt, 225);
    }
    /* glowing cursor on the arc at the live value */
    {
        const float a = A0 + span * (float)m.sigPct / 100.0f;
        const float cs = cosf(a), sn = sinf(a);
        const int rr = (R_OUT + R_IN) / 2;
        const int px = cx + (int)(cs * rr + 0.5f), py = my + (int)(sn * rr + 0.5f);
        const uint16_t col = m.overload ? t.red : meterColor(t, m.sigPct);
        s.disc(px, py, 9, col, 45);
        s.disc(px, py, 6, col, 85);
        s.disc(px, py, 3, t.white);
    }

    /* centre stack: value, SIGNAL, threshold, target class */
    snprintf(buf, sizeof buf, "%d", m.sigPct);
    textCenter(s, cx, 100, m.sigPct >= 100 ? 4 : 5, m.overload ? t.red : t.txt, buf);
    textCenter(s, cx, 140, 1, t.dim, "SIGNAL");
    snprintf(buf, sizeof buf, "THR %d", m.thrPct);
    textCenter(s, cx, 150, 1, t.dimmer, buf);
    {
        const char *tl = m.overload ? "OVERLOAD" : (m.haveTarget ? m.clsName : "NO TARGET");
        const int tw = textW(tl, 1);
        const int tx = cx - tw / 2 + 6;
        drawIngot(s, tx - 13, 164, 1, m.overload ? CLS_OVER : m.cls, t,
                  m.overload || m.haveTarget ? 255 : 110);
        text(s, tx, 161, 1, m.overload ? t.red : (m.haveTarget ? t.orange : t.dimmer), tl);
    }

    /* ================= CHIPS (182..214) =========================== */
    {
        const int cw = 52, gap = 4, x0 = 6;
        char v0[10], v1[10], v2[10];
        snprintf(v0, sizeof v0, "%d", m.sens);
        const int s10 = m.snr10 < 0 ? 0 : m.snr10;
        snprintf(v1, sizeof v1, "%d.%d", s10 / 10, s10 % 10);
        static const char *NL[3] = {"LOW", "MED", "HIGH"};
        snprintf(v2, sizeof v2, "%s", NL[m.noiseLvl]);
        const char *keys[3] = {"SENS", "SNR", "NOISE"};
        const char *vals[3] = {v0, v1, v2};
        const uint16_t accents[3] = {t.cyan, t.blue,
            m.noiseLvl == 0 ? t.green : (m.noiseLvl == 1 ? t.yellow : t.red)};
        const uint16_t cols[3] = {t.txt, s10 >= 30 ? t.green : t.txt, accents[2]};
        for (int i = 0; i < 3; ++i) {
            const int x = x0 + i * (cw + gap);
            card(s, x, 182, cw, 32, t, accents[i], keys[i]);
            textRight(s, x + cw - 5, 196, 2, cols[i], vals[i]);
        }
    }

    /* ================= CARDS (218..268) =========================== */
    const uint16_t clsCol = m.overload ? t.red
        : (m.haveTarget ? meterColor(t, m.sigPct + 15) : t.dim);
    card(s, 6, 218, 72, 50, t, clsCol, "CLASS");
    text(s, 10, 232, 2, clsCol, shortClassName(m.overload ? CLS_OVER : m.cls));
    text(s, 8, 251, 1, t.dim, "ID");
    if (m.id10 >= 0) {
        snprintf(buf, sizeof buf, "%d.%d", m.id10 / 10, m.id10 % 10);
        text(s, 22, 248, 2, m.golden ? t.yellow : t.txt, buf);
    } else {
        text(s, 22, 248, 2, t.dimmer, "--");
    }

    /* depth (value scale 3, unit tucked bottom-right) */
    card(s, 82, 218, 40, 50, t, t.cyan, "DEPTH");
    if (m.depthCm > 0) {
        snprintf(buf, sizeof buf, "%d", m.depthCm);
        textCenter(s, 102, 232, 3, t.cyan, buf);
    } else {
        textCenter(s, 102, 232, 3, t.dimmer, "--");
    }
    textRight(s, 118, 259, 1, t.dim, "CM");

    /* confidence */
    card(s, 126, 218, 40, 50, t, confColor(t, m.conf), "CONF");
    if (m.conf > 0) {
        snprintf(buf, sizeof buf, "%d", m.conf);
        textCenter(s, 146, 232, 3, confColor(t, m.conf), buf);
    } else {
        textCenter(s, 146, 232, 3, t.dimmer, "--");
    }
    textRight(s, 162, 259, 1, t.dim, "PCT");

    /* ================= DECAY (272..292) =========================== */
    s.roundRect(6, 271, W - 12, 19, 5, t.panel);
    text(s, 8, 273, 1, t.dimmer, "DECAY");
    if (in.curve && in.curve_active) {
        int mx = 1;
        for (int i = 0; i < 40; ++i) if (in.curve[i] > mx) mx = in.curve[i];
        int16_t pts[80];
        for (int i = 0; i < 40; ++i) {
            pts[i * 2] = (int16_t)(40 + i * 122 / 39);
            pts[i * 2 + 1] = (int16_t)(287 - (int)in.curve[i] * 10 / mx);
        }
        for (int i = 1; i < 40; ++i) {
            s.line(pts[i * 2 - 2], pts[i * 2 - 1], pts[i * 2], pts[i * 2 + 1], 1, t.yellow);
        }
    } else {
        textRight(s, W - 9, 274, 1, t.dimmer, "NO DATA");
    }

    /* ================= FOOTER (294..318) ========================== */
    s.roundRect(6, 294, W - 12, 24, 5, t.panel);
    static const char *MODES[3] = {"PI", "3D", "GEO"};
    s.roundRect(8, 296, 26, 11, 3, m.scanning ? t.green : t.cyan);
    textCenter(s, 21, 298, 1, t.bg, MODES[m.mode]);
    text(s, 38, 298, 1, m.wifi ? t.cyan : t.red, m.wifi ? "AP FLEZJOO-17" : "AP OFFLINE");
    textRight(s, W - 8, 298, 1, t.dimmer, m.scanning ? "SCAN" : "IDLE");
    textCenter(s, cx, 309, 1, t.dim, "PHONE  HTTP://192.168.4.1");
}

/* ------------------------------------------------------------------ */
/* Banded full-screen rendering                                       */
/* ------------------------------------------------------------------ */
/* 172x320 RGB565 is ~110 KB.  The ESP32-C6 has the RAM, but a banded
 * path keeps the footprint at ~14 KB and reuses one buffer for boot,
 * HUD and overlays.  The caller loops over bands 0..4; each Surface is
 * clipped to its own rows and the draw calls stay identical. */
void renderHudBand(Surface &band, const Input &in, const UiSettings &ui) {
    renderHud(band, in, ui.theme);
}

/* ------------------------------------------------------------------ */
/* Boot screen — three stages, deterministic (no delay())             */
/* ------------------------------------------------------------------ */
void renderBoot(Surface &s, int stage, int progressPct, int mode, int themeIdx) {
    const Theme &t = theme(themeIdx);
    const int W = s.W();
    const int cx = W / 2;
    const int st = stage < 0 ? 0 : (stage > 2 ? 2 : stage);

    s.clear(t.bg);
    s.roundRect(6, 6, W - 12, 308, 10, t.panel);
    s.roundFrame(6, 6, W - 12, 308, 10, t.line);

    s.roundRect(cx - 15, 22, 30, 30, 9, t.cyan);
    text(s, cx - 10, 29, 3, t.bg, "FJ");
    brandFJ(s, cx - BRAND_FJ_W / 2, 58, t.txt);
    brandPI(s, cx - BRAND_PI_W / 2, 86, t.cyan);
    textCenter(s, cx, 106, 1, t.dim, "V17.3  ST7789 172X320");
    s.hline(24, 120, W - 48, t.line);

    static const char *STAGES[3] = {"BOOT...", "WI-FI AP...", "READY"};
    textCenter(s, cx, 132, 2, st >= 2 ? t.green : t.txt, STAGES[st]);

    s.roundRect(22, 156, W - 44, 10, 5, t.panel2);
    const int pct = clampi(progressPct, 0, 100);
    if (pct > 0) s.roundRect(22, 156, (W - 44) * pct / 100, 10, 5, t.cyan);
    char buf[8];
    snprintf(buf, sizeof buf, "%d%%", pct);
    textRight(s, W - 22, 170, 1, t.dim, buf);

    static const char *ITEMS[4] = {"LCD ST7789 OK", "LINK STM32 921600",
                                   "WIFI FLEZJOO-17", "HTTP 192.168.4.1"};
    for (int i = 0; i < 4; ++i) {
        const bool done = progressPct >= (i + 1) * 25;
        const int y = 184 + i * 15;
        s.roundRect(26, y, 10, 10, 2, done ? t.green : t.panel2);
        if (done) {
            char chk[2] = {(char)SYM_CHECK, 0};
            text(s, 28, y + 2, 1, t.bg, chk);
        }
        text(s, 42, y + 1, 1, done ? t.txt : t.dimmer, ITEMS[i]);
    }

    s.hline(24, 248, W - 48, t.line);
    textCenter(s, cx, 254, 1, t.dim, "MODE  PI / 3D / GEO");
    static const char *MODES[3] = {"PI", "3D", "GEO"};
    const int mi = mode < 0 ? 0 : (mode > 2 ? 2 : mode);
    for (int i = 0; i < 3; ++i) {
        const int w = 34, x = cx - (3 * w + 2 * 4) / 2 + i * (w + 4);
        if (i == mi) {
            s.roundRect(x, 266, w, 16, 5, t.cyan);
            textCenter(s, x + w / 2, 270, 1, t.bg, MODES[i]);
        } else {
            s.roundFrame(x, 266, w, 16, 5, t.line);
            textCenter(s, x + w / 2, 270, 1, t.dim, MODES[i]);
        }
    }
    textCenter(s, cx, 294, 1, t.dimmer, "HOLD KEY 1.2S = CALIBRATE");
}

} /* namespace fjhud */
