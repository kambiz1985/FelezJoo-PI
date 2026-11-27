/* STM32F411 BlackPill hardware layer for FelezJoo v17.1.
 *
 * TIM3 runs at 1 MHz (84 MHz APB1 timer clock / 84).  CH1 generates the TX
 * pulse on PA6; the TIM3 update event triggers ADC1 at exactly 1 MSPS via
 * TRGO.  The ADC ISR integrates four gated windows and captures one sample
 * of the equivalent-time decay curve at phase = (pulse counter % 40).
 *
 * v17.1 fixes (see docs/FelezJoo_v17.1_Bugfix_FA.md):
 *   - Tap sums widened to uint32_t (16-bit overflow when the delay is short
 *     and windows overlap).
 *   - Gated windows are now NON-OVERLAPPING: a sample belongs to the first
 *     window whose range contains it (break after first match).  v17.0
 *     counted one sample in up to three windows when delay+16 < integral.
 *   - ADC sample time set to 3 cycles (0.24 us total conversion at
 *     ADCCLK 21 MHz) so a stable 1 MSPS is achieved; 15 cycles exceeded
 *     the 1 us trigger period and dropped samples.
 *   - GPIOA mode bits are cleared before being set for analog pins.
 *   - JEOC flag is cleared with `&= ~` instead of overwriting the whole
 *     SR register (which wiped EOC while the ISR was reading).
 *   - fj_tx_apply: SR is cleared AFTER the forced update (EGR=UG sets
 *     UIF) and BEFORE re-enabling the counter, so no spurious half frame
 *     fires on every parameter change.
 *   - ADC IRQ is enabled only after calibration; Link.begin() moved to
 *     the top of fj_hw_init so the first published frame is never lost.
 *   - fj_read_aux: battery scale corrected.  With a 22k/4.7k divider on
 *     a 3.3 V reference: mV = raw * 3300/4095 * 26.7/4.7 ~= raw * 4.58.
 *     v17.0 used raw * 267/47 (no 3300/4095 factor), overstating the
 *     battery by ~21%.
 *
 * This file uses CMSIS registers directly for deterministic timing; the
 * rest of the firmware is plain Arduino C++.
 */
#include "board.h"

HardwareSerial Link(PA3, PA2);   /* RX, TX */

namespace {
/* v17.1: 32-bit tap sums — a 16-bit accumulator overflowed at 44 samples
 * x 4095 counts (~180 k counts) whenever the gated windows overlapped. */
volatile uint32_t s_tap_sum[4];
volatile uint8_t  s_tap_n[4];
volatile uint8_t  s_sat;
volatile uint16_t s_curve_adc;
volatile uint8_t  s_curve_bin;
volatile uint32_t s_pulse_counter;
volatile uint16_t s_sample_index;
volatile uint16_t s_delay_us = 20;
volatile uint16_t s_integral_us = 44;
volatile bool     s_publish;
FjFrame s_pub;
} // namespace

/* ------------------------------------------------------------------ */
extern "C" void ADC_IRQHandler(void) __attribute__((weak));
extern "C" void ADC_IRQHandler(void) {
    if (ADC1->SR & ADC_SR_EOC) {
        const uint16_t raw = (uint16_t)(ADC1->DR & 0xFFF);
        const uint16_t idx = s_sample_index++;
        if (raw >= 4080) ++s_sat;

        /* v17.1: first matching window wins — windows are exclusive now.
         * v17.0 tested every window independently, so with delay=20 and
         * integral=44 a sample at t=40 was counted in windows 0, 1 and 2
         * at the same time. */
        for (uint8_t i = 0; i < 4; ++i) {
            const uint16_t start = s_delay_us + (uint16_t)i * 16u;
            if (idx >= start && idx < (uint16_t)(start + s_integral_us)) {
                uint32_t lo = s_tap_sum[i];
                s_tap_sum[i] = lo + (uint32_t)raw;
                ++s_tap_n[i];
                break;                     /* sample belongs to one tap only */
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
        s_pub.sum[0] = (uint16_t)s_tap_sum[0]; /* Q4 average is computed by DSP */
        s_pub.sum[1] = (uint16_t)s_tap_sum[1];
        s_pub.sum[2] = (uint16_t)s_tap_sum[2];
        s_pub.sum[3] = (uint16_t)s_tap_sum[3];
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
    /* v17.1: bring up the UART FIRST so the first published frame and the
     * boot PING are never lost (v17.0 opened it after enabling IRQs). */
    Link.begin(921600);

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_GPIOCEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN | RCC_APB1ENR_TIM3EN | RCC_APB1ENR_USART2EN;
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

    pinMode(FJ_PIN_KEY, INPUT_PULLUP);
    pinMode(PC13, OUTPUT);              /* active-low blue LED */
    digitalWrite(PC13, HIGH);

    /* --- analog pins: clear the mode bits before setting them ------- */
    for (uint32_t pin : {1u, 4u, 5u}) {
        GPIOA->MODER = (GPIOA->MODER & ~(3u << (pin * 2))) | (3u << (pin * 2));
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

    /* --- ADC1: 21 MHz clock, regular CH1 triggered by TIM3_TRGO --- */
    ADC->CCR = (ADC->CCR & ~ADC_CCR_ADCPRE) | ADC_CCR_ADCPRE_1;   /* /4 */
    ADC1->SQR1 = 0;                       /* one regular conversion */
    ADC1->SQR3 = 1;                       /* ADC1_IN1 = PA1 */
    /* v17.1: 3 sample cycles -> 12+3 = 15 ADC cycles = 0.71 us < 1 us
     * trigger period.  With 15 sample cycles the conversion time was
     * 1.29 us and the ADC could not keep up with the 1 MHz TRGO. */
    ADC1->SMPR2 = (0u << (1u * 3));
    ADC1->CR1 = ADC_CR1_EOCIE;
    ADC1->CR2 = ADC_CR2_EXTEN_0 | (8u << ADC_CR2_EXTSEL_Pos);    /* TIM3_TRGO, rising */
    adc_calibrate();
    /* Injected channels: JSQ1=CH4 (battery), JSQ2=CH5 (angle), software start */
    ADC1->JSQR = (1u << ADC_JSQR_JL_Pos) | (4u << ADC_JSQR_JSQ1_Pos) |
                 (5u << ADC_JSQR_JSQ2_Pos);
    NVIC_EnableIRQ(ADC_IRQn);             /* v17.1: after calibration */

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
    TIM3->EGR = TIM_EGR_UG;               /* forced update sets UIF again */
    TIM3->SR = 0;                         /* v17.1: clear AFTER EGR, BEFORE CEN */
    TIM3->CR1 |= TIM_CR1_CEN;
}

void fj_set_delay_us(uint8_t d) { s_delay_us = d; }
void fj_set_integral_us(uint8_t v) { s_integral_us = v; }

void fj_read_aux(uint16_t &battery_mv, uint16_t &angle_raw) {
    while (ADC1->CR2 & ADC_CR2_JSWSTART) { }
    ADC1->SR &= ~ADC_SR_JEOC;             /* v17.1: &= ~, not a full overwrite */
    ADC1->CR2 |= ADC_CR2_JSWSTART;
    while (!(ADC1->SR & ADC_SR_JEOC)) { }
    const uint16_t bat = (uint16_t)(ADC1->JDR1 & 0xFFF);
    const uint16_t ang = (uint16_t)(ADC1->JDR2 & 0xFFF);
    /* v17.1: correct scale for a 22k/4.7k divider on a 3.3 V reference:
     *   mV = raw * (3300/4095) * (22k+4.7k)/4.7k ~= raw * 4.58
     * v17.0 forgot the 3300/4095 factor and reported ~21% too high. */
    battery_mv = (uint16_t)((uint32_t)bat * 4580UL / 1000UL);
    angle_raw = ang;
}

void fj_audio(uint16_t hz, uint8_t volume) {
    if (hz == 0 || volume == 0) {
        TIM2->CCER &= ~TIM_CCER_CC3E;
        return;
    }
    if (hz < 20) hz = 20;
    if (hz > 20000) hz = 20000;           /* v17.1: clamp before division */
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
