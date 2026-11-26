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

/* -------------------------------------------------------------------- */
static void on_frame(uint8_t type, uint8_t, const uint8_t *data, uint8_t len, void *) {
    if (type == MSG_TELEMETRY && len == TELEMETRY_LEN) {
        tel = unpack_telemetry(data);
        last_tel_ms = millis();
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
    for (int i = 0; i < s.length(); ++i) {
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
    if (cmd == CMD_CLEAR_MAP) { points_count = 0; points_head = 0; point_seq = 0; }
    server.send(200, "application/json", "{\"ok\":true}");
}

static void handle_settings() {
    Settings s{};
    s.sens = (uint8_t)(server.hasArg("sens") ? server.arg("sens").toInt() : 10);
    s.target_mask = (uint8_t)(server.hasArg("mask") ? server.arg("mask").toInt() : 0x0F);
    s.ground = (uint8_t)(server.hasArg("ground") ? server.arg("ground").toInt() : 5);
    s.speed = (uint8_t)(server.hasArg("speed") ? server.arg("speed").toInt() : 5);
    s.filters = (uint16_t)(server.hasArg("filters") ? server.arg("filters").toInt() : 0x1F3);
    s.iron_reject = (uint8_t)(server.hasArg("iron") ? server.arg("iron").toInt() : 14);
    s.pulse_width_us = (uint8_t)(server.hasArg("pulse") ? server.arg("pulse").toInt() : 150);
    s.frequency_hz = (uint16_t)(server.hasArg("pps") ? server.arg("pps").toInt() : 200);
    s.integral_us = (uint8_t)(server.hasArg("integ") ? server.arg("integ").toInt() : 44);
    s.coil_cm = (uint8_t)(server.hasArg("coil") ? server.arg("coil").toInt() : 24);
    /* v17.1 extended bytes (all optional; old app sends none -> legacy behaviour) */
    s.reserved[0] = (uint8_t)(server.hasArg("flags") ? server.arg("flags").toInt() : 0);
    s.reserved[1] = (uint8_t)(server.hasArg("tone")  ? server.arg("tone").toInt()  : 0);
    s.reserved[2] = (uint8_t)(server.hasArg("vol")   ? server.arg("vol").toInt()   : 0);
    s.reserved[3] = (uint8_t)(server.hasArg("smode") ? server.arg("smode").toInt() : 0);
    s.reserved[4] = (uint8_t)(server.hasArg("mode")  ? server.arg("mode").toInt()  : 0); /* v17.2: PI/3D/GEO */
    dev_mode = s.reserved[4];
    uint8_t p[SETTINGS_LEN];
    pack(s, p);
    link_send(MSG_SETTINGS, p, SETTINGS_LEN);
    server.send(200, "application/json", "{\"ok\":true}");
}

static void handle_not_found() {
    /* Android captive-portal probe hits an arbitrary host: always answer
     * with the web app so the "sign in to network" popup opens it. */
    handle_root();
}

/* -------------------------------------------------------------------- */
static int py_prev(int set = -999);

static void draw_screen() {
    const bool live = (millis() - last_tel_ms) < 1500;
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_CYAN);
    tft.setTextSize(2);
    tft.setCursor(6, 6);
    tft.print("FELEZJOO");
    tft.setTextSize(1);
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(120, 12);
    tft.print("v17.0");

    tft.drawLine(4, 30, 168, 30, TFT_DARKGREY);

    tft.setTextColor(TFT_WHITE);
    tft.setCursor(6, 40);
    tft.print("SIGNAL");
    const int bar = live ? (int)(tel.strength / 8) : 0;
    tft.drawRect(6, 54, 160, 12, TFT_DARKGREY);
    tft.fillRect(8, 56, constrain(bar, 0, 156), 8,
                 tel.strength > tel.threshold ? TFT_GREEN : TFT_BLUE);

    tft.setCursor(6, 78);
    tft.print("ID ");
    tft.print(live && tel.id10 >= 0 ? String(tel.id10 / 10.0, 1) : "--");
    tft.setCursor(90, 78);
    tft.print("FE ");
    tft.print(live && tel.fe >= 0 ? String(tel.fe) : "--");

    static const char *names[] = {"--", "IRON", "NON-FE", "GOLD", "VOID", "OVL", "UNK"};
    tft.setCursor(6, 96);
    tft.setTextColor(live && tel.cls == 3 ? TFT_YELLOW : TFT_WHITE);
    tft.print("TARGET: ");
    tft.print(names[live && tel.cls < 7 ? tel.cls : 0]);

    tft.setTextColor(TFT_WHITE);
    tft.setCursor(6, 114);
    tft.print("DEPTH ");
    tft.print(live && tel.depth_cm > 0 ? String(tel.depth_cm) + " cm" : "--");
    tft.setCursor(100, 114);
    tft.print(String(tel.battery_mv / 1000.0, 1) + " V");

    tft.drawLine(4, 134, 168, 134, TFT_DARKGREY);
    tft.setCursor(6, 144);
    tft.setTextColor(TFT_CYAN);
    tft.print("WIFI AP  FLEZJOO-17");
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(6, 160);
    tft.print("PHONE  192.168.4.1");
    tft.setCursor(6, 176);
    tft.print("POINTS ");
    tft.print(String(points_count));
    tft.setCursor(6, 196);
    tft.setTextColor(live ? TFT_GREEN : TFT_RED);
    tft.print(live ? "LINK OK" : "LINK LOST");
    /* v17.2: حالت کار انتخاب‌شده در صفحهٔ بوت اپ */
    tft.setCursor(104, 196);
    tft.setTextColor(TFT_YELLOW);
    tft.print(mode_name(dev_mode));
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(6, 216);
    tft.print("SENS ");
    tft.print(String(tel.sens));
    tft.setCursor(60, 216);
    tft.print("NOISE ");
    tft.print(String(tel.noise));
    tft.setCursor(112, 216);
    tft.print(live ? String(tel.confidence) + "%" : "--");

    /* Mini decay curve */
    tft.drawLine(4, 270, 168, 270, TFT_DARKGREY);
    if (millis() - last_curve_ms < 3000) {
        int px = 4;
        for (int i = 0; i < 40; ++i) {
            const int y = 300 - constrain((int)curve.samples[i] / 24, 0, 50);
            const int nx = 4 + i * 4;
            if (i) tft.drawLine(px, py_prev(), nx, y, TFT_YELLOW);
            px = nx;
            py_prev(y);
        }
    }
}

static int s_prev_y = 300;
static int py_prev(int set = -999) {
    if (set != -999) { s_prev_y = set; }
    return s_prev_y;
}

void setup() {
    Serial.begin(115200);
    Link.begin(921600, SERIAL_8N1, 17, 16);

    tft.init();
    tft.setRotation(1);
    tft.fillScreen(TFT_BLACK);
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
    if (millis() - last_draw_ms > 250) {
        last_draw_ms = millis();
        draw_screen();
    }
}
