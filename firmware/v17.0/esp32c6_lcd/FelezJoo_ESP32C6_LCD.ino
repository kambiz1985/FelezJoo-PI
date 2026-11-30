/* =====================================================================
 * FelezJoo PI v17.0 — ESP32-C6 + 1.47" ST7789 HMI / Android bridge
 * ---------------------------------------------------------------------
 * Waveshare ESP32-C6-LCD-1.47 pinout used here (verified from the
 * Waveshare wiki): LCD MOSI=6, SCLK=7, CS=14, DC=15, RST=21, BL=22,
 * TF MISO=5, TF CS=4, RGB LED=8.  Link to the BlackPill uses the board's
 * UART0 header: TX=GPIO16, RX=GPIO17 (Arduino-ESP32 defaults), 3.3 V and
 * GND.  Both boards must share ground.
 *
 * The phone connects to the `FLEZJOO-17` Wi-Fi AP (password 12345678) and
 * opens http://192.168.4.1 .  The single-file web app is stored in flash
 * (web_app.h, generated from app/index.html) and works offline / as a PWA.
 * No cloud, no account, no external libraries on the phone.
 * ===================================================================== */
/* ---------------------------------------------------------------------
 * DISPLAY SELECTION (compile time — TFT_eSPI bakes these in)
 * 0 = onboard ST7789 172x320   1 = ST7735 1.8" 128x160
 * 2 = ST7789 128x160           3 = ST7789 240x240      4 = ILI9341 240x320
 * An external panel shares the onboard SPI bus (MOSI 6, SCLK 7, DC 15,
 * RST 21) and only needs its own CS on GPIO14.
 * --------------------------------------------------------------------- */
#define PANEL_ID 0

#if PANEL_ID == 1
  #define ST7735_DRIVER
  #define TFT_WIDTH  128
  #define TFT_HEIGHT 160
  #define ST7735_INITB
  #define SPI_FREQUENCY 27000000
#elif PANEL_ID == 2
  #define ST7789_DRIVER
  #define TFT_WIDTH  128
  #define TFT_HEIGHT 160
  #define SPI_FREQUENCY 40000000
#elif PANEL_ID == 3
  #define ST7789_DRIVER
  #define TFT_WIDTH  240
  #define TFT_HEIGHT 240
  #define SPI_FREQUENCY 40000000
#elif PANEL_ID == 4
  #define ILI9341_DRIVER
  #define TFT_WIDTH  240
  #define TFT_HEIGHT 320
  #define SPI_FREQUENCY 40000000
#else
  #define ST7789_DRIVER
  #define TFT_WIDTH  172
  #define TFT_HEIGHT 320
  #define SPI_FREQUENCY 27000000
#endif

#define USER_SETUP_LOADED 1
#define TFT_MOSI   6
#define TFT_SCLK   7
#define TFT_CS    14
#define TFT_DC    15
#define TFT_RST   21
#define TFT_BL    22
#define TFT_BACKLIGHT_ON HIGH
#define LOAD_GLCD

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <HardwareSerial.h>
#include <TFT_eSPI.h>
#include "../common/fj_protocol.h"
#include "../common/fj_hud.h"
#include "../common/fj_hud_land.h"
#include "../common/fj_hud_compact.h"
#include "../common/fj_display.h"
#include "../common/fj_audio.h"
#include "web_app.h"

using namespace fjdisp;
/* fjhud::CLS_* shadows fjproto::CLS_* (both describe target classes), so
 * the HUD types are named explicitly rather than pulled in wholesale. */

using namespace fjproto;

static const char *AP_SSID = "FLEZJOO-17";
static const char *AP_PASS = "12345678";

TFT_eSPI tft = TFT_eSPI();
WebServer server(80);
DNSServer dns;
HardwareSerial Link(1);       /* UART1: RX=17, TX=16 */

static Decoder decoder;
static Telemetry tel{};
static Curve curve{};
static uint32_t last_tel_ms = 0;
static uint32_t last_curve_ms = 0;
static uint32_t last_draw_ms = 0;
static uint8_t seq_tx = 0;
static uint32_t point_seq = 0;
static uint8_t dev_mode = 0;        /* 0=PI 1=3D Scan 2=GEO (chosen in the web app boot screen) */

static const char *mode_name(uint8_t m) {
    return m == 1 ? "3D" : m == 2 ? "GEO" : "PI";
}

struct StoredPoint {
    uint32_t seq;
    ScanPoint p;
};
static const int MAX_POINTS = 2000;
static StoredPoint points[MAX_POINTS];
static int points_head = 0;
static int points_count = 0;

static uint8_t wire[320];

static void link_send(uint8_t type, const uint8_t *data, uint8_t len) {
    const size_t n = encode(type, seq_tx++, data, len, wire, sizeof(wire));
    if (n) Link.write(wire, n);
}

static void send_cmd(uint8_t cmd, uint8_t arg1 = 0, int16_t arg2 = 0) {
    uint8_t p[COMMAND_LEN];
    pack(CommandPayload{cmd, arg1, arg2, 0x5A5A5A5Au}, p);
    link_send(MSG_COMMAND, p, COMMAND_LEN);
}

/* ==================================================================== *
 *  v17.2 — منوی LCD داده‌محور + میتر عقربه‌ای صفحهٔ اصلی
 *  ------------------------------------------------------------------
 *  ▸ برای «تغییر راحت گزینه‌های منو» فقط جدول `MENU[]` را ویرایش کنید:
 *    افزودن/حذف/جابه‌جایی ردیف = تغییر یک خط. انواع:
 *      MT_VAL  مقدار عددی/گزینه‌ای (ویرایش با SHORT=+1 / LONG=تأیید)
 *      MT_TOG  روشن/خاموش (LONG = سوییچ)
 *      MT_ACT  فوری (Scan / Calibrate)
 *      MT_BACK بازگشت به صفحهٔ اصلی
 *  ▸ ورودی: کلید BOOT روی برد ESP32 (GPIO9) + کلید KEY روی BlackPill
 *    (از طریق MSG_KEY وقتی reserved[5]=1 باشد) + وب‌اپ (همه‌جا همگام).
 * ==================================================================== */
static bool scanning = false;          /* آینهٔ وضعیت اسکن برای نمایش LCD */
static bool settings_pushed = false;   /* اولین تله‌متری ⇐ push تنظیمات پیش‌فرض */

/* ---- v17.4: panel profile, orientation, onboard panel state, audio ---- */
static bool     landscape = true;      /* چیدمان عرضی (پیش‌فرض قاب)          */
static PanelId  panel_id  = (PanelId)PANEL_ID;
static Panel    panel     = profile(panel_id);
static Layout   layout    = LAYOUT_FULL;
static bool     onboard_off = false;   /* پنل کوچک ماژول خاموش است          */
static int      scr_w = 320, scr_h = 172;
static uint16_t *band_buf = nullptr;   /* بافر باند، بعد از انتخاب پنل      */
static fjaudio::Settings aud;          /* مسیر صدا (بیزر/خاموش)             */

static void apply_orientation();
static void set_onboard_off(bool off);
static void render_band(int y0);
static void apply_backlight();

/* ------------------------------------------------------------------ */
/* v17.4 audio: detector events -> cue queue.  Edge triggered, so a    */
/* steady signal never machine-guns the buzzer; the queue throttles.   */
/* Runs in the link task and only pushes - never blocks.               */
/* ------------------------------------------------------------------ */
static bool prev_hit = false, prev_link = false, prev_low = false;
static void audio_events(const Telemetry &t) {
    const bool hit = (t.strength >= t.threshold) && t.cls != fjproto::CLS_NONE;
    if (hit && !prev_hit) {
        fjaudio::push(t.cls == fjproto::CLS_IRON ? fjaudio::CUE_IRON
                                                 : fjaudio::CUE_TARGET);
    }
    if ((t.flags & FLAG_OVERLOAD) && !prev_hit) fjaudio::push(fjaudio::CUE_OVERLOAD);
    prev_hit = hit;

    const bool link = (millis() - last_tel_ms) < 2000;
    if (link != prev_link) {
        fjaudio::push(link ? fjaudio::CUE_LINK_OK : fjaudio::CUE_LINK_LOST);
        prev_link = link;
    }
    const bool low = (t.battery_mv > 3000 && t.battery_mv < 10500);
    if (low && !prev_low) fjaudio::push(fjaudio::CUE_LOW_BATTERY);
    prev_low = low;
}

static Settings default_settings() {
    Settings s{};
    s.sens = 10; s.target_mask = 0x0F; s.ground = 5; s.speed = 5;
    s.filters = 0x1F3; s.iron_reject = 14;
    s.pulse_width_us = 150; s.frequency_hz = 200; s.integral_us = 44; s.coil_cm = 24;
    return s;                            /* reserved صفر = رفتار پیش‌فرض (سازگاری معکوس) */
}
static Settings cur = default_settings();

/* مقادیر قابل ویرایش از منو — اشاره‌گرهای جدول MENU به همین‌هاست */
struct Mv {
    uint8_t sens, iron, ground, tr, tone, vol, gv, mf, smode, mode;
};
static Mv mv = {10, 14, 5, 1, 5, 10, 0, 0, 0, 0};
static uint32_t mv_ver = 0;             /* با هر تغییر وب/منو زیاد می‌شود → باز رسم منو */

static void sync_mv_from_cur() {
    mv.sens = cur.sens; mv.iron = cur.iron_reject; mv.ground = cur.ground;
    mv.tone = cur.reserved[1] ? cur.reserved[1] : 5;
    mv.vol = cur.reserved[2]; mv.smode = cur.reserved[3]; mv.mode = cur.reserved[4];
    mv.tr = (cur.reserved[0] & SETTINGS_FLAG_FREEZE_GB) ? 0 : 1;
    mv.gv = (cur.reserved[0] & SETTINGS_FLAG_GOLD_VOICE) ? 1 : 0;
    mv.mf = (cur.reserved[0] & SETTINGS_FLAG_MULTI_FREQ) ? 1 : 0;
    dev_mode = mv.mode;
}

/* ارسال کامل Settings به STM32 با اعمال مقادیر منو + پرچم مالکیت کلید */
static void push_settings() {
    cur.sens = mv.sens; cur.iron_reject = mv.iron; cur.ground = mv.ground;
    uint8_t fl = 0;
    if (mv.mf)  fl |= SETTINGS_FLAG_MULTI_FREQ;
    if (!mv.tr) fl |= SETTINGS_FLAG_FREEZE_GB;   /* Tracking خاموش = فریز بالانس */
    if (mv.gv)  fl |= SETTINGS_FLAG_GOLD_VOICE;
    cur.reserved[0] = fl;
    cur.reserved[1] = mv.tone;
    cur.reserved[2] = mv.vol;
    cur.reserved[3] = mv.smode;
    cur.reserved[4] = mv.mode;
    cur.reserved[5] = 0x01;                      /* LCD menu owns the STM32 KEY */
    uint8_t p[SETTINGS_LEN];
    pack(cur, p);
    link_send(MSG_SETTINGS, p, SETTINGS_LEN);
    dev_mode = mv.mode;
}

/* ---------------- جدول منو (اینجا را ویرایش کنید) ---------------- */
enum MType : uint8_t { MT_BACK, MT_VAL, MT_TOG, MT_ACT };
struct MItem {
    const char *label;
    MType type;
    uint8_t *ptr;        /* MT_VAL/MT_TOG: اشاره‌گر به mv — MT_ACT: arg در lo */
    uint8_t lo, hi;      /* بازهٔ مقدار */
    const char *const *opts;  /* نام گزینه‌ها یا nullptr برای عددی */
};
static const char *OPT_ONOFF[] = {"OFF", "ON"};
static const char *OPT_SMODE[] = {"Custom", "Coin", "Treasure", "MaxDepth", "Cavity"};
static const char *OPT_MODE[]  = {"PI", "3D", "GEO"};

static MItem MENU[] = {
    /* label         type      ptr          lo  hi  opts */
    {"Sensitivity",  MT_VAL,  &mv.sens,      1, 20, nullptr},
    {"Iron Reject",  MT_VAL,  &mv.iron,      0, 30, nullptr},
    {"Ground",       MT_VAL,  &mv.ground,    0, 10, nullptr},
    {"Tracking",     MT_TOG,  &mv.tr,        0,  1, OPT_ONOFF},
    {"Tone",         MT_VAL,  &mv.tone,      1, 12, nullptr},
    {"Volume",       MT_VAL,  &mv.vol,       0, 10, nullptr},
    {"Gold Voice",   MT_TOG,  &mv.gv,        0,  1, OPT_ONOFF},
    {"Multi Freq",   MT_TOG,  &mv.mf,        0,  1, OPT_ONOFF},
    {"Search Mode",  MT_VAL,  &mv.smode,     0,  4, OPT_SMODE},
    {"Device Mode",  MT_VAL,  &mv.mode,      0,  2, OPT_MODE},
    {"Scan 360",     MT_ACT,  nullptr,       1,  0, nullptr},   /* arg=1 */
    {"Calibrate",    MT_ACT,  nullptr,       2,  0, nullptr},   /* arg=2 */
    {"< Back",       MT_BACK, nullptr,       0,  0, nullptr},
};
static const uint8_t MENU_N = sizeof(MENU) / sizeof(MENU[0]);

/* ---------------- ماشین حالت UI ---------------- */
enum UiState : uint8_t { UI_MAIN, UI_MENU, UI_EDIT };
static UiState ui_state = UI_MAIN;
static uint8_t ui_cur = 0;
static uint8_t ui_edit = 0;
static bool ui_dirty = true;

static String item_value_str(const MItem &it) {
    if (it.type == MT_BACK) return String("");
    if (it.type == MT_ACT)  return String(">");
    if (it.opts) {
        uint8_t v = *it.ptr;
        return String(it.opts[v <= it.hi ? v : 0]);
    }
    return String(*it.ptr);
}

/* یک رویداد کلید: false=کوتاه، true=بلند */
static void ui_key(bool lng) {
    if (ui_state == UI_MAIN) {
        if (lng) { ui_state = UI_MENU; ui_cur = 0; ui_dirty = true; }
        else {
            scanning = !scanning;
            send_cmd(scanning ? CMD_START_SCAN : CMD_STOP_SCAN);
            ui_dirty = true;
        }
    } else if (ui_state == UI_MENU) {
        MItem &it = MENU[ui_cur];
        if (!lng) {
            ui_cur = (uint8_t)((ui_cur + 1) % MENU_N);
            ui_dirty = true;
        } else {
            if (it.type == MT_BACK) { ui_state = UI_MAIN; ui_dirty = true; }
            else if (it.type == MT_VAL) { ui_state = UI_EDIT; ui_edit = ui_cur; ui_dirty = true; }
            else if (it.type == MT_TOG) { *it.ptr = *it.ptr ? 0 : 1; push_settings(); mv_ver++; ui_dirty = true; }
            else if (it.type == MT_ACT) {
                if (it.lo == 1) { scanning = !scanning; send_cmd(scanning ? CMD_START_SCAN : CMD_STOP_SCAN); }
                else if (it.lo == 2) send_cmd(CMD_CALIBRATE, 0);
                ui_state = UI_MAIN; ui_dirty = true;
            }
        }
    } else {  /* UI_EDIT */
        MItem &it = MENU[ui_edit];
        if (!lng) {
            uint8_t v = (uint8_t)(*it.ptr + 1);
            if (v > it.hi) v = it.lo;
            *it.ptr = v;
            push_settings(); mv_ver++; ui_dirty = true;
        } else {
            push_settings(); mv_ver++;
            ui_state = UI_MENU; ui_dirty = true;
        }
    }
}

/* دکمهٔ BOOT روی برد ESP32-C6 (GPIO9، فعال‌شده با LOW) */
static void poll_boot_button() {
    static uint32_t down_ms = 0, last_change = 0;
    static bool last = true;            /* true = رها */
    const bool st = (digitalRead(9) != LOW);
    const uint32_t now = millis();
    if (st == last || now - last_change < 30) return;
    last_change = now;
    if (!st) down_ms = now;             /* فشرد */
    else if (down_ms) {                 /* رها کرد */
        const uint32_t held = now - down_ms;
        down_ms = 0;
        ui_key(held > 600);
    }
    last = st;
}

/* -------------------------------------------------------------------- */
static void on_frame(uint8_t type, uint8_t, const uint8_t *data, uint8_t len, void *) {
    if (type == MSG_TELEMETRY && len == TELEMETRY_LEN) {
        tel = unpack_telemetry(data);
        last_tel_ms = millis();
        audio_events(tel);
        if (!settings_pushed) { settings_pushed = true; push_settings(); }
    } else if (type == MSG_KEY && len == KEY_LEN) {
        const KeyEvent k = unpack_key(data);
        if (k.press == 1 || k.press == 2) ui_key(k.press == 2);
    } else if (type == MSG_SCANPOINT && len == POINT_LEN) {
        StoredPoint &slot = points[points_head];
        slot.seq = ++point_seq;
        slot.p = unpack_point(data);
        points_head = (points_head + 1) % MAX_POINTS;
        if (points_count < MAX_POINTS) ++points_count;
    } else if (type == MSG_CURVE && len == CURVE_LEN) {
        curve = unpack_curve(data);
        last_curve_ms = millis();
    }
}

/* -------------------------------------------------------------------- */
static String json_escape(const String &s) {
    String o;
    o.reserve(s.length() + 8);
    for (unsigned i = 0; i < s.length(); ++i) {
        const char c = s.charAt(i);
        if (c == '"' || c == '\\') { o += '\\'; o += c; }
        else o += c;
    }
    return o;
}

static void handle_root() {
    server.sendHeader("Cache-Control", "no-store");
    server.send_P(200, "text/html; charset=utf-8", (const char *)WEB_APP_HTML);
}

static void handle_manifest() {
    static const char manifest[] =
        "{\"name\":\"FelezJoo PI v17\",\"short_name\":\"FelezJoo\",\"start_url\":\"/\","
        "\"display\":\"standalone\",\"background_color\":\"#071018\",\"theme_color\":\"#071018\","
        "\"icons\":[]}";
    server.send(200, "application/manifest+json", manifest);
}

static void handle_state() {
    String s;
    s.reserve(900);
    s += "{\"telemetry\":{";
    s += "\"t\":" + String(tel.t_ms);
    s += ",\"strength\":" + String(tel.strength);
    s += ",\"threshold\":" + String(tel.threshold);
    s += ",\"noise\":" + String(tel.noise);
    s += ",\"baseline\":" + String(tel.baseline);
    s += ",\"id\":" + String(tel.id10);
    s += ",\"fe\":" + String(tel.fe);
    s += ",\"depth\":" + String(tel.depth_cm);
    s += ",\"battery\":" + String(tel.battery_mv);
    s += ",\"snr\":" + String(tel.snr_x10);
    s += ",\"cls\":" + String(tel.cls);
    s += ",\"flags\":" + String(tel.flags);
    s += ",\"sens\":" + String(tel.sens);
    s += ",\"speed\":" + String(tel.speed);
    s += ",\"conf\":" + String(tel.confidence);
    s += ",\"age\":" + String(millis() - last_tel_ms);
    /* v17.4: display + audio description (same shape as the web app expects) */
    s += ",\"display\":{\"panel\":" + String((int)panel_id);
    s += ",\"name\":\"" + String(panel.name) + "\"";
    s += ",\"w\":" + String(scr_w) + ",\"h\":" + String(scr_h);
    s += ",\"landscape\":" + String(landscape ? 1 : 0);
    s += ",\"layout\":\"" + String(layout == LAYOUT_COMPACT ? "compact" : "full") + "\"";
    s += ",\"onboard_off\":" + String(onboard_off ? 1 : 0) + "}";
    s += ",\"audio\":{\"out\":\"" + String(fjaudio::outputName(aud.output)) + "\"";
    s += ",\"vol\":" + String(aud.volume) + ",\"muted\":" + String(aud.muted ? 1 : 0);
    s += ",\"pending\":" + String(fjaudio::pending());
    s += ",\"ble\":" + String(fjaudio::platform_ble_ready() ? 1 : 0) + "}";
    s += "}";
    server.send(200, "application/json", s);
}

static void handle_curve() {
    String s;
    s.reserve(600);
    s += "{\"samples\":[";
    for (int i = 0; i < 40; ++i) {
        if (i) s += ',';
        s += String(curve.samples[i]);
    }
    s += "],\"active\":" + String(curve.active ? 1 : 0);
    s += ",\"phase\":" + String(curve.phase);
    s += "}";
    server.send(200, "application/json", s);
}

static void handle_points() {
    const uint32_t since = server.hasArg("since")
        ? (uint32_t)server.arg("since").toInt() : 0;
    String s;
    s.reserve(4096);
    s += "{\"points\":[";
    bool first = true;
    const int n = (points_count < MAX_POINTS) ? points_count : MAX_POINTS;
    for (int i = 0; i < n; ++i) {
        const int idx = (points_head - n + i + MAX_POINTS) % MAX_POINTS;
        const StoredPoint &sp = points[idx];
        if (sp.seq <= since) continue;
        if (!first) s += ',';
        first = false;
        s += "{\"s\":" + String(sp.seq);
        s += ",\"x\":" + String(sp.p.x_cm);
        s += ",\"y\":" + String(sp.p.y_cm);
        s += ",\"z\":" + String(sp.p.z_cm);
        s += ",\"a\":" + String(sp.p.amplitude);
        s += ",\"id\":" + String(sp.p.id10);
        s += ",\"fe\":" + String(sp.p.fe);
        s += ",\"ang\":" + String(sp.p.angle_deg10);
        s += ",\"c\":" + String(sp.p.cls);
        s += ",\"q\":" + String(sp.p.quality);
        s += ",\"t\":" + String(sp.p.t_ms) + "}";
    }
    s += "],\"last\":" + String(point_seq) + "}";
    server.send(200, "application/json", s);
}

static void handle_cmd() {
    if (!server.hasArg("cmd")) { server.send(400, "text/plain", "cmd required"); return; }
    const uint8_t cmd = (uint8_t)server.arg("cmd").toInt();
    const uint8_t a1 = server.hasArg("arg1") ? (uint8_t)server.arg("arg1").toInt() : 0;
    const int16_t a2 = server.hasArg("arg2") ? (int16_t)server.arg("arg2").toInt() : 0;
    send_cmd(cmd, a1, a2);
    if (cmd == CMD_START_SCAN) scanning = true;
    else if (cmd == CMD_STOP_SCAN) scanning = false;
    if (cmd == CMD_CLEAR_MAP) { points_count = 0; points_head = 0; point_seq = 0; }
    server.send(200, "application/json", "{\"ok\":true}");
}

static inline long clamp_i(long v, long lo, long hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

static void handle_settings() {
    /* آپدیت جزئی روی `cur`؛ فیلدهای غایب دست‌نخورده می‌مانند (P1-04 clamp) */
    if (server.hasArg("sens"))   cur.sens = (uint8_t)clamp_i(server.arg("sens").toInt(), 1, 20);
    if (server.hasArg("mask"))   cur.target_mask = (uint8_t)(server.arg("mask").toInt() & 0x0F);
    if (server.hasArg("ground")) cur.ground = (uint8_t)clamp_i(server.arg("ground").toInt(), 0, 10);
    if (server.hasArg("speed"))  cur.speed = (uint8_t)clamp_i(server.arg("speed").toInt(), 0, 10);
    if (server.hasArg("filters"))cur.filters = (uint16_t)clamp_i(server.arg("filters").toInt(), 0, 0x7FFF);
    if (server.hasArg("iron"))   cur.iron_reject = (uint8_t)clamp_i(server.arg("iron").toInt(), 0, 30);
    if (server.hasArg("pulse"))  cur.pulse_width_us = (uint8_t)clamp_i(server.arg("pulse").toInt(), 30, 250);
    if (server.hasArg("pps"))    cur.frequency_hz = (uint16_t)clamp_i(server.arg("pps").toInt(), 20, 1000);
    if (server.hasArg("integ"))  cur.integral_us = (uint8_t)clamp_i(server.arg("integ").toInt(), 8, 64);
    if (server.hasArg("coil"))   cur.coil_cm = (uint8_t)clamp_i(server.arg("coil").toInt(), 5, 100);
    /* v17.1/v17.2 بایت‌های توسعه (اختیاری؛ اپ قدیمی هیچ‌کدام را نمی‌فرستد) */
    if (server.hasArg("flags")) cur.reserved[0] = (uint8_t)(server.arg("flags").toInt() & 0xFF);
    if (server.hasArg("tone"))  cur.reserved[1] = (uint8_t)clamp_i(server.arg("tone").toInt(), 1, 12);
    if (server.hasArg("vol"))   cur.reserved[2] = (uint8_t)clamp_i(server.arg("vol").toInt(), 0, 10);
    if (server.hasArg("smode")) cur.reserved[3] = (uint8_t)clamp_i(server.arg("smode").toInt(), 0, 4);
    if (server.hasArg("mode"))  cur.reserved[4] = (uint8_t)clamp_i(server.arg("mode").toInt(), 0, 2);
    cur.reserved[5] |= 0x01;                   /* LCD menu owns KEY وقتی ما زنده‌ایم */

    /* ---- v17.4 display + audio (اختیاری؛ اپ قدیمی نمی‌فرستد) ---- */
    if (server.hasArg("orient")) {
        const bool want = server.arg("orient").toInt() != 0;
        if (want != landscape) { landscape = want; apply_orientation(); }
    }
    if (server.hasArg("panel")) {
        /* فقط چیدمان/اندازه؛ کنترلر در TFT_eSPI کامپایل‌تایم است */
        const int pid = server.arg("panel").toInt();
        if (pid >= 0 && pid < PANEL_COUNT && (PanelId)pid != panel_id) {
            panel_id = (PanelId)pid;
            apply_orientation();
        }
    }
    if (server.hasArg("lcd")) set_onboard_off(server.arg("lcd").toInt() == 0);
    if (server.hasArg("bright")) {
        const int b = server.arg("bright").toInt();
        cur.reserved[6] = (uint8_t)(b < 30 ? 30 : (b > 100 ? 100 : b));
        apply_backlight();
    }
    if (server.hasArg("theme")) cur.reserved[5] = (uint8_t)((cur.reserved[5] & ~1) | (server.arg("theme").toInt() & 1));
    if (server.hasArg("audio")) {
        const int a = server.arg("audio").toInt();
        if (a >= 0 && a <= 2) aud.output = (fjaudio::Output)a;
    }
    if (server.hasArg("vol")) {
        const int v = server.arg("vol").toInt();
        cur.reserved[2] = (uint8_t)(v < 0 ? 0 : (v > 10 ? 10 : v));
        aud.volume = cur.reserved[2];
    }
    if (server.hasArg("mute")) aud.muted = server.arg("mute").toInt() != 0;
    fjaudio::configure(aud);

    sync_mv_from_cur();                        /* منوی LCD همیشه آخرین مقدار وب را نشان دهد */
    mv_ver++;
    uint8_t p[SETTINGS_LEN];
    pack(cur, p);
    link_send(MSG_SETTINGS, p, SETTINGS_LEN);
    server.send(200, "application/json", "{\"ok\":true}");
}

static void handle_not_found() {
    /* Android captive-portal probe hits an arbitrary host: always answer
     * with the web app so the "sign in to network" popup opens it. */
    handle_root();
}

/* -------------------------------------------------------------------- *
 *  صفحه‌های UI (v17.2): اصلی با میتر عقربه‌ای · منو · ویرایش مقدار
 *  پنل: ST7789 عمودی 172×320 (setRotation(0))
 * ================================================================== */
static int s_prev_y = 318;
static int py_prev(int set = -999) {
    if (set != -999) { s_prev_y = set; }
    return s_prev_y;
}

/* کمان ضخیم با پرکردن دایره‌ای — بدون وابستگی به drawArc */
static void arc_band(int cx, int cy, int r, int a0, int a1, uint16_t col, int th) {
    for (int a = a0; a <= a1; a += 2) {
        const float ra = a * 0.0174532925f;
        const int x = cx + (int)(cosf(ra) * r);
        const int y = cy + (int)(sinf(ra) * r);
        if (th <= 2) tft.drawPixel(x, y, col);
        else tft.fillCircle(x, y, th / 2, col);
    }
}

/* میتر عقربه‌ای کلاسیک: پنل + مقیاس رنگی سبز/زرد/قرمز + عقربه */
static void draw_meter(int cx, int cy, int r, int pct, bool overload) {
    const int fx = cx - r - 12, fy = cy - r - 14;
    const int fw = 2 * (r + 12), fh = r + 44;
    tft.fillRoundRect(fx, fy, fw, fh, 6, 0x10A4);       /* صورت میتر */
    tft.drawRoundRect(fx, fy, fw, fh, 6, TFT_DARKGREY);
    /* آهنگ تیرهٔ مقیاس */
    for (int dr = -3; dr <= 3; ++dr) arc_band(cx, cy, r + dr, 180, 360, 0x2945, 1);
    /* نواحی: سبز 0..55٪ · زرد 55..80٪ · قرمز 80..100٪ */
    const int a55 = 180 + 99, a80 = 180 + 144;
    for (int dr = -2; dr <= 2; ++dr) {
        arc_band(cx, cy, r + dr, 180, a55, 0x07E0, 1);
        arc_band(cx, cy, r + dr, a55 + 2, a80, 0xFFE0, 1);
        arc_band(cx, cy, r + dr, a80 + 2, 360, 0xF800, 1);
    }
    /* درجه‌ها و اعداد */
    tft.setTextSize(1);
    for (int v = 0; v <= 100; v += 5) {
        const float ra = (180 + v * 1.8f) * 0.0174532925f;
        const bool major = (v % 25 == 0);
        const int r0 = r - 6, r1 = r - (major ? 16 : 11);
        tft.drawLine(cx + (int)(cosf(ra) * r0), cy + (int)(sinf(ra) * r0),
                     cx + (int)(cosf(ra) * r1), cy + (int)(sinf(ra) * r1),
                     major ? TFT_WHITE : 0x8410);
        if (major) {
            char buf[4];
            itoa(v, buf, 10);
            const int rn = r - 27;
            const int tx = cx + (int)(cosf(ra) * rn), ty = cy + (int)(sinf(ra) * rn);
            tft.setTextColor(TFT_WHITE);
            tft.setCursor(tx - (int)strlen(buf) * 3, ty - 3);
            tft.print(buf);
        }
    }
    /* عقربه */
    const int p = constrain(pct, 0, 100);
    const float ra = (180 + p * 1.8f) * 0.0174532925f;
    const int tipx = cx + (int)(cosf(ra) * (r - 8));
    const int tipy = cy + (int)(sinf(ra) * (r - 8));
    const int bxp = -(int)(sinf(ra) * 4.5f), byp = (int)(cosf(ra) * 4.5f);
    tft.fillTriangle(cx + bxp, cy + byp, cx - bxp, cy - byp, tipx, tipy,
                     overload ? TFT_RED : 0xFF30);
    tft.fillCircle(cx, cy, 6, 0x18C3);
    tft.fillCircle(cx, cy, 2, overload ? TFT_RED : TFT_CYAN);
    /* درصد دیجیتال زیر توپی */
    String st = String(p) + "%";
    tft.setTextSize(2);
    tft.setTextColor(overload ? TFT_RED : TFT_GREEN);
    tft.setCursor(cx - (int)st.length() * 6, cy + 10);
    tft.print(st);
}

/* ================================================================== */
/* v17.4 — panel profile, orientation, banded renderers, screen off    */
/* ================================================================== */

/* Bridge between the v17.2 state (tel/cur/mv) and the shared fjhud
 * renderers, which take an Input/Model/UiSettings. */
static fjhud::UiSettings ui_st;
static fjhud::UiSettings &ui_settings() {
    ui_st.theme = (uint8_t)(cur.reserved[5] & 1);
    ui_st.brightness = cur.reserved[6] ? cur.reserved[6] : 100;
    return ui_st;
}

static fjhud::Input hud_input() {
    fjhud::Input in;
    const bool live = (millis() - last_tel_ms) < 1500;
    in.linked   = live;
    in.age_ms   = millis() - last_tel_ms;
    in.strength = live ? tel.strength : 0;
    in.threshold = tel.threshold;
    in.noise    = tel.noise;
    in.id10     = tel.id10;
    in.fe       = tel.fe;
    in.depth_cm = tel.depth_cm;
    in.confidence = tel.confidence;
    in.battery_mv = tel.battery_mv;
    in.snr_x10  = 0;   /* fjproto has no snr field; derive below */
    in.cls      = tel.cls;
    in.flags    = tel.flags;
    in.sens     = tel.sens;
    in.mode     = dev_mode;
    in.scanning = scanning;
    in.wifi     = (WiFi.softAPgetStationNum() >= 0);
    in.points   = (int16_t)points_count;
    return in;
}

/* PWM the backlight so the app's brightness slider really dims it. */
static void apply_backlight() {
    if (onboard_off) { analogWrite(TFT_BL, 0); return; }
    const int duty = (int)ui_settings().brightness * 255 / 100;
    analogWrite(TFT_BL, duty);
}

/* Resolve PANEL_ID + landscape into a rotation, a logical size and the
 * layout that fits.  The onboard 1.47" only exists on PANEL_ID 0. */
static void apply_orientation() {
    panel = profile(panel_id);
    if (!supportsLandscape(panel)) landscape = false;
    layout = (panel_id == PANEL_ST7789_172x320) ? LAYOUT_FULL : LAYOUT_COMPACT;
    tft.setRotation(rotationFor(panel, landscape));
    scr_w = supportsLandscape(panel) ? logicalW(panel, landscape) : panel.w;
    scr_h = supportsLandscape(panel) ? logicalH(panel, landscape) : panel.h;
    if (band_buf == nullptr && scr_w > 0) {
        band_buf = (uint16_t *)malloc((size_t)scr_w * fjhud::HUD_BAND_H * 2);
    }
    if (panel_id != PANEL_ST7789_172x320) onboard_off = true;
    if (!onboard_off) tft.fillScreen(TFT_BLACK);
    if (!onboard_off) apply_backlight();
}

/* Blank the small onboard panel so it does not glow through the case
 * while an external display is doing the work. */
static void set_onboard_off(bool off) {
    onboard_off = off;
    if (panel_id != PANEL_ST7789_172x320) return;   /* external panel only */
    if (off) {
        tft.fillScreen(TFT_BLACK);
        digitalWrite(TFT_BL, LOW);
    } else {
        apply_backlight();
        tft.fillScreen(TFT_BLACK);
    }
}

/* One 32-row band, rendered by the layout that fits this panel. */
static void push_band(int y0) {
    if (band_buf == nullptr) return;
    const int n = scr_w * fjhud::HUD_BAND_H;
    for (int i = 0; i < n; ++i) {
        const uint16_t v = band_buf[i];
        band_buf[i] = (uint16_t)((v >> 8) | (v << 8));   /* ST7789 is BE */
    }
    tft.pushImage(0, y0, scr_w, fjhud::HUD_BAND_H, band_buf);
}

static void render_band(int y0) {
    fjhud::Surface band(band_buf, scr_w, fjhud::HUD_BAND_H, y0);
    if (layout == LAYOUT_COMPACT) fjhud::renderCompactBand(band, hud_input(), ui_settings(), scr_w, scr_h);
    else if (landscape)           fjhud::renderHudLandBand(band, hud_input(), ui_settings());
    else                          fjhud::renderHudBand(band, hud_input(), ui_settings());
    push_band(y0);
}

/* Full banded paint — used when the HUD renderer owns the screen. */
static void draw_hud_banded() {
    if (onboard_off || band_buf == nullptr) return;
    for (int y = 0; y + fjhud::HUD_BAND_H <= scr_h; y += fjhud::HUD_BAND_H) render_band(y);
}

/* ---------------- صفحهٔ اصلی ---------------- */
static void draw_main() {
    const bool live = (millis() - last_tel_ms) < 1500;
    const bool overload = live && (((tel.flags & FLAG_OVERLOAD) != 0) || tel.cls == CLS_OVERLOAD);
    tft.fillScreen(TFT_BLACK);

    /* سربرگ + نشان حالت */
    tft.setTextSize(2); tft.setTextColor(TFT_CYAN); tft.setCursor(4, 4); tft.print("FELEZJOO");
    tft.setTextSize(1); tft.setTextColor(TFT_WHITE); tft.setCursor(104, 10); tft.print("v17.2");
    static const uint16_t mode_bg[3] = {0x001F, 0x780F, 0x0330};
    if (overload && (millis() / 350) % 2 == 0) {
        tft.fillRect(134, 4, 34, 14, TFT_RED);
        tft.setTextColor(TFT_WHITE); tft.setCursor(141, 7); tft.print("OVL!");
    } else {
        tft.fillRect(134, 4, 34, 14, mode_bg[dev_mode % 3]);
        tft.setTextColor(TFT_WHITE); tft.setCursor(138, 7); tft.print(mode_name(dev_mode));
    }
    tft.drawFastHLine(2, 22, 168, TFT_DARKGREY);

    /* میتر عقربه‌ای */
    const int base = live ? max(120, (int)tel.threshold * 5) : 120;
    const int pct = live ? constrain((int)tel.strength * 100 / max(1, base), 0, 100) : 0;
    draw_meter(86, 118, 46, pct, overload);

    /* نوار سیگنال */
    tft.drawRect(4, 190, 164, 12, TFT_DARKGREY);
    tft.fillRect(6, 192, constrain(pct * 158 / 100, 0, 158), 8,
                 overload ? TFT_RED : (live && tel.strength > tel.threshold ? TFT_GREEN : TFT_BLUE));
    tft.drawFastHLine(2, 208, 168, TFT_DARKGREY);

    /* ردیف‌های اطلاعات */
    static const char *names[] = {"--", "IRON", "NON-FE", "GOLD", "VOID", "OVL", "UNK"};
    const uint8_t cls = (live && tel.cls < 7) ? tel.cls : 0;
    tft.setTextSize(1); tft.setTextColor(TFT_WHITE);
    tft.setCursor(6, 216); tft.print("ID ");
    tft.print(live && tel.id10 >= 0 ? String(tel.id10 / 10.0, 1) : "--");
    tft.setCursor(96, 216); tft.print("DEPTH ");
    tft.print(live && tel.depth_cm > 0 ? String(tel.depth_cm) : "--");

    tft.setTextColor(cls == CLS_GOLD ? TFT_YELLOW : TFT_WHITE);
    tft.setCursor(6, 232); tft.print("TGT: "); tft.print(names[cls]);
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(96, 232); tft.print("CONF ");
    tft.print(live ? String(tel.confidence) + "%" : "--");

    tft.setCursor(6, 248); tft.print("SENS "); tft.print(String(tel.sens));
    tft.setCursor(66, 248); tft.print("NOISE "); tft.print(String(tel.noise));

    tft.setCursor(6, 264); tft.print("BAT ");
    tft.print(String(tel.battery_mv / 1000.0, 1) + "V");
    tft.setCursor(76, 264); tft.print("PTS ");
    tft.print(String(points_count));
    tft.setTextColor(live ? TFT_GREEN : TFT_RED);
    tft.setCursor(132, 264); tft.print(live ? "LINK" : "LOST");

    tft.setTextColor(TFT_CYAN);
    tft.setCursor(6, 278); tft.print("AP FLEZJOO-17  192.168.4.1");

    /* راهنمای کلید + وضعیت اسکن */
    tft.setTextColor(scanning ? TFT_GREEN : 0x8410);
    tft.setCursor(6, 292); tft.print(scanning ? "SCAN:ON" : "SCAN:OFF");
    tft.setTextColor(TFT_CYAN);
    tft.setCursor(72, 292); tft.print("SHORT:SCAN");
    tft.setCursor(118, 292); tft.print("LONG:MENU");

    /* منحنی میرایی کوچک */
    tft.drawFastHLine(4, 304, 164, TFT_DARKGREY);
    if (millis() - last_curve_ms < 3000) {
        int px = 4;
        for (int i = 0; i < 40; ++i) {
            const int y = 318 - constrain((int)curve.samples[i] / 48, 0, 13);
            const int nx = 4 + i * 4;
            if (i) tft.drawLine(px, py_prev(), nx, y, TFT_YELLOW);
            px = nx;
            py_prev(y);
        }
    }
}

/* ---------------- منوی ۱۳ گزینه‌ای (جدول MENU) ---------------- */
static uint32_t ui_last_ver = 0;
static void draw_menu() {
    tft.fillScreen(TFT_BLACK);
    tft.setTextSize(2); tft.setTextColor(TFT_CYAN); tft.setCursor(4, 4); tft.print("MENU");
    tft.setTextSize(1); tft.setTextColor(TFT_WHITE);
    tft.setCursor(140, 10); tft.print(mode_name(dev_mode));
    tft.drawFastHLine(2, 22, 168, TFT_DARKGREY);
    for (uint8_t i = 0; i < MENU_N; ++i) {
        const MItem &it = MENU[i];
        const int y = 28 + i * 20;
        const bool sel = (i == ui_cur);
        if (sel) tft.fillRect(2, y - 2, 168, 18, 0x0768);
        tft.setTextFont(2);
        tft.setTextColor(sel ? TFT_BLACK : TFT_WHITE);
        tft.setCursor(6, y);
        tft.print(it.label);
        const String v = item_value_str(it);
        if (v.length()) {
            tft.setTextFont(1);
            tft.setTextColor(sel ? TFT_BLACK : 0xC618);
            tft.setCursor(166 - tft.textWidth(v, 1), y + 4);
            tft.print(v);
        }
    }
    const int hy = 28 + MENU_N * 20 + 4;
    tft.drawFastHLine(2, hy - 4, 168, TFT_DARKGREY);
    tft.setTextFont(1); tft.setTextColor(TFT_CYAN);
    tft.setCursor(6, hy); tft.print("SHORT:NEXT   LONG:SELECT");
    const MItem &selit = MENU[ui_cur];
    if (selit.type == MT_VAL) {
        tft.setTextColor(TFT_DARKGREY);
        tft.setCursor(6, hy + 12);
        tft.print("Range: " + String(selit.lo) + " .. " + String(selit.hi));
    }
}

/* ---------------- ویرایش مقدار ---------------- */
static void draw_edit() {
    tft.fillScreen(TFT_BLACK);
    const MItem &it = MENU[ui_edit];
    tft.setTextSize(2); tft.setTextColor(TFT_CYAN); tft.setCursor(4, 4); tft.print("SET");
    tft.setTextSize(1); tft.setTextColor(TFT_WHITE);
    tft.setCursor(48, 10); tft.print(it.label);
    tft.drawFastHLine(2, 22, 168, TFT_DARKGREY);

    const String v = item_value_str(it);
    const uint8_t fs = it.opts ? 3 : 4;            /* گزینه‌ای ۱۸px · عددی ۲۴px */
    tft.setTextSize(fs);
    tft.setTextColor(TFT_YELLOW);
    const int vw = (int)v.length() * 6 * fs;
    tft.setCursor(86 - vw / 2, 64);
    tft.print(v);

    const int span = (it.hi > it.lo) ? (it.hi - it.lo) : 1;
    const int val = it.ptr ? constrain(*it.ptr, it.lo, it.hi) : 0;
    tft.drawRect(6, 130, 160, 14, TFT_DARKGREY);
    tft.fillRect(8, 132, constrain(val * 156 / span, 0, 156), 10, TFT_GREEN);
    tft.setTextSize(1); tft.setTextColor(TFT_WHITE);
    tft.setCursor(6, 156); tft.print("min " + String(it.lo));
    tft.setCursor(126, 156); tft.print("max " + String(it.hi));
    tft.setTextColor(0x8410);
    tft.setCursor(6, 196); tft.print("SHORT: next value (wrap)");
    tft.setCursor(6, 212); tft.print("LONG: save and back");
    tft.setTextColor(TFT_CYAN);
    tft.setCursor(6, 250); tft.print("MENU > ");
    tft.setTextColor(TFT_WHITE); tft.print(it.label);
}

/* ---------------- انتخاب صفحه ---------------- */
static void draw_screen() {
    /* v17.4: a blanked panel costs nothing - skip every refresh */
    if (onboard_off) return;

    /* Menu / edit screens are painted with the native v17.2 UI; they only
     * fit the onboard 172x320 panel.  Anything else uses the banded HUD. */
    if (panel_id == PANEL_ST7789_172x320 && ui_state == UI_MENU) {
        if (ui_dirty || mv_ver != ui_last_ver) {
            ui_last_ver = mv_ver;
            ui_dirty = false;
            draw_menu();
        }
        return;
    }
    if (ui_state == UI_EDIT) {
        if (ui_dirty) { ui_dirty = false; draw_edit(); }
        return;
    }
    ui_dirty = false;

    /* The needle meter is drawn for the onboard 172x320 panel.  On an
     * external 1.8" / 240x240 panel the compact banded HUD takes over, so
     * the same firmware is readable on both.  Landscape is always banded
     * (the native UI is portrait only). */
    if (panel_id == PANEL_ST7789_172x320 && !landscape) {
        draw_main();                  /* صفحهٔ اصلی: هر ۲۵۰ms برای متر زنده */
    } else {
        draw_hud_banded();
    }
}

void setup() {
    Serial.begin(115200);
    Link.begin(921600, SERIAL_8N1, 17, 16);

    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, LOW);          /* no white flash while init runs */
    panel = profile(panel_id);
    tft.init();
    tft.setInvertMode(panel.invert);    /* ST7789 needs INVON, ILI9341 not */
    apply_orientation();                /* sets rotation + logical size + layout */

    /* v17.4 audio defaults: piezo buzzer at mid volume, like v17.3 */
    aud.output = fjaudio::OUT_PIEZO;
    aud.volume = 6;
    aud.muted  = false;
    fjaudio::init(aud);

    pinMode(9, INPUT_PULLUP);   /* دکمهٔ BOOT روی برد (GPIO9) — ورودی منوی LCD */

    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASS, 6, 0, 4);
    dns.start(53, "*", WiFi.softAPIP());

    server.on("/", handle_root);
    server.on("/manifest.webmanifest", handle_manifest);
    server.on("/api/state", handle_state);
    server.on("/api/curve", handle_curve);
    server.on("/api/points", handle_points);
    server.on("/api/cmd", handle_cmd);
    server.on("/api/settings", handle_settings);
    server.onNotFound(handle_not_found);
    server.begin();

    /* صفحهٔ بوت LCD: پرسش حالت کار (ورودی از اپ — کلید اضافه روی برد نیست) */
    tft.setTextSize(1);
    tft.setTextColor(TFT_CYAN);
    tft.setCursor(10, 84);
    tft.print("SELECT MODE IN PHONE APP:");
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(10, 100);
    tft.print("PI MODE / 3D SCAN / GEO SCANNER");
    tft.setCursor(10, 116);
    tft.print("http://192.168.4.1");
    tft.setTextSize(2);
    tft.setTextColor(TFT_GREEN);
    tft.setCursor(10, 140);
    tft.print("READY");
    delay(500);
    xTaskCreate(link_task, "fj_link", 4096, nullptr, 3, nullptr);
}

static void link_task(void *arg) {
    (void)arg;
    for (;;) {
        while (Link.available()) {
            decoder.push((uint8_t)Link.read(), on_frame, nullptr);
        }
        vTaskDelay(pdMS_TO_TICKS(1));
    }
}

void loop() {
    dns.processNextRequest();
    server.handleClient();
    fjaudio::service(millis());         /* v17.4: at most one cue per pass */
    poll_boot_button();
    if (millis() - last_draw_ms > 250) {
        last_draw_ms = millis();
        draw_screen();
    }
}
