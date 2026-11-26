/* =====================================================================
 * FelezJoo PI v17.4 — audio cues, independent of the output device
 * ---------------------------------------------------------------------
 * Detection audio must survive whatever output the operator uses.  This
 * module turns detector events into short "cues" (frequency + duration +
 * volume) and plays them on the default output.  Extra outputs can mirror
 * the same cue stream without touching the detector logic:
 *
 *   OUTPUT_PIEZO     local buzzer  (TIM2_CH3 -> NPN -> piezo)   default
 *   OUTPUT_ESP32_DAC no: the C6 has no DAC, kept as documentation
 *   OUTPUT_BLE       reserved: BLE Audio (LE Audio / LC3) is the only
 *                    wireless audio the ESP32-C6 can do.  Bluetooth
 *                    Classic (A2DP) does NOT exist on C6 silicon, so a
 *                    normal BT headphone cannot be driven directly - see
 *                    docs/audio_v17_4_FA.md for the three real options.
 *
 * The queue is fixed size and allocation free; it is fed from the loop
 * (not an ISR) so it cannot corrupt timing.
 * ===================================================================== */
#ifndef FJ_AUDIO_H
#define FJ_AUDIO_H
#include <stdint.h>

namespace fjaudio {

enum Output : uint8_t {
    OUT_PIEZO = 0,
    OUT_BLE   = 1,     /* reserved: needs an LE-Audio sink, see docs */
    OUT_OFF   = 2
};

enum Cue : uint8_t {
    CUE_TARGET      = 0,   /* clean hit above threshold                 */
    CUE_IRON        = 1,   /* ferrous target                             */
    CUE_OVERLOAD    = 2,   /* signal saturating                          */
    CUE_LOW_BATTERY = 3,
    CUE_CALIBRATE   = 4,
    CUE_LINK_LOST   = 5,
    CUE_LINK_OK     = 6,
    CUE_COUNT       = 7
};

/* One cue: the buzzer plays freq/dur; a future sink can synthesise the
 * same thing or map it to a sample in flash. */
struct CueSpec {
    uint16_t freq_hz;
    uint16_t dur_ms;
    uint8_t  volume;      /* 0..10, 0 = silent                         */
};

struct Settings {
    Output  output = OUT_PIEZO;
    uint8_t volume = 6;          /* 0..10 master                        */
    bool    muted = false;
    uint8_t repeat_ms = 90;      /* minimum gap between target beeps     */
};

/* Human-readable cue specs (kept const so they live in flash). */
/* Largest number of cues that can wait at once (no heap: fixed array). */
static const uint8_t QUEUE_LEN = 8;

static inline CueSpec spec(Cue c) {
    switch (c) {
        case CUE_TARGET:      return {880,  60, 8};
        case CUE_IRON:        return {440,  90, 7};
        case CUE_OVERLOAD:    return {1320, 40, 10};
        case CUE_LOW_BATTERY: return {220, 300, 6};
        case CUE_CALIBRATE:   return {660, 120, 7};
        case CUE_LINK_LOST:   return {180, 400, 6};
        case CUE_LINK_OK:     return {1046, 80, 6};
        default:              return {0, 0, 0};
    }
}

/* -------- platform hooks: implemented in fj_audio_esp32.cpp -------- */
void platform_init();
void platform_tone(uint16_t hz);      /* 0 = stop                        */
void platform_volume(uint8_t v0_10);  /* 0..10                           */
bool platform_ble_ready();            /* false until an LE sink exists   */

/* -------- queue / state ------------------------------------------- */
void init(const Settings &s);
void configure(const Settings &s);
const Settings &settings();

/* Push a cue; returns false if throttled by repeat_ms (the caller keeps
 * running either way - audio must never block the detector loop). */
bool push(Cue c);
/* Called from loop(): plays at most one pending cue per call. */
void service(uint32_t now_ms);

/* Diagnostics for the web app / host tests. */
uint8_t pending();
uint8_t lastCue();
uint32_t dropped();     /* cues lost to a full queue                 */
const char *outputName(Output o);

} /* namespace fjaudio */
#endif /* FJ_AUDIO_H */
