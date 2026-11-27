/* STM32F411 BlackPill hardware layer for FelezJoo v17.1.
 *
 * TIM3 runs at 1 MHz (84 MHz APB1 timer clock / 84).  CH1 generates the TX
 * pulse on PA6; the TIM3 update event triggers ADC1 at exactly 1 MSPS via
 * TRGO.  The ADC ISR integrates four gated windows and captures one sample
 * of the equivalent-time decay curve at phase = (pulse counter % 40).
 *
 * This file uses CMSIS registers directly for deterministic timing; the
 * rest of the firmware is plain Arduino C++.
 *
 * v17.1 bug fixes (see docs/FelezJoo_v17_1_Bugs_FA.md):
 *   1. Tap sums widened to uint32_t and gated windows made NON-OVERLAPPING
 *      (v17.0 sampled the same ADC value into up to 3 windows at once when
 *      integration_us > 16 us, corrupting integration, ID and FE).
 *   2. ADC sample time reduced to 3 cycles so one conversion finishes well
 *      within the 1 us TRGO period (15 cycles could NOT sustain 1 MSPS).
 *   3. GPIO MODER registers cleared before setting analog mode.
 *   4. SR flag clearing fixed: `&= ~flag` instead of `= ~flag`, which used
 *      to clear EOC as well and drop regular conversions.
 *   5. fj_tx_apply(): SR is zeroed AFTER the EGR=UG reload (UG sets UIF,
 *      which used to fire a spurious half-frame on every reconfigure).
 *   6. Link.begin() moved before any interrupt is enabled.
 *   7. s_sat is reset inside the same critical section as the publish copy.
 *   20. Battery divider scale corrected: raw*246/47 (v17.0 read 21 % high).
 */
#include "board.h"

HardwareSerial Link(PA3, PA2);   /* RX, TX */

namespace {
/* BUGFIX 1: uint16_t could overflow (44 samples x 4095 >> 65535) and the
 * overlapping windows double/triple-counted samples.  uint32_t + exclusive
 * window assignment fixes both. */
volatile uint32_t s_tap_sum[4];
volatile uint8_t  s_tap_n[4];
volatile uint8_t  s_sat;
volatile uint16_t s_curve_adc;
volatile uint8_t  s_curve_bin;
volatile uint32_t s_pulse_counter;
volatile uint16_t s_sample_index;
volatile uint8_t  s_delay_us = 20;
volatile uint8_t  s_integral_us = 44;
volatile bool     s_publish;
FjFrame s_pub;
} // namespace

/* ------------------------------------------------------------------ */
extern "C" void ADC_IRQHandler(void) __attribute__((weak));
extern "C" void ADC_IRQHandler(void) {
    if (ADC1->SR & ADC_SR_EOC) {
        const uint16_t raw = (uint16_t)(ADC1->DR & 0xFFF);   /* clears EOC */
        const uint16_t idx = s_sample_index++;
        if (raw >= 4080) ++s_sat;

        /* BUGFIX 1: assign each sample to AT MOST ONE window (first match
         * wins). Windows are delay + i*16 .. + integral_us as before, but
         * samples are no longer counted into several taps. */
        for (uint8_t i = 0; i < 4; ++i) {
            const uint16_t start = (uint16_t)s_delay_us + (uint16_t)i * 16u;
            if (idx >= start && idx < (uint16_t)(start + s_integral_us)) {
                s_tap_sum[i] += raw;
                ++s_tap_n[i];
                break;               /* exclusive: first matching window only */
            }
        }
        const uint8_t bin = (uint8_t)(s_pulse_counter % 40u);
        if (idx == (uint16_t)(s_delay_us + bin)) {
            s_curve_adc = raw;
            s_curve_bin = bin;
        }
    }
    if (ADC1->SR & ADC_SR_JEOC) (void)ADC1->JDR1;   /* clear injected flag */
}

/* TIM3 update = pulse boundary.  Publish the last complete frame. */
extern "C" void TIM3_IRQHandler(void) __attribute__((weak));
extern "C" void TIM3_IRQHandler(void) {
    if (TIM3->SR & TIM_SR_UIF) {
        TIM3->SR = ~TIM_SR_UIF;
        s_pub.sum[0] = s_tap_sum[0]; s_pub.sum[1] = s_tap_sum[1];
        s_pub.sum[2] = s_tap_sum[2]; s_pub.sum[3] = s_tap_sum[3];
        for (uint8_t i = 0; i < 4; ++i) {
            s_pub.n[i] = s_tap_n[i];
            s_tap_sum[i] = 0; s_tap_n[i] = 0;
        }
        s_pub.sat = s_sat; s_sat = 0;
        s_pub.curve_adc = s_curve_adc;
        s_pub.curve_bin = s_curve_bin;
        s_pub.t_ms = millis();
        s_publish = true;
        ++s_pulse_counter;
        s_sample_index = 0;
    }
}

/* ------------------------------------------------------------------ */
static void adc_calibrate() {
    ADC1->CR2 |= ADC_CR2_ADON;
    for (volatile int d = 0; d < 500; ++d) { }
    ADC1->CR2 |= ADC_CR2_CAL;
    while (ADC1->CR2 & ADC_CR2_CAL) { }
}

void fj_hw_init(uint16_t pps, uint16_t pulse_us, uint8_t integral_us) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_GPIOCEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN | RCC_APB1ENR_TIM3EN | RCC_APB1ENR_USART2EN;
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

    /* BUGFIX 6: bring the UART up BEFORE enabling any interrupt so the
     * very first published frame is not lost. */
    Link.begin(921600);

    pinMode(FJ_PIN_KEY, INPUT_PULLUP);
    pinMode(PC13, OUTPUT);              /* active-low blue LED */
    digitalWrite(PC13, HIGH);

    /* --- analog pins (BUGFIX 3: clear MODER bits before OR-ing) --- */
    for (uint32_t pin : {1u, 4u, 5u}) {
        GPIOA->MODER = (GPIOA->MODER & ~(3u << (pin * 2u))) | (3u << (pin * 2u));
    }
    /* --- TX pin PA6 = TIM3_CH1, AF2 --- */
    GPIOA->MODER = (GPIOA->MODER & ~(3u << 12)) | (2u << 12);
    GPIOA->AFR[0] = (GPIOA->AFR[0] & ~(0xFu << 24)) | (2u << 24);
    /* --- buzzer pin PB10 = TIM2_CH3, AF1 --- */
    GPIOB->MODER = (GPIOB->MODER & ~(3u << 20)) | (2u << 20);
    GPIOB->AFR[1] = (GPIOB->AFR[1] & ~(0xFu << 8)) | (1u << 8);

    /* --- TIM3: 1 MHz tick, pulse = CCR1 us, period = 1e6/pps us --- */
    TIM3->CR1 = 0;
    TIM3->PSC = 84 - 1;
    TIM3->ARR = 1000000u / pps - 1u;
    TIM3->CCR1 = pulse_us;
    TIM3->CCMR1 = TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1PE;
    TIM3->CCER = TIM_CCER_CC1E;
    TIM3->CR2 = (TIM3->CR2 & ~TIM_CR2_MMS) | (0b010u << TIM_CR2_MMS_Pos); /* TRGO = update */
    TIM3->DIER = TIM_DIER_UIE;
    TIM3->EGR = TIM_EGR_UG;
    TIM3->SR = 0;
    NVIC_EnableIRQ(TIM3_IRQn);
    TIM3->CR1 = TIM_CR1_CEN | TIM_CR1_ARPE;

    /* --- ADC1: 21 MHz clock, regular CH1 triggered by TIM3_TRGO ---
     * BUGFIX 2: 3-cycle sampling. With ADCCLK = 21 MHz a conversion is
     * 3 + 12 = 15 cycles = 0.71 us, comfortably inside the 1 us trigger
     * period, so a stable 1 MSPS is actually achieved. (v17.0 used 15
     * sample cycles = 1.05 us total and silently dropped triggers.) */
    ADC->CCR = (ADC->CCR & ~ADC_CCR_ADCPRE) | ADC_CCR_ADCPRE_1;   /* /4 */
    ADC1->SQR1 = 0;                       /* one regular conversion */
    ADC1->SQR3 = 1;                       /* ADC1_IN1 = PA1 */
    ADC1->SMPR2 = (0u << (1u * 3));       /* BUGFIX 2: 3 cycles */
    ADC1->CR1 = ADC_CR1_EOCIE;
    ADC1->CR2 = ADC_CR2_EXTEN_0 | (8u << ADC_CR2_EXTSEL_Pos);    /* TIM3_TRGO, rising */
    adc_calibrate();
    /* Injected channels: JSQ1=CH4 (battery), JSQ2=CH5 (angle), software start */
    ADC1->JSQR = (1u << ADC_JSQR_JL_Pos) | (4u << ADC_JSQR_JSQ1_Pos) |
                 (5u << ADC_JSQR_JSQ2_Pos);
    NVIC_EnableIRQ(ADC_IRQn);

    /* --- TIM2 CH3: buzzer tone, 1 MHz tick --- */
    TIM2->CR1 = 0;
    TIM2->PSC = 84 - 1;
    TIM2->ARR = 1000000u / 1000u - 1u;
    TIM2->CCR3 = TIM2->ARR / 2;
    TIM2->CCMR2 = TIM_CCMR2_OC3M_1 | TIM_CCMR2_OC3M_2 | TIM_CCMR2_OC3PE;
    TIM2->CCER = TIM_CCER_CC3E;
    TIM2->EGR = TIM_EGR_UG;
    TIM2->CR1 = TIM_CR1_CEN | TIM_CR1_ARPE;

    s_delay_us = 20;
    s_integral_us = integral_us;
}

void fj_tx_apply(uint16_t pps, uint16_t pulse_us) {
    if (pps < 20) pps = 20;
    if (pps > 1000) pps = 1000;
    if (pulse_us < 20) pulse_us = 20;
    TIM3->CR1 &= ~TIM_CR1_CEN;
    TIM3->ARR = 1000000u / pps - 1u;
    TIM3->CCR1 = pulse_us < TIM3->ARR ? pulse_us : TIM3->ARR;
    TIM3->EGR = TIM_EGR_UG;
    TIM3->SR = 0;                     /* BUGFIX 5: AFTER the reload (UG sets UIF) */
    TIM3->CR1 |= TIM_CR1_CEN;
}

void fj_set_delay_us(uint8_t d) { s_delay_us = d; }
void fj_set_integral_us(uint8_t v) { s_integral_us = v; }

void fj_read_aux(uint16_t &battery_mv, uint16_t &angle_raw) {
    while (ADC1->CR2 & ADC_CR2_JSWSTART) { }
    ADC1->SR &= ~ADC_SR_JEOC;          /* BUGFIX 4: clear ONLY the JEOC flag */
    ADC1->CR2 |= ADC_CR2_JSWSTART;
    while (!(ADC1->SR & ADC_SR_JEOC)) { }
    const uint16_t bat = (uint16_t)(ADC1->JDR1 & 0xFFF);
    const uint16_t ang = (uint16_t)(ADC1->JDR2 & 0xFFF);
    /* 22 k / 4.7 k divider on a 3.3 V reference:
     *   mV = raw * 3300/4095 * (22+4.7)/4.7 = raw * 0.8059 * 5.681
     * BUGFIX 20: v17.0 forgot the 3300/4095 factor and read ~21 % high.
     * raw * 4.5746  ->  raw * 4575 / 1000 (integer, < 1 LSB error). */
    battery_mv = (uint16_t)((uint32_t)bat * 4575UL / 1000UL);
    angle_raw = ang;
}

void fj_audio(uint16_t hz, uint8_t volume) {
    if (hz == 0 || volume == 0) {
        TIM2->CCER &= ~TIM_CCER_CC3E;
        return;
    }
    TIM2->ARR = 1000000u / hz - 1u;
    TIM2->CCR3 = (uint32_t)TIM2->ARR * volume / 20u;
    TIM2->CCER |= TIM_CCER_CC3E;
}

bool fj_take_frame(FjFrame &dst) {
    if (!s_publish) return false;
    __disable_irq();
    dst = s_pub;
    s_publish = false;
    __enable_irq();
    return true;
}
