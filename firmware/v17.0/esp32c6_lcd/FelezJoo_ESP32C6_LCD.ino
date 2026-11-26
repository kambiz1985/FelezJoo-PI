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
#define USER_SETUP_LOADED 1
#define ST7789_DRIVER
#define TFT_WIDTH  172
#define TFT_HEIGHT 320
#define TFT_MOSI   6
#define TFT_SCLK   7
#define TFT_CS    14
#define TFT_DC    15
#define TFT_RST   21
#define TFT_BL    22
#define TFT_BACKLIGHT_ON HIGH
#define LOAD_GLCD
#define SPI_FREQUENCY 27000000

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <HardwareSerial.h>
#include <TFT_eSPI.h>
#include "../common/fj_protocol.h"
#include "web_app.h"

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
    s += "},\"scan\":" + String(points_count);
    s += ",\"curveAge\":" + String(millis() - last_curve_ms);
    s += ",\"rssi\":" + String(WiFi.RSSI());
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

static void handle_settings() {
    /* آپدیت جزئی روی `cur`؛ فیلدهای غایب دست‌نخورده می‌مانند */
    if (server.hasArg("sens"))   cur.sens = (uint8_t)server.arg("sens").toInt();
    if (server.hasArg("mask"))   cur.target_mask = (uint8_t)server.arg("mask").toInt();
    if (server.hasArg("ground")) cur.ground = (uint8_t)server.arg("ground").toInt();
    if (server.hasArg("speed"))  cur.speed = (uint8_t)server.arg("speed").toInt();
    if (server.hasArg("filters"))cur.filters = (uint16_t)server.arg("filters").toInt();
    if (server.hasArg("iron"))   cur.iron_reject = (uint8_t)server.arg("iron").toInt();
    if (server.hasArg("pulse"))  cur.pulse_width_us = (uint8_t)server.arg("pulse").toInt();
    if (server.hasArg("pps"))    cur.frequency_hz = (uint16_t)server.arg("pps").toInt();
    if (server.hasArg("integ"))  cur.integral_us = (uint8_t)server.arg("integ").toInt();
    if (server.hasArg("coil"))   cur.coil_cm = (uint8_t)server.arg("coil").toInt();
    /* v17.1/v17.2 بایت‌های توسعه (اختیاری؛ اپ قدیمی هیچ‌کدام را نمی‌فرستد) */
    if (server.hasArg("flags")) cur.reserved[0] = (uint8_t)server.arg("flags").toInt();
    if (server.hasArg("tone"))  cur.reserved[1] = (uint8_t)server.arg("tone").toInt();
    if (server.hasArg("vol"))   cur.reserved[2] = (uint8_t)server.arg("vol").toInt();
    if (server.hasArg("smode")) cur.reserved[3] = (uint8_t)server.arg("smode").toInt();
    if (server.hasArg("mode"))  cur.reserved[4] = (uint8_t)server.arg("mode").toInt();
    cur.reserved[5] |= 0x01;                   /* LCD menu owns KEY وقتی ما زنده‌ایم */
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
    if (ui_state == UI_MENU) {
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
    draw_main();                      /* صفحهٔ اصلی: هر ۲۵۰ms برای متر زنده */
}

void setup() {
    Serial.begin(115200);
    Link.begin(921600, SERIAL_8N1, 17, 16);

    tft.init();
    tft.setRotation(0);        /* پنل بومی 172×320 عمودی — چیدمان UI بر این اساس است */
    tft.fillScreen(TFT_BLACK);
    pinMode(9, INPUT_PULLUP);   /* دکمهٔ BOOT روی برد (GPIO9) — ورودی منوی LCD */
    digitalWrite(TFT_BL, HIGH);
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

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
}

void loop() {
    dns.processNextRequest();
    server.handleClient();
    while (Link.available()) decoder.push((uint8_t)Link.read(), on_frame, nullptr);
    poll_boot_button();
    if (millis() - last_draw_ms > 250) {
        last_draw_ms = millis();
        draw_screen();
    }
}
