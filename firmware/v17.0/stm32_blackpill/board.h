#ifndef FJ_V17_BOARD_H
#define FJ_V17_BOARD_H

#include <Arduino.h>

/* WeAct BlackPill F411CE — pin labels are the silkscreen labels.
 * Header order used by the v17 PCB (USB at the top):
 *   right row: 5V G 3V3 B10 B2 B1 B0 A7 A6 A5 A4 A3 A2 A1 A0 R C15 C14 C13 VB
 *   left row : B12 B13 B14 B15 A8 A9 A10 A11 A12 A15 B3 B4 B5 B6 B7 B8 B9 5V G 3V3
 *
 * PA0 is the onboard KEY and is NOT 5 V tolerant — it is never used as ADC.
 */
#define FJ_PIN_SIGNAL   PA1    /* ADC1_IN1, AFE output */
#define FJ_PIN_BATTERY  PA4    /* ADC1_IN4, 22k/4.7k divider */
#define FJ_PIN_ANGLE    PA5    /* ADC1_IN5, 360 deg potentiometer */
#define FJ_PIN_TX       PA6    /* TIM3_CH1 -> TC442x gate driver -> IRF840 */
#define FJ_PIN_UART_TX  PA2    /* USART2_TX -> ESP32 GPIO17 (U0RXD) */
#define FJ_PIN_UART_RX  PA3    /* USART2_RX <- ESP32 GPIO16 (U0TXD) */
#define FJ_PIN_BUZZER   PB10   /* TIM2_CH3 -> NPN -> buzzer */
#define FJ_PIN_KEY      PA0    /* onboard KEY, active LOW */

/* Extern global UART link (USART2, 921600 8N1). */
extern HardwareSerial Link;

/* Hardware setup called once from setup(). */
void fj_hw_init(uint16_t pps = 200, uint16_t pulse_us = 150, uint8_t integral_us = 44);

/* Change pulse parameters at runtime (called from the command parser). */
void fj_tx_apply(uint16_t pps, uint16_t pulse_us);

/* Read battery mV and angle (0..4095) through injected ADC channels.
 * v17.1 BUGFIX 20: battery scale is raw*4575/1000 mV (22k/4.7k, 3.3V ref). */
void fj_read_aux(uint16_t &battery_mv, uint16_t &angle_raw);

/* Buzzer tone in Hz (0 = off). */
void fj_audio(uint16_t hz, uint8_t volume);

/* Interrupt-side pulse timing configuration. */
void fj_set_delay_us(uint8_t delay_us);
void fj_set_integral_us(uint8_t integral_us);
void fj_iwdg_kick(void);

/* Published frame, snapshot copied by the TIM3 update ISR.
 * v17.1 BUGFIX 1: tap sums are 32-bit now (44 samples x 4095 overflows
 * a 16-bit accumulator). */
struct FjFrame {
    uint32_t sum[4];
    uint8_t  n[4];
    uint8_t  sat;
    uint16_t curve_adc;
    uint8_t  curve_bin;
    uint32_t t_ms;
};
bool fj_take_frame(FjFrame &dst);

#endif /* FJ_V17_BOARD_H */
