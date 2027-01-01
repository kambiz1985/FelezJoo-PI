/* =====================================================================
 * FelezJoo PI v17.3 — landscape HUD implementation (320 x 172)
 * ---------------------------------------------------------------------
 * Layout (see fj_hud_land.h):
 *
 *   0..31    header   FJ tile | wordmark | link wifi battery volts
 *   34..134  dial     card 4..208, semicircle centre (106,132) R 72/60
 *                      - decay sparkline tucked in the free top-left corner
 *                      - readout stacked inside the arch, number at the base
 *   34..104  target   card 212..316: ingot, class, ID, ferrous/golden
 *   107..152 info     card 212..316: SENS SNR NOISE / DEPTH CONF
 *   155..170 footer   mode chip, AP name, phone address, state
 *
 * The value is drawn at the base of the arch on purpose: a semicircle is
 * widest there, so a 4x number never touches the arc.
 * ===================================================================== */
#include "fj_hud_land.h"
#include "fj_brand.h"

#include <math.h>
#include <stdio.h>

namespace fjhud {

namespace {
const float PI_F = 3.14159265f;

const char *shortCls(int cls) {
    static const char *S[8] = {"NONE", "IRON", "N-FE", "GOLD", "VOID", "OVLD", "UNK", "SOIL"};
    return S[cls < 0 || cls > 7 ? 6 : cls];
}

void ingot(Surface &s, int cx, int baseY, int sc, int cls, const Theme &t) {
    uint16_t body = t.line, top = t.panel2;
    switch (cls) {
        case CLS_IRON:  body = t.ingotIron;  top = mix565(t.ingotIron, t.white, 95); break;
        case CLS_NONFE: body = t.ingotNonfe; top = mix565(t.ingotNonfe, t.white, 80); break;
        case CLS_GOLD:  body = t.ingotGold;  top = mix565(t.ingotGold, t.white, 130); break;
        case CLS_VOID:  body = t.ingotVoid;  top = mix565(t.ingotVoid, t.white, 85); break;
        case CLS_OVER:  body = t.orange;     top = t.yellow; break;
        default: break;
    }
    const int w = 7 * sc, h = 4 * sc, k = 3 * sc;
    int16_t base[8] = {(int16_t)(cx - w), (int16_t)baseY,
                       (int16_t)(cx + w), (int16_t)baseY,
                       (int16_t)(cx + w - k), (int16_t)(baseY - h),
                       (int16_t)(cx - w + k), (int16_t)(baseY - h)};
    int16_t tp[8] = {(int16_t)(cx - w + k), (int16_t)(baseY - h),
                     (int16_t)(cx + w - k), (int16_t)(baseY - h),
                     (int16_t)(cx + w - k - sc), (int16_t)(baseY - h - 2 * sc),
                     (int16_t)(cx - w + k + sc), (int16_t)(baseY - h - 2 * sc)};
    s.poly(base, 4, body);
    s.poly(tp, 4, top);
}

void batIcon(Surface &s, int x, int y, int pct, const Theme &t) {
    s.roundFrame(x, y + 1, 16, 9, 2, t.dim);
    s.rect(x + 16, y + 3, 2, 4, t.dim);
    if (pct > 0) {
        const uint16_t c = pct > 55 ? t.green : (pct > 22 ? t.yellow : t.red);
        s.rect(x + 2, y + 3, clampi((pct * 12 + 50) / 100, 1, 12), 5, c);
    }
}
void wifiIcon(Surface &s, int x, int y, bool on, const Theme &t) {
    const uint16_t c = on ? t.green : t.dimmer;
    s.disc(x + 5, y + 8, 1, c);
    if (on) { s.circle(x + 5, y + 8, 3, c, 180); s.circle(x + 5, y + 8, 7, c, 110); }
    else s.line(x + 1, y + 2, x + 10, y + 9, 1, t.red, 210);
}
void linkIcon(Surface &s, int x, int y, bool on, const Theme &t) {
    const uint16_t c = on ? t.green : t.red;
    s.circle(x + 3, y + 5, 3, c);
    s.circle(x + 8, y + 5, 3, c);
    s.hline(x + 4, y + 5, 4, c);
}
} /* namespace */

/* ------------------------------------------------------------------ */
void renderHudLand(Surface &s, const Input &in, int themeIdx) {
    const Theme &t = theme(themeIdx);
    const Model m = derive(in);
    const int W = 320;
    char buf[24];

    s.clear(t.bg);

    /* ===== header (0..31) ======================================== */
    s.rect(0, 0, W, 32, t.panel);
    s.hline(0, 32, W, t.line);
    s.roundRect(5, 5, 22, 22, 6, t.cyan);
    text(s, 10, 8, 2, t.bg, "FJ");
    brandFJ(s, 32, 2, t.txt);
    text(s, 32, 24, 1, t.dimmer, "LANDSCAPE 320X172");

    /* right cluster: volts, battery, wifi, link (right to left) */
    {
        int rx = W - 6;
        const uint16_t bc = m.batteryPct < 0 ? t.dimmer
            : (m.batteryPct > 55 ? t.green : (m.batteryPct > 22 ? t.yellow : t.red));
        snprintf(buf, sizeof buf, "%d.%d", in.battery_mv / 1000, (in.battery_mv % 1000) / 100);
        textRight(s, rx, 4, 1, bc, m.batteryPct >= 0 ? buf : "--.-");
        batIcon(s, rx - 30 - 18, 2, m.batteryPct < 0 ? 0 : m.batteryPct, t);
        rx -= 54;
        wifiIcon(s, rx - 12, 2, m.wifi, t);
        rx -= 20;
        linkIcon(s, rx - 12, 2, m.linked, t);
        rx -= 22;
        textRight(s, rx, 4, 1, m.linked ? t.green : t.red,
                  m.linked ? "LINK" : "NO LINK");
        textRight(s, rx, 18, 1, t.dimmer, m.scanning ? "SCANNING" : "STANDBY");
    }

    /* ===== dial card (34..134) =================================== */
    const int cx = 106, my = 132;
    const int R_OUT = 72, R_IN = 60;
    const float A0 = PI_F, A1 = 2.0f * PI_F, span = A1 - A0;

    s.roundRect(4, 34, 204, 100, 9, t.panel);
    s.roundFrame(4, 34, 204, 100, 9, t.line);

    /* ticks + labels (0/25/50/75/100) */
    for (int i = 0; i <= 25; ++i) {
        const float a = A0 + span * (float)i / 25.0f;
        const float cs = cosf(a), sn = sinf(a);
        const int major = (i % 5 == 0);
        const int r0 = R_OUT + 2, r1 = R_OUT + (major ? 6 : 3);
        s.line(cx + (int)(cs * r0 + 0.5f), my + (int)(sn * r0 + 0.5f),
               cx + (int)(cs * r1 + 0.5f), my + (int)(sn * r1 + 0.5f), 1,
               major ? t.dim : t.dimmer, major ? 235 : 130);
        if (major) {
            snprintf(buf, sizeof buf, "%d", i * 4);
            textCenter(s, cx + (int)(cs * (float)(R_OUT + 11) + 0.5f),
                       my + (int)(sn * (float)(R_OUT + 11) + 0.5f) - 3, 1, t.dim, buf);
        }
    }
    s.wedge(cx, my, R_OUT, R_IN, A0, A1, t.panel2);
    {
        struct Band { int lo, hi; uint16_t c; };
        const Band b[4] = {{0, 40, t.green}, {40, 66, t.yellow},
                           {66, 88, t.orange}, {88, 100, t.red}};
        for (int k = 0; k < 4; ++k)
            s.wedge(cx, my, R_IN + 1, R_IN - 3,
                    A0 + span * b[k].lo / 100.0f, A0 + span * b[k].hi / 100.0f,
                    b[k].c, 210);
    }
    if (m.sigPct > 0) {
        const float a1 = A0 + span * (float)m.sigPct / 100.0f;
        const uint16_t col = meterColor(t, m.sigPct);
        s.wedge(cx, my, R_OUT - 2, R_IN + 2, A0, a1, mix565(t.panel, col, 80));
        s.wedge(cx, my, R_OUT - 5, R_IN + 5, A0, a1, col);
    }
    {   /* threshold tick across the track */
        const float a = A0 + span * (float)m.thrPct / 100.0f;
        const float cs = cosf(a), sn = sinf(a);
        s.line(cx + (int)(cs * (R_IN - 3) + 0.5f), my + (int)(sn * (R_IN - 3) + 0.5f),
               cx + (int)(cs * (R_OUT + 1) + 0.5f), my + (int)(sn * (R_OUT + 1) + 0.5f),
               2, t.txt, 225);
    }
    {   /* cursor on the arc */
        const float a = A0 + span * (float)m.sigPct / 100.0f;
        const float cs = cosf(a), sn = sinf(a);
        const int rr = (R_OUT + R_IN) / 2;
        const int px = cx + (int)(cs * rr + 0.5f), py = my + (int)(sn * rr + 0.5f);
        const uint16_t col = m.overload ? t.red : meterColor(t, m.sigPct);
        s.disc(px, py, 8, col, 45);
        s.disc(px, py, 5, col, 85);
        s.disc(px, py, 2, t.white);
    }

    /* readout inside the arch: threshold, label, number (the target card
     * already names the class, so no duplicate word up here). */
    snprintf(buf, sizeof buf, "THR %d", m.thrPct);
    textCenter(s, cx, 84, 1, t.dimmer, buf);
    textCenter(s, cx, 93, 1, t.dim, "SIGNAL");
    snprintf(buf, sizeof buf, "%d", m.sigPct);
    textCenter(s, cx, 103, m.sigPct >= 100 ? 3 : 4, m.overload ? t.red : t.txt, buf);
    if (m.overload) textCenter(s, cx, 76, 1, t.red, "OVERLOAD");

    /* decay sparkline in the free top-left corner of the card */
    if (in.curve && in.curve_active) {
        int mx = 1;
        for (int i = 0; i < 40; ++i) if (in.curve[i] > mx) mx = in.curve[i];
        for (int i = 1; i < 40; ++i) {
            const int x0 = 10 + (i - 1) * 76 / 39, x1 = 10 + i * 76 / 39;
            s.line(x0, 56 - (int)in.curve[i - 1] * 12 / mx,
                   x1, 56 - (int)in.curve[i] * 12 / mx, 1, t.yellow);
        }
        text(s, 10, 40, 1, t.dimmer, "DECAY");
    }

    /* ===== target card (34..104) ================================= */
    const uint16_t clsCol = m.overload ? t.red
        : (m.haveTarget ? meterColor(t, m.sigPct + 15) : t.dim);
    s.roundRect(212, 34, 104, 70, 9, t.panel);
    s.roundFrame(212, 34, 104, 70, 9, t.line);
    s.roundRect(216, 37, 16, 2, 1, clsCol, 220);
    text(s, 218, 42, 1, t.dim, "TARGET");
    ingot(s, 232, 94, 2, m.overload ? CLS_OVER : m.cls, t);
    text(s, 250, 49, 2, clsCol, shortCls(m.overload ? CLS_OVER : m.cls));
    text(s, 250, 72, 1, t.dim, "ID");
    if (m.id10 >= 0) {
        snprintf(buf, sizeof buf, "%d.%d", m.id10 / 10, m.id10 % 10);
        textRight(s, 311, 70, 2, m.golden ? t.yellow : t.txt, buf);
    } else {
        textRight(s, 311, 70, 2, t.dimmer, "--");
    }
    text(s, 250, 90, 1, t.dimmer, m.golden ? "GOLDEN" : (in.fe >= 0 ? "FERROUS" : "ID MODEL"));

    /* ===== info card (107..152) ================================== */
    /* Row 1: SNR + NOISE.  Row 2: SENS | DEPTH | CONF, one 33 px cell each
     * with a scale-2 value that never exceeds 2 digits (+ dot). */
    s.roundRect(212, 107, 104, 45, 9, t.panel);
    s.roundFrame(212, 107, 104, 45, 9, t.line);

    text(s, 216, 110, 1, t.dimmer, "SNR");
    {
        const int s10 = m.snr10 < 0 ? 0 : m.snr10;
        snprintf(buf, sizeof buf, "%d.%d", s10 / 10, s10 % 10);
        text(s, 216, 117, 2, s10 >= 30 ? t.green : t.txt, buf);
    }
    {
        static const char *NL[3] = {"LOW", "MED", "HIGH"};
        const uint16_t nc = m.noiseLvl == 0 ? t.green
            : (m.noiseLvl == 1 ? t.yellow : t.red);
        text(s, 264, 110, 1, t.dimmer, "NOISE");
        s.disc(268, 120, 3, nc);
        text(s, 275, 117, 1, nc, NL[m.noiseLvl]);
    }

    s.hline(216, 131, 96, t.line);
    {
        /* "DEPTH" is 5 glyphs = 29 px at scale 1 and "CONF" 23 px; the
         * cells are 33 px, so stack each label over its own value. */
        /* three 34 px cells: 216 | 250 | 284.  Two-digit values at scale 2
         * are 22 px wide, so 34 px leaves a real gap between columns. */
        text(s, 216, 134, 1, t.dimmer, "SENS");
        text(s, 250, 134, 1, t.dimmer, "DEP");
        text(s, 284, 134, 1, t.dimmer, "CONF");

        snprintf(buf, sizeof buf, "%d", m.sens);
        text(s, 216, 141, 2, t.txt, buf);

        const uint16_t dcol = m.depthCm > 0 ? t.cyan : t.dimmer;
        if (m.depthCm > 0) snprintf(buf, sizeof buf, "%d", m.depthCm);
        else snprintf(buf, sizeof buf, "--");
        text(s, 250, 141, 2, dcol, buf);

        const uint16_t ccol = m.conf > 0 ? confColor(t, m.conf) : t.dimmer;
        if (m.conf > 0) snprintf(buf, sizeof buf, "%d", m.conf);
        else snprintf(buf, sizeof buf, "--");
        text(s, 284, 141, 2, ccol, buf);
    }

    /* ===== footer (155..170) ===================================== */
    s.roundRect(4, 155, 312, 15, 4, t.panel);
    static const char *MODES[3] = {"PI", "3D", "GEO"};
    s.roundRect(6, 157, 24, 11, 3, m.scanning ? t.green : t.cyan);
    textCenter(s, 18, 159, 1, t.bg, MODES[m.mode]);
    text(s, 34, 159, 1, m.wifi ? t.cyan : t.red, m.wifi ? "AP FLEZJOO-17" : "AP OFFLINE");
    textCenter(s, 200, 159, 1, t.dim, "HTTP://192.168.4.1");
    textRight(s, 312, 159, 1, t.dimmer, m.scanning ? "SCANNING" : "READY");
}

/* ------------------------------------------------------------------ */
void renderBootLand(Surface &s, int stage, int progressPct, int mode, int themeIdx) {
    const Theme &t = theme(themeIdx);
    const int W = 320, H = 172;
    const int cx = W / 2;
    const int st = stage < 0 ? 0 : (stage > 2 ? 2 : stage);

    s.clear(t.bg);
    s.roundRect(6, 6, W - 12, H - 12, 9, t.panel);
    s.roundFrame(6, 6, W - 12, H - 12, 9, t.line);

    s.roundRect(cx - 18, 14, 36, 36, 10, t.cyan);
    text(s, cx - 11, 22, 3, t.bg, "FJ");
    brandFJ(s, cx - BRAND_FJ_W / 2, 54, t.txt);
    brandPI(s, cx - BRAND_PI_W / 2, 81, t.cyan, 220);
    textCenter(s, cx, 103, 1, t.dim, "V17.3  320X172 LANDSCAPE");

    static const char *STAGES[3] = {"BOOT...", "WI-FI AP...", "READY"};
    textCenter(s, W / 2, 118, 2, st >= 2 ? t.green : t.txt, STAGES[st]);

    s.roundRect(cx - 80, 128, 160, 8, 4, t.panel2);
    const int pct = clampi(progressPct, 0, 100);
    if (pct > 0) s.roundRect(cx - 80, 128, 160 * pct / 100, 8, 4, t.cyan);

    static const char *MODES[3] = {"PI", "3D", "GEO"};
    const int mi = mode < 0 ? 0 : (mode > 2 ? 2 : mode);
    for (int i = 0; i < 3; ++i) {
        const int w = 44, x = cx - (3 * w + 2 * 8) / 2 + i * (w + 8);
        if (i == mi) {
            s.roundRect(x, 142, w, 16, 4, t.cyan);
            textCenter(s, x + w / 2, 146, 1, t.bg, MODES[i]);
        } else {
            s.roundFrame(x, 142, w, 16, 4, t.line);
            textCenter(s, x + w / 2, 146, 1, t.dim, MODES[i]);
        }
    }
    
}

/* ------------------------------------------------------------------ */
void renderHudLandBand(Surface &band, const Input &in, const UiSettings &ui) {
    renderHudLand(band, in, ui.theme);
}
void renderBootLandBand(Surface &band, int stage, int progressPct, int mode,
                        const UiSettings &ui) {
    renderBootLand(band, stage, progressPct, mode, ui.theme);
}

} /* namespace fjhud */
