/* =====================================================================
 * FelezJoo PI v17.4 — COMPACT layout for small SPI panels
 * ---------------------------------------------------------------------
 * A 1.8" 128x160 panel cannot carry the full instrument face: a dial plus
 * four cards plus a curve turn into unreadable noise.  Compact keeps only
 * what an operator needs while swinging the coil:
 *
 *   0..17    status strip   mode chip, link dot, battery %
 *   18..92   BIG number     percentage, the whole point of a bigger panel
 *   93..107  signal bar     with a threshold marker
 *   108..126 target row     class name + ID
 *   127..145 second row     depth + confidence
 *   146..159 footer         AP name (truncated)
 *
 * Works for 128x160, 240x240 and anything in between: the renderer is told
 * the REAL screen size and clips to the band it was handed.
 * ===================================================================== */
#ifndef FJ_HUD_COMPACT_H
#define FJ_HUD_COMPACT_H
#include "fj_hud.h"

namespace fjhud {

/* Full-screen paint.  `scrW`/`scrH` are the panel size, NOT the surface
 * height; pass 0,0 to use the surface size (preview / unit tests). */
void renderCompact(Surface &s, const Input &in, int themeIdx = 0,
                   int scrW = 0, int scrH = 0);
void renderBootCompact(Surface &s, int stage, int progressPct, int mode,
                       int themeIdx = 0, int scrW = 0, int scrH = 0);

/* Banded variants for the ESP32 sketch: same code, the Surface already
 * clips to its own rows, so one call per band covers the whole screen. */
void renderCompactBand(Surface &band, const Input &in, const UiSettings &ui,
                       int scrW, int scrH);
void renderBootCompactBand(Surface &band, int stage, int progressPct, int mode,
                           const UiSettings &ui, int scrW, int scrH);

} /* namespace fjhud */
#endif /* FJ_HUD_COMPACT_H */
