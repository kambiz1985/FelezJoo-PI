/* =====================================================================
 * hud_preview — render the v17.3 device HUD to PNG on the PC.
 * ---------------------------------------------------------------------
 * It compiles the *real* HUD code (common/fj_hud.cpp) and writes three
 * PNGs: dark theme, light theme and the boot screen.  A bright screen is
 * unreadable outdoors, so the light theme gets its own preview.
 *
 * Build: see tools/render_hud_preview.sh (no libraries needed).
 * Usage: ./hud_preview out_dir
 * ===================================================================== */
#include "../common/fj_hud.h"
#include "../common/fj_hud_land.h"
#include "../common/fj_hud_compact.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>

using namespace fjhud;

static const int W = 172, H = 320;          /* portrait  */
static const int LW = 320, LH = 172;        /* landscape */

/* ---------- minimal PNG writer (zlib "stored" blocks, no deps) ----- */
static void put_u32(FILE *f, uint32_t v) {
    fputc((int)((v >> 24) & 0xFF), f); fputc((int)((v >> 16) & 0xFF), f);
    fputc((int)((v >> 8) & 0xFF), f);  fputc((int)(v & 0xFF), f);
}
static uint32_t crc32_calc(const uint8_t *d, size_t n) {
    static uint32_t table[256];
    static bool init = false;
    if (!init) {
        for (uint32_t i = 0; i < 256; ++i) {
            uint32_t c = i;
            for (int k = 0; k < 8; ++k) c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            table[i] = c;
        }
        init = true;
    }
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < n; ++i) c = table[(c ^ d[i]) & 0xFF] ^ (c >> 8);
    return c ^ 0xFFFFFFFFu;
}
static void chunk(FILE *f, const char *type, const std::vector<uint8_t> &data) {
    put_u32(f, (uint32_t)data.size());
    std::vector<uint8_t> crcbuf;
    crcbuf.insert(crcbuf.end(), type, type + 4);
    crcbuf.insert(crcbuf.end(), data.begin(), data.end());
    fwrite(type, 1, 4, f);
    if (!data.empty()) fwrite(data.data(), 1, data.size(), f);
    put_u32(f, crc32_calc(crcbuf.data(), crcbuf.size()));
}
static bool write_png(const char *path, const uint16_t *px, int w, int h, int scale) {
    const int sw = w * scale, sh = h * scale;
    std::vector<uint8_t> raw;
    raw.reserve((size_t)sh * (sw * 3 + 1));
    for (int y = 0; y < sh; ++y) {
        raw.push_back(0);
        for (int x = 0; x < sw; ++x) {
            const uint16_t v = px[(y / scale) * w + (x / scale)];
            const uint8_t r = (uint8_t)(((v >> 11) & 0x1F) * 255 / 31);
            const uint8_t g = (uint8_t)(((v >> 5) & 0x3F) * 255 / 63);
            const uint8_t b = (uint8_t)((v & 0x1F) * 255 / 31);
            raw.push_back(r); raw.push_back(g); raw.push_back(b);
        }
    }
    /* zlib stream with stored (uncompressed) deflate blocks */
    std::vector<uint8_t> z;
    z.push_back(0x78); z.push_back(0x01);
    size_t pos = 0;
    while (pos < raw.size()) {
        const size_t n = (raw.size() - pos) > 65535 ? 65535 : (raw.size() - pos);
        z.push_back((pos + n >= raw.size()) ? 0x01 : 0x00);
        z.push_back((uint8_t)(n & 0xFF)); z.push_back((uint8_t)(n >> 8));
        z.push_back((uint8_t)(~n & 0xFF)); z.push_back((uint8_t)((~n >> 8) & 0xFF));
        z.insert(z.end(), raw.begin() + pos, raw.begin() + pos + n);
        pos += n;
    }
    uint32_t a = 1, b = 0;
    for (uint8_t v : raw) { a = (a + v) % 65521; b = (b + a) % 65521; }

    z.push_back((uint8_t)(b >> 8)); z.push_back((uint8_t)b);
    z.push_back((uint8_t)(a >> 8)); z.push_back((uint8_t)a);

    FILE *f = fopen(path, "wb");
    if (!f) return false;
    static const uint8_t sig[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
    fwrite(sig, 1, 8, f);
    std::vector<uint8_t> ihdr;
    ihdr.push_back((uint8_t)(sw >> 24)); ihdr.push_back((uint8_t)(sw >> 16));
    ihdr.push_back((uint8_t)(sw >> 8));  ihdr.push_back((uint8_t)sw);
    ihdr.push_back((uint8_t)(sh >> 24)); ihdr.push_back((uint8_t)(sh >> 16));
    ihdr.push_back((uint8_t)(sh >> 8));  ihdr.push_back((uint8_t)sh);
    ihdr.push_back(8); ihdr.push_back(2); ihdr.push_back(0); ihdr.push_back(0); ihdr.push_back(0);
    chunk(f, "IHDR", ihdr);
    chunk(f, "IDAT", z);
    chunk(f, "IEND", {});
    fclose(f);
    return true;
}

/* ---------- sample data ------------------------------------------- */
static uint16_t g_curve[40];

static Input sample(int variant) {
    Input in;
    in.linked = true; in.age_ms = 120; in.wifi = true;
    in.threshold = 24; in.noise = 5; in.sens = 12;
    in.battery_mv = 12420; in.snr_x10 = 104;
    in.mode = 0;
    in.curve = g_curve; in.curve_active = true;
    switch (variant) {
        case 0:   /* gold target at 24 cm, strong signal */
            in.strength = 84; in.id10 = 430; in.fe = 55; in.depth_cm = 24;
            in.cls = CLS_GOLD; in.confidence = 88; in.scanning = true;
            break;
        case 1:   /* iron junk close to the coil */
            in.strength = 41; in.id10 = 120; in.fe = 260; in.depth_cm = 9;
            in.cls = CLS_IRON; in.confidence = 41;
            break;
        case 2:   /* no target, link healthy */
            in.strength = 6; in.id10 = -1; in.fe = -1; in.depth_cm = -1;
            in.cls = CLS_NONE; in.confidence = 0; in.threshold = 8;
            break;
        default:  /* overload */
            in.strength = 100; in.id10 = -1; in.fe = -1; in.depth_cm = -1;
            in.cls = CLS_OVER; in.confidence = 0; in.flags = 0x01;
            break;
    }
    for (int i = 0; i < 40; ++i) {
        const float amp = variant == 2 ? 120.0f : (variant == 3 ? 1600.0f : 880.0f);
        const float tau = variant == 1 ? 4.0f : 9.0f;
        g_curve[i] = (uint16_t)(18.0f + amp * expf(-i * 1.6f / tau));
    }
    return in;
}

int main(int argc, char **argv) {
    const char *dir = argc > 1 ? argv[1] : "build";
    std::vector<uint16_t> fb((size_t)W * H);

    struct Job { const char *file; int theme; int variant; bool boot; };
    const Job jobs[] = {
        {"hud_dark_gold.png",  0, 0, false},
        {"hud_dark_iron.png",  0, 1, false},
        {"hud_dark_idle.png",  0, 2, false},
        {"hud_dark_over.png",  0, 3, false},
        {"hud_light_gold.png", 1, 0, false},
        {"hud_boot.png",       0, 0, true},
    };
    for (const Job &j : jobs) {
        Surface s(fb.data(), W, H, 0);
        if (j.boot) renderBoot(s, 2, 100, 0, j.theme);
        else renderHud(s, sample(j.variant), j.theme);
        char path[512];
        snprintf(path, sizeof path, "%s/%s", dir, j.file);
        if (!write_png(path, fb.data(), W, H, 3)) {
            std::fprintf(stderr, "cannot write %s\n", path);
            return 1;
        }
        std::printf("wrote %s\n", path);
    }

    /* ---- landscape orientation (panel mounted 320 x 172) ---------- */
    std::vector<uint16_t> lfb((size_t)LW * LH);
    static uint16_t lcurve[40];
    for (int i = 0; i < 40; ++i)
        lcurve[i] = (uint16_t)(1000.0 * std::exp(-i / 6.0));
    struct LJob { const char *file; int theme; int variant; bool boot; };
    const LJob ljobs[] = {
        {"land_gold.png",  0, 0, false},
        {"land_iron.png",  0, 1, false},
        {"land_idle.png",  0, 2, false},
        {"land_over.png",  0, 3, false},
        {"land_light.png", 1, 0, false},
        {"land_boot.png",  0, 0, true},
    };
    for (const LJob &j : ljobs) {
        Input in = sample(j.variant);
        in.curve = lcurve;
        in.curve_active = true;
        Surface s(lfb.data(), LW, LH, 0);
        if (j.boot) renderBootLand(s, 2, 100, 0, j.theme);
        else renderHudLand(s, in, j.theme);
        char path[512];
        snprintf(path, sizeof path, "%s/%s", dir, j.file);
        if (!write_png(path, lfb.data(), LW, LH, 3)) {
            std::fprintf(stderr, "cannot write %s\n", path);
            return 1;
        }
        std::printf("wrote %s\n", path);
    }
    /* ---- compact layout for small SPI panels (1.8" 128x160, 240x240) */
    struct CJob { const char *file; int w, h; int theme; int variant; bool boot; };
    const CJob cjobs[] = {
        {"compact_128x160_gold.png", 128, 160, 0, 0, false},
        {"compact_128x160_idle.png", 128, 160, 0, 2, false},
        {"compact_240x240_gold.png", 240, 240, 0, 0, false},
        {"compact_128x160_boot.png", 128, 160, 0, 0, true},
    };
    for (const CJob &j : cjobs) {
        std::vector<uint16_t> cfb((size_t)j.w * j.h);
        Input in = sample(j.variant);
        Surface s(cfb.data(), j.w, j.h, 0);
        if (j.boot) renderBootCompact(s, 2, 100, 0, j.theme, j.w, j.h);
        else renderCompact(s, in, j.theme, j.w, j.h);
        char path[512];
        snprintf(path, sizeof path, "%s/%s", dir, j.file);
        if (!write_png(path, cfb.data(), j.w, j.h, 4)) {
            std::fprintf(stderr, "cannot write %s\n", path);
            return 1;
        }
        std::printf("wrote %s\n", path);
    }
    return 0;
}
