/* =====================================================================
 * FelezJoo PI v17 — link protocol between STM32F411 and ESP32-C6
 * ---------------------------------------------------------------------
 * Transport: SLIP-like framing over 3.3 V UART (921600 8N1).
 *   frame  = C0  <escaped payload>  C0
 *   escape = DB DC for C0, DB DD for DB
 *   payload = [type:u8][seq:u8][len:u8][data:len][crc16:u16 LE]
 *   CRC16-CCITT (poly 0x1021, init 0xFFFF) covers type..data.
 *
 * All multi-byte fields in the payload are little-endian.  Payload
 * layouts are fixed so both MCUs (and the host tests) agree without
 * relying on struct padding.
 *
 * This file is plain C++17 — no Arduino headers — so it is also used by
 * the host test suite and by the browser-side simulator documentation.
 * ===================================================================== */
#ifndef FJ_PROTOCOL_H
#define FJ_PROTOCOL_H

#include <stdint.h>
#include <stddef.h>

namespace fjproto {

enum : uint8_t {
    DELIM = 0xC0,
    ESC   = 0xDB,
    ESC_DELIM = 0xDC,
    ESC_ESC   = 0xDD
};

/* Settings.reserved — v17.1/v17.2 extension bytes (absent = 0, i.e. legacy behaviour):
 *   reserved[0] bits: SETTINGS_FLAG_MULTI_FREQ | SETTINGS_FLAG_FREEZE_GB | SETTINGS_FLAG_GOLD_VOICE
 *   reserved[1] = tone (1..12, 0 = leave firmware default), reserved[2] = volume (0 = OFF, 1..10)
 *   reserved[3] = search_mode (0=custom, 1=coin, 2=treasure, 3=maxdepth, 4=cavity)
 *   reserved[4] = device mode (0=PI, 1=3D Scan, 2=GEO scanner) — v17.2 boot screen
 *   reserved[5] = bit0: LCD menu owns the STM32 KEY (forward presses as MSG_KEY) — v17.2
 *   reserved[6..8] must stay 0. */
static const uint8_t SETTINGS_FLAG_MULTI_FREQ = 1u << 0;  /* alternate long/short pulse */
static const uint8_t SETTINGS_FLAG_FREEZE_GB  = 1u << 1;  /* freeze NLMS ground balance */
static const uint8_t SETTINGS_FLAG_GOLD_VOICE = 1u << 2;  /* per-class audio signatures */

enum MsgType : uint8_t {
    MSG_TELEMETRY = 0x01,
    MSG_SETTINGS  = 0x02,
    MSG_SCANPOINT = 0x03,
    MSG_COMMAND   = 0x04,
    MSG_ACK       = 0x05,
    MSG_CURVE     = 0x06,
    MSG_PING      = 0x07,
    MSG_KEY       = 0x08    /* v17.2: STM32 forwards the onboard KEY to the LCD menu */
};

enum Command : uint8_t {
    CMD_PING          = 0x00,
    CMD_START_SCAN    = 0x01,
    CMD_STOP_SCAN     = 0x02,
    CMD_CALIBRATE     = 0x03,   /* arg1 = 0 soil, 1 air, 2 gold, 3 depth */
    CMD_SET_SENS      = 0x04,   /* arg1 = 1..20 */
    CMD_SET_TARGET    = 0x05,   /* arg1 = bit mask: 1 iron, 2 non-fe, 4 gold, 8 void */
    CMD_SET_FILTERS   = 0x06,   /* arg2 = filter mask (see fj_dsp.h) */
    CMD_SET_PULSE     = 0x07,   /* arg1 = pulse width us/2, arg2 = PPS */
    CMD_SET_GAIN      = 0x08,   /* arg1 = AFE gain index */
    CMD_SET_ANGLE_SRC = 0x09,   /* arg1 = 0 none, 1 potentiometer, 2 encoder, 3 compass */
    CMD_CLEAR_MAP     = 0x0A,
    CMD_REBOOT        = 0x0B,
    CMD_REQUEST_CURVE = 0x0C
};

enum Flags : uint8_t {
    FLAG_OVERLOAD  = 0x01,
    FLAG_LEARNING  = 0x02,
    FLAG_SCANNING  = 0x04,
    FLAG_BUMP      = 0x08,
    FLAG_LOWBAT    = 0x10,
    FLAG_NOISE     = 0x20,
    FLAG_CALIBRATE = 0x40
};

enum ClassId : uint8_t {
    CLS_NONE = 0,
    CLS_IRON = 1,
    CLS_NONFE = 2,
    CLS_GOLD = 3,
    CLS_VOID = 4,
    CLS_OVERLOAD = 5,
    CLS_UNKNOWN = 6,
    CLS_SOIL = 7
};

static const uint8_t TELEMETRY_LEN = 40;
static const uint8_t SETTINGS_LEN  = 24;
static const uint8_t POINT_LEN     = 22;
static const uint8_t COMMAND_LEN   = 8;
static const uint8_t ACK_LEN       = 4;
static const uint8_t CURVE_LEN     = 84;
static const uint8_t KEY_LEN       = 4;   /* [0]=press: 1 short / 2 long, [1..3]=0 */

/* ---- little-endian helpers (safe on ARM, x86 and AVR) -------------- */
void put_u16(uint8_t *p, uint16_t v);
void put_i16(uint8_t *p, int16_t v);
void put_u32(uint8_t *p, uint32_t v);
uint16_t get_u16(const uint8_t *p);
int16_t  get_i16(const uint8_t *p);
uint32_t get_u32(const uint8_t *p);

/* CRC16-CCITT, init 0xFFFF, poly 0x1021, no reflection. */
uint16_t crc16(const uint8_t *data, size_t len);

/* Encode one complete SLIP frame into out (needs at most 2*len+5 bytes).
 * Returns number of bytes written, or 0 if out is too small. */
size_t encode(uint8_t type, uint8_t seq, const uint8_t *data,
              uint8_t len, uint8_t *out, size_t out_cap);

/* Incremental decoder — feed one received byte at a time. */
class Decoder {
public:
    typedef void (*FrameHandler)(uint8_t type, uint8_t seq,
                                 const uint8_t *data, uint8_t len, void *ctx);

    Decoder();
    void reset();
    void push(uint8_t b, FrameHandler cb, void *ctx = nullptr);

private:
    uint8_t  buf_[256];
    uint16_t len_;
    uint8_t  escaped_;
    bool     in_frame_;
};

/* ---- payload builders --------------------------------------------- */
struct Telemetry {
    uint32_t t_ms;
    int32_t  strength;     /* Q4 units */
    int32_t  threshold;    /* Q4 units */
    int32_t  noise;        /* Q4 units, noise floor estimate */
    int32_t  baseline;     /* Q4 units, ground baseline */
    int16_t  id10;         /* conventional ID x10 (-1 = n/a) */
    int16_t  fe;           /* ferrous estimate (-1 = n/a) */
    int16_t  depth_cm;
    int16_t  battery_mv;
    int16_t  snr_x10;
    uint8_t  cls;
    uint8_t  flags;
    uint8_t  sens;
    uint8_t  speed;
    uint8_t  seq;
    uint8_t  confidence;         /* 0..100 target confidence (was reserved[0]) */
    uint8_t  reserved[4];
};
void pack(const Telemetry &t, uint8_t *out);
Telemetry unpack_telemetry(const uint8_t *p);

struct ScanPoint {
    int16_t  x_cm, y_cm, z_cm;   /* z is negative below the coil plane */
    int16_t  amplitude;          /* Q4 */
    int16_t  id10;
    int16_t  fe;
    uint16_t angle_deg10;
    uint8_t  cls;
    uint8_t  quality;            /* 0..100 */
    uint32_t t_ms;
    uint8_t  reserved[2];
};
void pack(const ScanPoint &p, uint8_t *out);
ScanPoint unpack_point(const uint8_t *p);

struct CommandPayload {
    uint8_t  cmd;
    uint8_t  arg1;
    int16_t  arg2;
    uint32_t token;
};
void pack(const CommandPayload &c, uint8_t *out);
CommandPayload unpack_command(const uint8_t *p);

/* MSG_KEY — a KEY press forwarded by the STM32 to drive the LCD menu. */
struct KeyEvent {
    uint8_t press;   /* 1 = short press, 2 = long press */
};
void pack_key(const KeyEvent &k, uint8_t *out);
KeyEvent unpack_key(const uint8_t *p);

struct Settings {
    uint8_t  sens;
    uint8_t  target_mask;
    uint8_t  ground;
    uint8_t  speed;
    uint8_t  iron_reject;
    uint8_t  pulse_width_us;
    uint16_t frequency_hz;
    uint8_t  integral_us;
    uint16_t filters;
    uint8_t  angle_source;
    uint8_t  coil_cm;
    uint8_t  scan_radius_cm;
    uint8_t  gain;
    uint8_t  reserved[9];
};
void pack(const Settings &s, uint8_t *out);
Settings unpack_settings(const uint8_t *p);

struct Curve {
    uint16_t samples[40];        /* raw ADC counts, one per ET bin */
    uint8_t  active;
    uint8_t  phase;
    uint8_t  reserved[2];
};
void pack(const Curve &c, uint8_t *out);
Curve unpack_curve(const uint8_t *p);

} /* namespace fjproto */

#endif /* FJ_PROTOCOL_H */
