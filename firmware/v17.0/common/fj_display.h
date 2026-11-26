/* =====================================================================
 * FelezJoo PI v17.4 — display profiles (onboard + external SPI panels)
 * ---------------------------------------------------------------------
 * The v17 board can drive either:
 *   - the onboard 1.47" ST7789 (172 x 320) shipped on the Waveshare
 *     ESP32-C6-LCD-1.47, or
 *   - an external SPI TFT wired to the free header pins when the small
 *     panel is not readable enough outdoors.
 *
 * TFT_eSPI bakes width/height/offsets into the build, so the panel is
 * chosen at *compile time* by PANEL_ID (see display_cfg.h / the sketch).
 * Everything above that (layout choice, band rendering, screen on/off)
 * is runtime.
 *
 * Layout selection rule (no guessing):
 *   >= 300 px on the long edge -> portrait/landscape full instrument
 *   <  300 px on the long edge -> compact layout (big number + bar)
 * ===================================================================== */
#ifndef FJ_DISPLAY_H
#define FJ_DISPLAY_H
#include <stdint.h>

namespace fjdisp {

enum PanelId : uint8_t {
    PANEL_ST7789_172x320 = 0,   /* onboard Waveshare 1.47"                 */
    PANEL_ST7735_128x160 = 1,   /* 1.8" red/green tab, the classic upgrade */
    PANEL_ST7789_128x160 = 2,   /* 1.8" ST7789 variant                     */
    PANEL_ST7789_240x240 = 3,   /* 1.3"/1.54" square                       */
    PANEL_ILI9341_240x320 = 4,  /* 2.4"/2.8"                                */
    PANEL_COUNT = 5
};

enum Layout : uint8_t { LAYOUT_FULL = 0, LAYOUT_COMPACT = 1 };

enum Driver : uint8_t {
    DRV_ST7789 = 0, DRV_ST7735 = 1, DRV_ILI9341 = 2
};

struct Panel {
    const char *name;
    Driver driver;
    int16_t  w, h;         /* native (rotation 0) pixel size              */
    int16_t  x_off, y_off; /* controller RAM offset, panel specific       */
    bool     invert;       /* INVON required                              */
    bool     bgr;          /* BGR colour order instead of RGB             */
    uint32_t spi_hz;
    uint16_t bl_pin;       /* backlight pin on the module (0 = tied high) */
    const char *note;
};

/* Offsets are the values these panels normally need; a "green tab" ST7735
 * and a "red tab" differ, so both are documented in the note and the
 * sketch exposes Y_OFF as an override define. */
static inline Panel profile(PanelId id) {
    switch (id) {
        case PANEL_ST7735_128x160:
            return {"ST7735 1.8\" 128x160", DRV_ST7735, 128, 160, 0, 24,
                    true, false, 27000000, 0,
                    "red tab: y_off 24 (green tab: y_off 0) - check your panel"};
        case PANEL_ST7789_128x160:
            return {"ST7789 1.8\" 128x160", DRV_ST7789, 128, 160, 0, 0,
                    true, false, 40000000, 0, "no offset needed on most modules"};
        case PANEL_ST7789_240x240:
            return {"ST7789 1.3\" 240x240", DRV_ST7789, 240, 240, 0, 0,
                    true, false, 40000000, 0, "square panel, landscape = portrait"};
        case PANEL_ILI9341_240x320:
            return {"ILI9341 2.4\"/2.8\" 240x320", DRV_ILI9341, 240, 320, 0, 0,
                    false, false, 40000000, 0, "needs 3.3V logic; BL pin often active low"};
        case PANEL_ST7789_172x320:
        default:
            return {"ST7789 1.47\" 172x320 (onboard)", DRV_ST7789, 172, 320, 0, 34,
                    true, false, 27000000, 22, "onboard Waveshare module, BL on GPIO22"};
    }
}

/* Compact is for panels under 300 px on the long edge: a 128x160 screen
 * cannot show four cards, a dial and a decay curve legibly. */
static inline Layout layoutFor(const Panel &p) {
    const int16_t lo = p.w > p.h ? p.w : p.h;
    return lo < 300 ? LAYOUT_COMPACT : LAYOUT_FULL;
}

/* Logical size after rotation. Landscape is only offered when the panel is
 * wide enough to make it worthwhile (>= 200 px on the long edge). */
static inline int16_t logicalW(const Panel &p, bool landscape) {
    return landscape ? (p.w > p.h ? p.w : p.h) : (p.w > p.h ? p.h : p.w);
}
static inline int16_t logicalH(const Panel &p, bool landscape) {
    return landscape ? (p.w > p.h ? p.h : p.w) : (p.w > p.h ? p.w : p.h);
}
/* Landscape is offered whenever the panel is a rectangle.  A square panel
 * (240x240) has literally nothing to gain from a quarter turn, so it is the
 * only exception.  The 1.8" 128x160 does benefit: turned on its side it is
 * 160 wide, which is enough for the compact layout, and it matches how the
 * coil is swung (wide, low).  The renderer takes the real size, so a small
 * landscape screen is supported rather than refused. */
static inline bool supportsLandscape(const Panel &p) {
    return p.w != p.h;
}

/* ST7789 rotation for 320x172 on the onboard module: 3.
 * For a native-landscape external panel (128x160 rotated) the sketch
 * uses the same rule: 1 = portrait, 3 = landscape. */
static inline uint8_t rotationFor(const Panel &p, bool landscape) {
    const bool native_land = p.w > p.h;
    if (landscape) return native_land ? 0 : 3;
    return native_land ? 1 : 0;
}

/* Band buffer size needed for one band of a given logical width. */
static inline uint32_t bandBytes(int16_t w, int16_t bandH) {
    return (uint32_t)w * (uint32_t)bandH * 2u;
}

} /* namespace fjdisp */
#endif /* FJ_DISPLAY_H */
