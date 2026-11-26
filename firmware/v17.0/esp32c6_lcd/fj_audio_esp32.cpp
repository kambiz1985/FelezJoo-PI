/* =====================================================================
 * FelezJoo PI v17.4 — ESP32 audio platform layer
 * ---------------------------------------------------------------------
 * The buzzer is driven with the LEDC peripheral (hardware PWM), so the
 * tone keeps playing while the HUD renders and no timer is stolen from
 * the UART link.
 *
 * NOTE ON WIRELESS AUDIO (read this before asking for A2DP):
 * The ESP32-C6 radio is BLE-only.  Bluetooth Classic - and therefore
 * A2DP, which is what normal "Bluetooth headphones" speak - does not
 * exist in C6 silicon and cannot be added by a library.  platform_ble_
 * ready() returns false on purpose so the web app can say so honestly
 * instead of showing a dead toggle.  See docs/audio_v17_4_FA.md for the
 * three ways that really work (phone as bridge, LE-Audio sink module,
 * or a wired headphone on the analog output).
 * ===================================================================== */
#include "fj_audio.h"

#include <Arduino.h>

namespace fjaudio {

static const int BUZZER_PIN = 10;    /* PB10 on the BlackPill is the piezo;
                                      * on the ESP32 this is the spare header
                                      * pin used for the local beeper. */
static const int LEDC_CH = 0;

void platform_init() {
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);
}

void platform_tone(uint16_t hz) {
    if (hz == 0) {
        ledcWriteTone(LEDC_CH, 0);
        ledcWrite(LEDC_CH, 0);
        return;
    }
    ledcAttachPin(BUZZER_PIN, LEDC_CH);
    ledcWriteTone(LEDC_CH, hz);
}

void platform_volume(uint8_t v0_10) {
    /* LEDC duty is 8-bit here; map 0..10 onto an audible range and keep a
     * floor so "1" is still a beep, not silence. */
    const uint8_t v = v0_10 > 10 ? 10 : v0_10;
    const uint8_t duty = v == 0 ? 0 : (uint8_t)(60 + (uint16_t)v * 19);
    ledcWrite(LEDC_CH, duty);
}

bool platform_ble_ready() {
    /* The C6 has no A2DP.  A BLE-Audio sink would have to be attached in
     * the IDF layer (esp_bt_audio / LC3); until that exists, say no. */
    return false;
}

} /* namespace fjaudio */
