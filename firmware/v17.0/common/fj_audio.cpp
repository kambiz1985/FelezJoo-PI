/* =====================================================================
 * FelezJoo PI v17.4 — audio cue queue (platform independent part)
 * ===================================================================== */
#include "fj_audio.h"

#ifdef FJAUDIO_HOST_TEST
/* The host tests need to see what the platform layer was asked to do, and
 * they must not touch real hardware.  The Makefile defines this macro for
 * the whole test build; the ESP32 build never does, so it links the real
 * hardware layer in fj_audio_esp32.cpp instead. */
namespace fjaudio_test {
int tones = 0, hz = 0, vol = -1;
} /* namespace fjaudio_test */

namespace fjaudio {
void platform_init() { fjaudio_test::tones = 0; fjaudio_test::vol = -1; }
void platform_tone(uint16_t hz) {
    if (hz == 0) return;                 /* tone(0) is "stop", not a beep */
    ++fjaudio_test::tones;
    fjaudio_test::hz = hz;
}
void platform_volume(uint8_t v) { fjaudio_test::vol = v; }
bool platform_ble_ready() { return false; }
} /* namespace fjaudio */

int  fjaudio_test_tones() { return fjaudio_test::tones; }
int  fjaudio_test_hz()    { return fjaudio_test::hz; }
int  fjaudio_test_vol()   { return fjaudio_test::vol; }
void fjaudio_test_reset() { fjaudio_test::tones = 0; }

#endif

namespace fjaudio {

namespace {
const uint8_t  Q_CAP = QUEUE_LEN;
Cue            g_q[Q_CAP];
uint8_t        g_head = 0, g_tail = 0, g_len = 0;
Settings       g_s{};
uint8_t        g_last = 0xFF;
uint32_t       g_dropped = 0;
uint32_t       g_last_play_ms = 0;
bool           g_playing = false;
uint32_t       g_stop_at = 0;
} /* namespace */

void init(const Settings &s) {
    g_s = s;
    if (g_s.volume > 10) g_s.volume = 10;
    g_head = g_tail = g_len = 0;
    g_last = 0xFF;
    g_dropped = 0;
    g_playing = false;
    platform_init();
    platform_volume(g_s.muted ? 0 : g_s.volume);
}

void configure(const Settings &s) {
    g_s = s;
    if (g_s.volume > 10) g_s.volume = 10;
    if (g_s.output == OUT_OFF || g_s.muted) platform_tone(0);
    platform_volume(g_s.muted ? 0 : g_s.volume);
}

const Settings &settings() { return g_s; }

bool push(Cue c) {
    if (c >= CUE_COUNT) return false;
    if (g_s.output == OUT_OFF || g_s.muted) return false;
    /* De-duplicate: a cue that is already waiting is not queued twice.
     * Without this, a target that stays over the threshold for a second
     * fills the whole queue and the buzzer machine-guns after the swing
     * has moved on - useless and confusing in the field. */
    for (uint8_t i = 0; i < g_len; ++i) {
        const uint8_t at = (uint8_t)((g_head + i) % Q_CAP);
        if (g_q[at] == c) return false;
    }
    if (g_len >= Q_CAP) { ++g_dropped; return false; }
    g_q[g_tail] = c;
    g_tail = (uint8_t)((g_tail + 1) % Q_CAP);
    ++g_len;
    return true;
}

void service(uint32_t now_ms) {
    if (g_playing) {
        if ((int32_t)(now_ms - g_stop_at) < 0) return;   /* still sounding */
        platform_tone(0);
        g_playing = false;
        /* a short gap keeps repeated hits distinguishable */
        g_last_play_ms = now_ms;
        return;
    }
    if (g_len == 0) return;
    if ((uint32_t)(now_ms - g_last_play_ms) < g_s.repeat_ms) return;

    const Cue c = g_q[g_head];
    g_head = (uint8_t)((g_head + 1) % Q_CAP);
    --g_len;
    g_last = (uint8_t)c;

    const CueSpec sp = spec(c);
    if (sp.freq_hz == 0 || sp.volume == 0) return;
    if (g_s.output == OUT_PIEZO) {
        platform_volume(sp.volume * g_s.volume / 10);
        platform_tone(sp.freq_hz);
        g_playing = true;
        g_stop_at = now_ms + sp.dur_ms;
    }
    /* OUT_BLE: nothing to play yet - the platform layer reports
     * platform_ble_ready() == false and the web app shows that honestly. */
}

uint8_t pending() { return g_len; }
uint8_t lastCue() { return g_last; }
uint32_t dropped() { return g_dropped; }

const char *outputName(Output o) {
    switch (o) {
        case OUT_PIEZO: return "PIEZO";
        case OUT_BLE:   return "BLE (no A2DP on C6)";
        case OUT_OFF:   return "OFF";
        default:        return "?";
    }
}

} /* namespace fjaudio */
