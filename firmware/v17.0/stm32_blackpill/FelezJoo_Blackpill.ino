/* =====================================================================
 * FelezJoo PI v17.1 — STM32F411 "BlackPill" pulse-induction engine
 * ---------------------------------------------------------------------
 * Replaces the ATmega328P @ 20 MHz in firmware/v16.19.
 *
 * v17.1 fixes (see docs/FelezJoo_v17.1_Bugfix_FA.md):
 *   - angle_raw is refreshed inside the frame loop, so a scan point is
 *     never built from an angle up to 10 frames (50 ms) stale.
 *   - CMD_SET_PULSE with arg2 = 0 now falls back to 200 PPS instead of
 *     programming an infinite period (device went completely silent).
 *   - audio frequency is clamped (snr could push it out of uint16).
 *   - default filter set uses the new v17.1 bits
 *     (F_AUTOSENS | F_AUTO_NOTCH), and scan snapshots read the aux
 *     channels with IRQs briefly disabled to avoid a torn update.
 *
 * What changed in hardware terms (unchanged from v17.0):
 *   - TIM3 1 MHz hardware PWM on PA6 drives the IRF840 through a TC442x
 *     gate driver (the AVR used a bare PB2 output and 1.6 us ADC clock).
 *   - TIM3 TRGO triggers ADC1 at exactly 1 MSPS; four gated windows and
 *     one equivalent-time decay bin are captured in the ADC ISR.
 *   - USART2 at 921600 baud links to the ESP32-C6 display module.
 *   - PA0 stays free for the onboard KEY; analog inputs are PA1/PA4/PA5.
 *
 * The portable DSP/protocol core is in ../common and is unit-tested on
 * the host (firmware/v17.0/tests/test_v17.cpp).
 * ===================================================================== */
#include "board.h"
#include "../common/fj_protocol.h"
#include "../common/fj_dsp.h"

using namespace fjproto;
using namespace fjdsp;

static PulseDSP   dsp;
static Config     cfg;
static Decoder    decoder;
static uint8_t    seq_tx = 0;
static uint32_t   last_telemetry_ms = 0;
static uint32_t   last_curve_ms = 0;
static uint32_t   last_aux_ms = 0;
static uint16_t   battery_mv = 0;
static uint16_t   angle_raw = 0;
static bool       scanning = false;
static uint32_t   key_down_ms = 0;
static uint8_t    pulse_bin = 0;
static uint8_t    gold_voice = 0;
static uint32_t   last_mf_ms = 0;
static bool       mf_long = true;
static Detection  last_det;

static uint8_t wire[320];

static void send(uint8_t type, const uint8_t *payload, uint8_t len) {
    const size_t n = encode(type, seq_tx++, payload, len, wire, sizeof(wire));
    if (n) Link.write(wire, n);
}

static void send_ack(uint8_t cmd, uint8_t ok) {
    uint8_t p[ACK_LEN] = {cmd, ok, seq_tx, 0};
    send(MSG_ACK, p, ACK_LEN);
}

static void on_frame(uint8_t type, uint8_t, const uint8_t *data, uint8_t len, void *) {
    if (type == MSG_COMMAND && len == COMMAND_LEN) {
        const CommandPayload c = unpack_command(data);
        uint8_t ok = 1;
        switch (c.cmd) {
            case CMD_PING: break;
            case CMD_START_SCAN:
                scanning = true;
                dsp.reset();
                break;
            case CMD_STOP_SCAN:
                scanning = false;
                break;
            case CMD_CLEAR_MAP:
                scanning = false;
                break;
            case CMD_SET_SENS:
                cfg.sens = (float)(c.arg1 < 1 ? 1 : (c.arg1 > 20 ? 20 : c.arg1));
                break;
            case CMD_SET_TARGET:
                cfg.target_mask = c.arg1;
                break;
            case CMD_SET_FILTERS:
                cfg.filters = (uint16_t)c.arg2;
                break;
            case CMD_SET_PULSE: {
                /* v17.1: arg2 = 0 (unset by simple apps) used to program
                 * pps = 0 -> ARR = huge -> no frames at all. */
                uint16_t pps = c.arg2;
                if (pps < 20) pps = 200;
                if (pps > 1000) pps = 1000;
                cfg.pulse_width_us = (uint8_t)(c.arg1 * 2);
                cfg.pps = pps;
                fj_tx_apply(cfg.pps, cfg.pulse_width_us);
                break;
            }
            case CMD_SET_GAIN:
                /* AFE gain is selected with two GPIOs on the v17 PCB;
                 * the table lives in hw.cpp on boards that implement it. */
                break;
            case CMD_SET_ANGLE_SRC:
                break;
            case CMD_CALIBRATE:
                dsp.reset();
                break;
            case CMD_REQUEST_CURVE: {
                Curve curve{};
                dsp.curve_snapshot(curve.samples);
                curve.active = dsp.curve_ready();
                curve.phase = pulse_bin;
                uint8_t p[CURVE_LEN];
                pack(curve, p);
                send(MSG_CURVE, p, CURVE_LEN);
                break;
            }
            case CMD_REBOOT:
                NVIC_SystemReset();
                break;
            default:
                ok = 0;
                break;
        }
        send_ack(c.cmd, ok);
    } else if (type == MSG_SETTINGS && len == SETTINGS_LEN) {
        const Settings s = unpack_settings(data);
        cfg.sens = s.sens;
        cfg.target_mask = s.target_mask;
        cfg.ground_level = s.ground;
        cfg.filters = s.filters;
        cfg.iron_reject = s.iron_reject;
        cfg.pps = s.frequency_hz ? s.frequency_hz : 200;   /* v17.1: never 0 */
        if (cfg.pps < 20) cfg.pps = 200;
        if (cfg.pps > 1000) cfg.pps = 1000;
        cfg.pulse_width_us = s.pulse_width_us;
        cfg.integration_us = s.integral_us;
        cfg.coil_radius_cm = s.coil_cm ? s.coil_cm : 12;
        cfg.multi_freq  = (s.reserved[0] & SETTINGS_FLAG_MULTI_FREQ) ? 1 : 0;
        cfg.tracking    = (s.reserved[0] & SETTINGS_FLAG_FREEZE_GB) ? 0 : 1;
        cfg.search_mode = s.reserved[3];
        cfg.tone        = s.reserved[1] ? s.reserved[1] : 5;
        cfg.volume      = s.reserved[2];
        cfg.mode        = s.reserved[4];   /* v17.2: 0=PI 1=3D 2=GEO */
        cfg.lcd_menu    = (s.reserved[5] & 0x01);  /* v17.2: LCD menu owns KEY */
        gold_voice      = (s.reserved[0] & SETTINGS_FLAG_GOLD_VOICE) ? 1 : 0;
        fj_tx_apply(cfg.pps, cfg.pulse_width_us);
        fj_set_integral_us(cfg.integration_us);
    }
}

void setup() {
    fj_hw_init(cfg.pps, cfg.pulse_width_us, cfg.integration_us);
    pinMode(FJ_PIN_KEY, INPUT_PULLUP);
    delay(50);
    uint8_t p[COMMAND_LEN];
    pack(CommandPayload{CMD_PING, 0, 0, 0}, p);
    send(MSG_COMMAND, p, COMMAND_LEN);
}

void loop() {
    while (Link.available()) decoder.push((uint8_t)Link.read(), on_frame, nullptr);

    FjFrame f;
    while (fj_take_frame(f)) {
        /* v17.1: read the aux channels per frame so the scan angle is
         * always current (v17.0 used an angle up to 10 frames old). */
        uint16_t bat_now = 0, ang_now = 0;
        fj_read_aux(bat_now, ang_now);
        battery_mv = bat_now;
        angle_raw = ang_now;

        PulseFrame pf{};
        for (int i = 0; i < 4; ++i) { pf.sum[i] = f.sum[i]; pf.n[i] = f.n[i]; }
        pf.sat = f.sat;
        pf.angle_raw = angle_raw;
        pf.t_ms = f.t_ms;
        last_det = dsp.process(pf, cfg);

        /* Equivalent-time curve: one phase per pulse. */
        dsp.adc_sample(f.curve_adc, f.curve_bin);
        pulse_bin = f.curve_bin;
        dsp.pulse_done();

        if (scanning) {
            /* A scan point is generated only for a confident detection. */
            if (last_det.cls != 0 && last_det.quality >= 25) {
                ScanPoint sp{};
                const float angle = (float)angle_raw * 360.0f / 4096.0f;
                const float radius = cfg.coil_radius_cm;
                sp.x_cm = (int16_t)(radius * cosf(angle * 0.0174532925f));
                sp.y_cm = (int16_t)(radius * sinf(angle * 0.0174532925f));
                sp.z_cm = (int16_t)(-last_det.depth_cm);
                sp.amplitude = (int16_t)last_det.strength;
                sp.id10 = last_det.id10;
                sp.fe = last_det.fe;
                sp.angle_deg10 = (uint16_t)(angle * 10.0f);
                sp.cls = last_det.cls;
                sp.quality = last_det.quality;
                sp.t_ms = f.t_ms;
                uint8_t p[POINT_LEN];
                pack(sp, p);
                send(MSG_SCANPOINT, p, POINT_LEN);
            }
        }
    }

    /* Slow paths: audio, key. */
    if (millis() - last_aux_ms > 50) {
        last_aux_ms = millis();
        /* Multi Freq: alternate long/short pulse once per second */
        if (cfg.multi_freq && millis() - last_mf_ms >= 1000) {
            last_mf_ms = millis();
            mf_long = !mf_long;
            const uint16_t pw = mf_long ? cfg.pulse_width_us
                : (uint16_t)((cfg.pulse_width_us > 90) ? (cfg.pulse_width_us * 2 / 3) : 60);
            fj_tx_apply(cfg.pps, pw);
        }
        const bool lowbat = battery_mv > 3000 && battery_mv < 10500;
        const bool audible = (cfg.volume != 0);
        const uint8_t vol = (uint8_t)(cfg.volume > 10 ? 20 : cfg.volume * 2);
        const uint16_t base_hz = (uint16_t)(300 + (cfg.tone ? cfg.tone : 5) * 80);
        if (lowbat && audible && (millis() % 1000) < 100) fj_audio(880, 5);
        else if (!lowbat && audible && gold_voice && last_det.cls == CLS_GOLD &&
                 last_det.strength > last_det.threshold)
            fj_audio(((millis() / 120) % 2) ? 1568 : 2093, vol);   /* دو صدای متمایز برای طلا */
        else if (!lowbat && audible && last_det.strength > last_det.threshold) {
            /* v17.1: clamp snr so the pitch stays inside uint16 range. */
            float snr = last_det.snr;
            if (snr < 0) snr = 0;
            if (snr > 64) snr = 64;
            fj_audio(base_hz + (uint16_t)(snr * 3), vol > 12 ? 12 : vol);
        }
        else fj_audio(0, 0);

        const bool key = (digitalRead(FJ_PIN_KEY) == LOW);
        if (key && !key_down_ms) key_down_ms = millis();
        if (!key && key_down_ms) {
            const uint32_t held = millis() - key_down_ms;
            key_down_ms = 0;
            if (cfg.lcd_menu) {
                /* v17.2: منوی LCD مالک کلید است — رویداد را فقط forward می‌کنیم */
                uint8_t kp[KEY_LEN];
                pack_key(KeyEvent{(uint8_t)(held > 600 ? 2 : 1)}, kp);
                send(MSG_KEY, kp, KEY_LEN);
            } else if (held > 1200) {
                dsp.reset();
                send_ack(CMD_CALIBRATE, 1);
            } else {
                scanning = !scanning;
                send_ack(scanning ? CMD_START_SCAN : CMD_STOP_SCAN, 1);
            }
        }
        digitalWrite(PC13, scanning ? LOW : HIGH);   /* LED on while scanning */
    }

    if (millis() - last_telemetry_ms > 50) {
        last_telemetry_ms = millis();
        Telemetry t{};
        t.t_ms = millis();
        t.strength = (int32_t)last_det.strength;
        t.threshold = (int32_t)last_det.threshold;
        t.noise = (int32_t)last_det.noise;
        t.baseline = (int32_t)last_det.baseline;
        t.id10 = last_det.id10;
        t.fe = last_det.fe;
        t.depth_cm = last_det.depth_cm;
        t.battery_mv = (int16_t)battery_mv;
        t.snr_x10 = (int16_t)(last_det.snr * 10);
        t.cls = last_det.cls;
        t.flags = last_det.flags | (scanning ? FLAG_SCANNING : 0) |
                  (battery_mv < 10500 ? FLAG_LOWBAT : 0);
        t.sens = (uint8_t)cfg.sens;
        t.speed = cfg.ground_level;
        t.confidence = last_det.quality;
        uint8_t p[TELEMETRY_LEN];
        pack(t, p);
        send(MSG_TELEMETRY, p, TELEMETRY_LEN);
    }

    if (millis() - last_curve_ms > 200) {
        last_curve_ms = millis();
        Curve curve{};
        dsp.curve_snapshot(curve.samples);
        curve.active = dsp.curve_ready();
        curve.phase = pulse_bin;
        uint8_t p[CURVE_LEN];
        pack(curve, p);
        send(MSG_CURVE, p, CURVE_LEN);
    }
}
