/* =====================================================================
 * FelezJoo PI v17.4 — compact layout (small SPI panels)
 * ===================================================================== */
#include "fj_hud_compact.h"
#include "fj_brand.h"

#include <stdio.h>

namespace fjhud {

namespace {
const char *clsShort(int cls) {
    static const char *S[8] = {"NONE", "IRON", "N-FE", "GOLD", "VOID", "OVLD", "UNK", "SOIL"};
    return S[cls < 0 || cls > 7 ? 6 : cls];
}
} /* namespace */

void renderCompact(Surface &s, const Input &in, int themeIdx, int scrW, int scrH) {
    const Theme &t = theme(themeIdx);
    const Model m = derive(in);
    /* W/H describe the SCREEN.  A band Surface is only 32 rows tall, so
     * using s.H() here would put the footer at row 18 of every band. */
    const int W = scrW > 0 ? scrW : s.W();
    const int H = scrH > 0 ? scrH : s.H();
    char buf[20];

    s.clear(t.bg);

    /* -------- status strip ---------------------------------------- */
    s.rect(0, 0, W, 18, t.panel);
    s.hline(0, 18, W, t.line);
    static const char *MODES[3] = {"PI", "3D", "GEO"};
    s.roundRect(3, 4, 22, 11, 3, m.scanning ? t.green : t.cyan);
    textCenter(s, 14, 6, 1, t.bg, MODES[m.mode]);
    s.disc(30, 9, 2, m.linked ? t.green : t.red);
    text(s, 35, 5, 1, t.dimmer, m.linked ? "LINK" : "----");
    if (m.batteryPct >= 0) {
        snprintf(buf, sizeof buf, "%d%%", m.batteryPct);
        textRight(s, W - 3, 5, 1,
                  m.batteryPct > 55 ? t.green : (m.batteryPct > 22 ? t.yellow : t.red), buf);
    }

    /* -------- vertical budget -------------------------------------
     * Four rows have to fit between the status strip and the footer:
     *   big number -> signal bar -> target row -> depth/confidence row.
     * On a 128x160 panel there is only 127 px of room, so the block is
     * anchored from the BOTTOM: whatever slack exists is spent above the
     * big number, never below the depth row (that bug pushed "88%" under
     * the footer on the real 1.8" panel).  Everything is derived from H,
     * so 240x240 and 240x320 spread out instead of clustering at the top.
     */
    const bool narrow = W < 200;
    const int bigScale = narrow ? 4 : 6;
    const int tscale   = narrow ? 1 : 2;
    const int top      = 20;                 /* under the status strip   */
    const int footTop  = H - 15;             /* footer starts here       */

    /* Heights measured from the drawing calls below:
     *   big   : digits 7*scale + 2 + label 7            -> 7*s + 9
     *   bar   : 9 px bar, THR label at +12              -> 19
     *   target: TARGET 7 px, value at +8, 7*tscale      -> 8 + 7*tscale
     *   depth : rule at +0, CONF label at +4 (7) and its 2x value at +12
     *           (14 px)                                 -> 26 */
    const int hBig   = 7 * bigScale + 9;
    const int hBar   = 19;
    const int hTarg  = 8 + 7 * tscale;
    const int hDepth = 26;
    const int need   = hBig + hBar + hTarg + hDepth;

    int slack = footTop - top - need;
    if (slack < 0) slack = 0;
    int gap = slack / 3;
    if (gap > 24) gap = 24;
    if (gap < 0) gap = 0;
    const int lead = slack - 3 * gap;        /* extra space at the top   */

    const int bigY = top + lead;
    const int by   = bigY + hBig + gap;
    const int ry   = by + hBar + gap;
    const int dy   = footTop - hDepth;       /* pinned above the footer  */

    /* -------- big percentage --------------------------------------- */
    snprintf(buf, sizeof buf, "%d", m.sigPct);
    /* 5x7 font: a scale-6 digit is 35 px tall.  On a 128 px panel four
     * rows have to fit below it, so use 4 there and 6 from 160 px up. */
    const uint16_t bigCol = m.overload ? t.red : (m.haveTarget ? meterColor(t, m.sigPct) : t.txt);
    textCenter(s, W / 2, bigY, bigScale, bigCol, buf);
    textCenter(s, W / 2, bigY + 7 * bigScale + 2, 1, t.dimmer, "% SIGNAL");

    /* -------- signal bar with threshold ---------------------------- */
    const int bx = 4, bw = W - 8;
    s.roundRect(bx, by, bw, 9, 4, t.panel2);
    if (m.sigPct > 0) {
        const int fill = (bw - 2) * m.sigPct / 100;
        s.roundRect(bx + 1, by + 1, fill < 3 ? 3 : fill, 7, 3,
                    m.overload ? t.red : meterColor(t, m.sigPct));
    }
    {   /* threshold marker across the bar */
        const int tx = bx + 1 + (bw - 2) * m.thrPct / 100;
        s.vline(tx, by - 1, 11, t.txt, 230);
    }
    snprintf(buf, sizeof buf, "THR %d", m.thrPct);
    textRight(s, W - 4, by + 12, 1, t.dimmer, buf);

    /* -------- target row ------------------------------------------ */
    const uint16_t clsCol = m.overload ? t.red
        : (m.haveTarget ? meterColor(t, m.sigPct + 15) : t.dim);
    text(s, 4, ry, 1, t.dimmer, "TARGET");
    text(s, 4, ry + 8, tscale, clsCol, clsShort(m.overload ? CLS_OVER : m.cls));
    if (m.id10 >= 0) {
        snprintf(buf, sizeof buf, "ID %d.%d", m.id10 / 10, m.id10 % 10);
        textRight(s, W - 6, ry + 8, tscale, m.golden ? t.yellow : t.txt, buf);
    } else {
        textRight(s, W - 6, ry + 8, tscale, t.dimmer, "ID --");
    }

    /* -------- depth + confidence ---------------------------------- */
    s.hline(4, dy, W - 8, t.line);
    if (m.depthCm > 0) {
        snprintf(buf, sizeof buf, "%d", m.depthCm);
        text(s, 4, dy + 4, 2, t.cyan, buf);
        text(s, 4 + textW(buf, 2) + 2, dy + 9, 1, t.dim, "CM");
    } else {
        text(s, 4, dy + 4, 2, t.dimmer, "--");
    }
    text(s, W / 2 + 6, dy + 4, 1, t.dimmer, "CONF");
    {
        const uint16_t cc = m.conf > 0 ? confColor(t, m.conf) : t.dimmer;
        if (m.conf > 0) snprintf(buf, sizeof buf, "%d%%", m.conf);
        else snprintf(buf, sizeof buf, "--");
        text(s, W / 2 + 6, dy + 12, 2, cc, buf);
    }

    /* -------- footer ---------------------------------------------- */
    s.roundRect(0, H - 14, W, 14, 0, t.panel);
    text(s, 4, H - 11, 1, m.wifi ? t.cyan : t.red, m.wifi ? "AP FLEZJOO-17" : "AP OFF");
    textRight(s, W - 4, H - 11, 1, t.dimmer, m.scanning ? "SCAN" : "READY");
}

void renderBootCompact(Surface &s, int stage, int progressPct, int mode,
                       int themeIdx, int scrW, int scrH) {
    const Theme &t = theme(themeIdx);
    const int W = scrW > 0 ? scrW : s.W();
    const int H = scrH > 0 ? scrH : s.H();
    const int cx = W / 2;
    const int st = stage < 0 ? 0 : (stage > 2 ? 2 : stage);
    /* the 128x160 boot screen was designed first; taller panels spread
     * the same elements out instead of clustering at the top */
    const int top   = H > 200 ? (H - 160) / 2 : 2;
    const int logoY = top + 14;
    const int brandY = logoY + 34;
    const int verY  = brandY + 30;
    const int stagY = verY + 14;
    const int barY  = stagY + 18;
    const int modeY = barY + 14;

    s.clear(t.bg);
    s.roundRect(3, 3, W - 6, H - 6, 6, t.panel);
    s.roundFrame(3, 3, W - 6, H - 6, 6, t.line);

    s.roundRect(cx - 14, logoY, 28, 28, 8, t.cyan);
    text(s, cx - 9, logoY + 7, 2, t.bg, "FJ");
    brandFJ(s, cx - BRAND_FJ_W / 2, brandY, t.txt);
    textCenter(s, cx, verY, 1, t.dim, "V17.4");

    static const char *STAGES[3] = {"BOOT...", "WIFI...", "READY"};
    textCenter(s, cx, stagY, 2, st >= 2 ? t.green : t.txt, STAGES[st]);

    s.roundRect(14, barY, W - 28, 7, 3, t.panel2);
    const int pct = clampi(progressPct, 0, 100);
    if (pct > 0) s.roundRect(14, barY, (W - 28) * pct / 100, 7, 3, t.cyan);

    static const char *MODES[3] = {"PI", "3D", "GEO"};
    const int mi = mode < 0 ? 0 : (mode > 2 ? 2 : mode);
    for (int i = 0; i < 3; ++i) {
        const int w = 34, x = cx - (3 * w + 2 * 4) / 2 + i * (w + 4);
        if (i == mi) {
            s.roundRect(x, modeY, w, 14, 4, t.cyan);
            textCenter(s, x + w / 2, modeY + 3, 1, t.bg, MODES[i]);
        } else {
            s.roundFrame(x, modeY, w, 14, 4, t.line);
            textCenter(s, x + w / 2, modeY + 3, 1, t.dim, MODES[i]);
        }
    }
    /* bottom hairline keeps a tall screen from looking top-heavy */
    if (H > 200) textCenter(s, cx, H - 16, 1, t.dimmer, "ESP32-C6  BLE  SPI");
}

void renderCompactBand(Surface &band, const Input &in, const UiSettings &ui,
                       int scrW, int scrH) {
    renderCompact(band, in, ui.theme, scrW, scrH);
}
void renderBootCompactBand(Surface &band, int stage, int progressPct, int mode,
                           const UiSettings &ui, int scrW, int scrH) {
    renderBootCompact(band, stage, progressPct, mode, ui.theme, scrW, scrH);
}

} /* namespace fjhud */
