/* =====================================================================
 * FelezJoo PI v17.3 — LANDSCAPE HUD (320 x 172)
 * ---------------------------------------------------------------------
 * The ST7789 panel is mounted 320 wide x 172 high on the v17 housing, so
 * the instrument face is re-laid-out for that aspect ratio instead of
 * squeezing the portrait screen.
 *
 *   0 .. 33    header   brand, link, wifi, battery
 *   36 .. 106  dial     semicircle, centre (160, 106), R_OUT 62
 *   36 .. 106  right    class + ID card (224..314)
 *   110 .. 130 chips    SENS | SNR | NOISE | DEPTH | CONF (one row)
 *   134 .. 150 decay    mini equivalent-time curve
 *   154 .. 170 footer   mode, AP, phone, scan state
 *
 * Everything is drawn through the same Surface, Theme and Model as the
 * portrait HUD, so both orientations share one data model and one theme.
 * ===================================================================== */
#ifndef FJ_HUD_LAND_H
#define FJ_HUD_LAND_H
#include "fj_hud.h"

namespace fjhud {

static const int LAND_W = 320;
static const int LAND_H = 172;
static const int LAND_BAND_H = 32;      /* 6 bands cover 172 rows */

void renderHudLand(Surface &s, const Input &in, int themeIdx = 0);
void renderBootLand(Surface &s, int stage, int progressPct, int mode, int themeIdx = 0);
/* Banded variant used by the firmware (s.y0 selects the band). */
void renderHudLandBand(Surface &band, const Input &in, const UiSettings &ui);
void renderBootLandBand(Surface &band, int stage, int progressPct, int mode,
                        const UiSettings &ui);

} /* namespace fjhud */
#endif /* FJ_HUD_LAND_H */
