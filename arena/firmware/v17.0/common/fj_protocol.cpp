#include "fj_protocol.h"

#include <string.h>

namespace fjproto {

void put_u16(uint8_t *p, uint16_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
void put_i16(uint8_t *p, int16_t v)  { put_u16(p, (uint16_t)v); }
void put_u32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24);
}
uint16_t get_u16(const uint8_t *p) { return (uint16_t)(p[0] | ((uint16_t)p[1] << 8)); }
int16_t  get_i16(const uint8_t *p) { return (int16_t)get_u16(p); }
uint32_t get_u32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

uint16_t crc16(const uint8_t *data, size_t len) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; ++i) {
        crc ^= (uint16_t)data[i] << 8;
        for (int b = 0; b < 8; ++b)
            crc = (crc & 0x8000) ? (uint16_t)((crc << 1) ^ 0x1021) : (uint16_t)(crc << 1);
    }
    return crc;
}

size_t encode(uint8_t type, uint8_t seq, const uint8_t *data,
              uint8_t len, uint8_t *out, size_t out_cap) {
    uint8_t plain[259];
    if (len > 250) return 0;
    size_t n = 0;
    plain[n++] = type;
    plain[n++] = seq;
    plain[n++] = len;
    if (len && data) { memcpy(plain + n, data, len); n += len; }
    uint16_t crc = crc16(plain, n);
    plain[n++] = (uint8_t)(crc & 0xFF);
    plain[n++] = (uint8_t)(crc >> 8);

    size_t w = 0;
    if (out_cap < n + 4) return 0;         /* worst case: every byte escaped */
    out[w++] = DELIM;
    for (size_t i = 0; i < n; ++i) {
        uint8_t b = plain[i];
        if (b == DELIM || b == ESC) {
            if (w + 2 >= out_cap) return 0;
            out[w++] = ESC;
            out[w++] = (b == DELIM) ? ESC_DELIM : ESC_ESC;
        } else {
            out[w++] = b;
        }
    }
    out[w++] = DELIM;
    return w;
}

Decoder::Decoder() { reset(); }

void Decoder::reset() {
    len_ = 0;
    escaped_ = 0;
    in_frame_ = false;
}

void Decoder::push(uint8_t b, FrameHandler cb, void *ctx) {
    if (b == DELIM) {
        if (in_frame_ && len_ >= 5) {
            const uint8_t type = buf_[0];
            const uint8_t seq  = buf_[1];
            const uint8_t len  = buf_[2];
            if (len <= 250 && len_ == (uint16_t)len + 5u) {
                uint16_t got = (uint16_t)buf_[len + 3] | ((uint16_t)buf_[len + 4] << 8);
                if (crc16(buf_, (size_t)len + 3) == got && cb)
                    cb(type, seq, buf_ + 3, len, ctx);
            }
        }
        reset();
        in_frame_ = true;
        return;
    }
    if (!in_frame_) return;

    if (escaped_) {
        if (b == ESC_DELIM) b = DELIM;
        else if (b == ESC_ESC) b = ESC;
        else { reset(); in_frame_ = true; return; } /* invalid escape: drop frame */
        escaped_ = 0;
    } else if (b == ESC) {
        escaped_ = 1;
        return;
    }
    if (len_ < sizeof(buf_)) buf_[len_++] = b;
    else { reset(); in_frame_ = true; }
}

void pack(const Telemetry &t, uint8_t *p) {
    put_u32(p, t.t_ms); p += 4;
    /* Q4 int32 values travel as two little-endian 16-bit halves. */
    put_i16(p, (int16_t)t.strength);  put_i16(p + 2, (int16_t)(t.strength >> 16));  p += 4;
    put_i16(p, (int16_t)t.threshold); put_i16(p + 2, (int16_t)(t.threshold >> 16)); p += 4;
    put_i16(p, (int16_t)t.noise);     put_i16(p + 2, (int16_t)(t.noise >> 16));     p += 4;
    put_i16(p, (int16_t)t.baseline);  put_i16(p + 2, (int16_t)(t.baseline >> 16));  p += 4;
    put_i16(p, t.id10); p += 2;
    put_i16(p, t.fe); p += 2;
    put_i16(p, t.depth_cm); p += 2;
    put_i16(p, t.battery_mv); p += 2;
    put_i16(p, t.snr_x10); p += 2;
    *p++ = t.cls; *p++ = t.flags; *p++ = t.sens; *p++ = t.speed; *p++ = t.seq;
    *p++ = t.confidence;
    memset(p, 0, 4);
}

/* Helper to rebuild a 32-bit Q4 value from its two 16-bit halves. */
static int32_t i32_from_le(const uint8_t *p) {
    return (int32_t)(((uint32_t)get_u16(p + 2) << 16) | get_u16(p));
}

Telemetry unpack_telemetry(const uint8_t *p) {
    Telemetry t;
    memset(&t, 0, sizeof(t));
    t.t_ms = get_u32(p); p += 4;
    t.strength = i32_from_le(p); p += 4;
    t.threshold = i32_from_le(p); p += 4;
    t.noise = i32_from_le(p); p += 4;
    t.baseline = i32_from_le(p); p += 4;
    t.id10 = get_i16(p); p += 2;
    t.fe = get_i16(p); p += 2;
    t.depth_cm = get_i16(p); p += 2;
    t.battery_mv = get_i16(p); p += 2;
    t.snr_x10 = get_i16(p); p += 2;
    t.cls = *p++; t.flags = *p++; t.sens = *p++; t.speed = *p++; t.seq = *p++;
    t.confidence = *p++;
    /* 4 trailing reserved bytes are ignored for forward compatibility. */
    return t;
}

void pack(const ScanPoint &p, uint8_t *o) {
    put_i16(o, p.x_cm); o += 2;
    put_i16(o, p.y_cm); o += 2;
    put_i16(o, p.z_cm); o += 2;
    put_i16(o, p.amplitude); o += 2;
    put_i16(o, p.id10); o += 2;
    put_i16(o, p.fe); o += 2;
    put_u16(o, p.angle_deg10); o += 2;
    *o++ = p.cls; *o++ = p.quality;
    put_u32(o, p.t_ms); o += 4;
    *o++ = p.reserved[0]; *o++ = p.reserved[1];
}

ScanPoint unpack_point(const uint8_t *p) {
    ScanPoint s;
    memset(&s, 0, sizeof(s));
    s.x_cm = get_i16(p); p += 2;
    s.y_cm = get_i16(p); p += 2;
    s.z_cm = get_i16(p); p += 2;
    s.amplitude = get_i16(p); p += 2;
    s.id10 = get_i16(p); p += 2;
    s.fe = get_i16(p); p += 2;
    s.angle_deg10 = get_u16(p); p += 2;
    s.cls = *p++; s.quality = *p++;
    s.t_ms = get_u32(p); p += 4;
    s.reserved[0] = *p++; s.reserved[1] = *p;
    return s;
}

void pack(const CommandPayload &c, uint8_t *p) {
    *p++ = c.cmd; *p++ = c.arg1;
    put_i16(p, c.arg2); p += 2;
    put_u32(p, c.token);
}

CommandPayload unpack_command(const uint8_t *p) {
    CommandPayload c;
    c.cmd = *p++;
    c.arg1 = *p++;
    c.arg2 = get_i16(p); p += 2;
    c.token = get_u32(p);
    return c;
}

void pack_key(const KeyEvent &k, uint8_t *p) {
    *p++ = k.press; *p++ = 0; *p++ = 0; *p++ = 0;
}

KeyEvent unpack_key(const uint8_t *p) {
    KeyEvent k;
    k.press = p[0];
    return k;
}

void pack(const Settings &s, uint8_t *p) {
    *p++ = s.sens; *p++ = s.target_mask; *p++ = s.ground; *p++ = s.speed;
    *p++ = s.iron_reject; *p++ = s.pulse_width_us;
    put_u16(p, s.frequency_hz); p += 2;
    *p++ = s.integral_us;
    put_u16(p, s.filters); p += 2;
    *p++ = s.angle_source; *p++ = s.coil_cm; *p++ = s.scan_radius_cm; *p++ = s.gain;
    memcpy(p, s.reserved, 9);
}

Settings unpack_settings(const uint8_t *p) {
    Settings s;
    memset(&s, 0, sizeof(s));
    s.sens = *p++; s.target_mask = *p++; s.ground = *p++; s.speed = *p++;
    s.iron_reject = *p++; s.pulse_width_us = *p++;
    s.frequency_hz = get_u16(p); p += 2;
    s.integral_us = *p++;
    s.filters = get_u16(p); p += 2;
    s.angle_source = *p++; s.coil_cm = *p++; s.scan_radius_cm = *p++; s.gain = *p++;
    memcpy(s.reserved, p, 9);
    return s;
}

void pack(const Curve &c, uint8_t *p) {
    for (int i = 0; i < 40; ++i) { put_u16(p, c.samples[i]); p += 2; }
    *p++ = c.active; *p++ = c.phase; *p++ = 0; *p++ = 0;
}

Curve unpack_curve(const uint8_t *p) {
    Curve c;
    for (int i = 0; i < 40; ++i) { c.samples[i] = get_u16(p); p += 2; }
    c.active = *p++; c.phase = *p++; p += 2;
    return c;
}

} /* namespace fjproto */
