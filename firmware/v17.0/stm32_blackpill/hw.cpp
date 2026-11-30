/* =====================================================================
 * FelezJoo PI v17.2 (Phase 2) — STM32F411CEU6 hardware layer
 * ---------------------------------------------------------------------
 *  - TIM3 @ 1 MHz tick (derived from SystemCoreClock / APB1 timer clock)
 *    CH1 (PA6) drives TC4420 -> IRF840 TX coil pulse.
 *    TRGO (Update) triggers ADC1 regular conversion at 1 MSPS.
 *  - DMA2 Stream 0 Channel 0 (circular) captures ADC1->DR into s_dma_buf
 *    without a 1 MHz ADC_IRQn!
 *  - TIM3_IRQn (once per TX pulse, 20..1000 Hz) integrates the 4 gated
 *    windows + 1 equivalent-time (ET) curve sample from s_dma_buf, and
 *    publishes to a lock-free double-buffer (no __disable_irq()).
 *  - IWDG (~1.0 s) guards against any hang; fj_read_aux() has a bounded
 *    timeout.
 * ===================================================================== */
#include "board.h"
#include "stm32f4xx.h"

HardwareSerial Link(PA3, PA2);   /* RX=PA3, TX=PA2 (USART2) */

/* Max samples per pulse: at 200 pps = 5000 us; we capture up to 512
 * samples after TX turn-off (enough for delay + 4 taps + ET curve). */
static const uint16_t DMA_BUF_LEN = 512;
static volatile uint16_t s_dma_buf[DMA_BUF_LEN];

static volatile uint16_t s_pps        = 200;
static volatile uint16_t s_pulse_us   = 150;
static volatile uint8_t  s_delay_us   = 12;
static volatile uint8_t  s_integral   = 44;
static volatile uint32_t s_pulse_cnt  = 0;

/* Lock-free double-buffer for FjFrame */
static FjFrame s_frames[2];
static volatile uint8_t s_write_idx = 0;
static volatile uint8_t s_ready_flag = 0;
static volatile uint8_t s_ready_idx  = 0;

static uint32_t tim3_clk_hz(void) {
    /* On STM32F411, if APB1 prescaler != 1, TIM3 clock = 2 * PCLK1 = HCLK.
     * Read RCC->CFGR PPRE1 (bits 12:10). */
    uint32_t ppre1 = (RCC->CFGR >> 10) & 0x7u;
    if (ppre1 < 4u) return SystemCoreClock;          /* div 1 */
    uint32_t div = 1u << (ppre1 - 3u);               /* 2,4,8,16 */
    return (SystemCoreClock / div) * 2u;
}

static void iwdg_init(void) {
    /* LSI ~ 32 kHz; PR = 64 (/64 -> 500 Hz), RLR = 500 -> ~1.0 s */
    IWDG->KR = 0x5555u;
    IWDG->PR = 4u;      /* /64 */
    IWDG->RLR = 500u;
    IWDG->KR = 0xAAAAu; /* reload */
    IWDG->KR = 0xCCCCu; /* start */
}

void fj_iwdg_kick(void) {
    IWDG->KR = 0xAAAAu;
}

void fj_hw_init(uint16_t pps, uint16_t pulse_us, uint8_t integral_us) {
    s_pps      = (pps < 20) ? 20 : ((pps > 1000) ? 1000 : pps);
    s_pulse_us = (pulse_us < 30) ? 30 : ((pulse_us > 250) ? 250 : pulse_us);
    s_integral = (integral_us < 8) ? 8 : ((integral_us > 64) ? 64 : integral_us);

    /* Enable GPIOA, GPIOB, TIM2, TIM3, ADC1, DMA2 clocks */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_DMA2EN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN | RCC_APB1ENR_TIM3EN;
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

    /* PA1 (ADC1_IN1), PA4 (ADC1_IN4), PA5 (ADC1_IN5) -> Analog */
    GPIOA->MODER |= (3u << (1 * 2)) | (3u << (4 * 2)) | (3u << (5 * 2));

    /* PA6 -> AF2 (TIM3_CH1) */
    GPIOA->MODER  &= ~(3u << (6 * 2));
    GPIOA->MODER  |=  (2u << (6 * 2));
    GPIOA->AFR[0] &= ~(0xFu << (6 * 4));
    GPIOA->AFR[0] |=  (2u << (6 * 4));

    /* PB10 -> AF1 (TIM2_CH3) buzzer */
    GPIOB->MODER  &= ~(3u << (10 * 2));
    GPIOB->MODER  |=  (2u << (10 * 2));
    GPIOB->AFR[1] &= ~(0xFu << ((10 - 8) * 4));
    GPIOB->AFR[1] |=  (1u << ((10 - 8) * 4));

    /* PA0 -> Input with pull-up (KEY active LOW) */
    GPIOA->MODER &= ~(3u << (0 * 2));
    GPIOA->PUPDR &= ~(3u << (0 * 2));
    GPIOA->PUPDR |=  (1u << (0 * 2));

    /* DMA2 Stream 0 Channel 0: ADC1->DR -> s_dma_buf (16-bit circular) */
    DMA2_Stream0->CR &= ~DMA_SxCR_EN;
    while (DMA2_Stream0->CR & DMA_SxCR_EN) {}
    DMA2->LIFCR = 0x3Du; /* clear all Stream 0 flags */
    DMA2_Stream0->PAR  = (uint32_t)&ADC1->DR;
    DMA2_Stream0->M0AR = (uint32_t)s_dma_buf;
    DMA2_Stream0->NDTR = DMA_BUF_LEN;
    DMA2_Stream0->CR   = (0u << DMA_SxCR_CHSEL_Pos)  /* Channel 0 = ADC1 */
                       | (1u << DMA_SxCR_MSIZE_Pos)  /* 16-bit mem */
                       | (1u << DMA_SxCR_PSIZE_Pos)  /* 16-bit periph */
                       | DMA_SxCR_MINC               /* mem increment */
                       | DMA_SxCR_CIRC               /* circular */
                       | (2u << DMA_SxCR_PL_Pos);    /* high priority */
    DMA2_Stream0->CR  |= DMA_SxCR_EN;

    /* ADC1: 12-bit, regular ch1 triggered by TIM3_TRGO (EXTSEL = 6 on STM32F4!) */
    ADC->CCR = (1u << ADC_CCR_ADCPRE_Pos); /* PCLK2 / 4 (<= 25 MHz) */
    ADC1->CR1 = 0;
    ADC1->SMPR2 = (3u << (1 * 3)) | (3u << (4 * 3)) | (3u << (5 * 3)); /* 56 cycles */
    ADC1->SQR1 = 0; /* 1 regular conversion */
    ADC1->SQR3 = 1; /* Channel 1 (PA1) */
    /* Injected channels: JCH1=IN4 (bat), JCH2=IN5 (angle) */
    ADC1->JSQR = (1u << ADC_JSQR_JL_Pos)   /* 2 injected conversions */
               | (4u << ADC_JSQR_JSQ3_Pos)
               | (5u << ADC_JSQR_JSQ4_Pos);
    ADC1->CR2 = ADC_CR2_ADON
              | ADC_CR2_DMA
              | ADC_CR2_DDS
              | (1u << ADC_CR2_EXTEN_Pos)  /* rising edge */
              | (6u << ADC_CR2_EXTSEL_Pos);/* P1-01 fix: 6 = TIM3_TRGO */

    /* TIM3: 1 MHz tick, PWM1 on CH1 (PA6), TRGO = Update */
    uint32_t tclk = tim3_clk_hz();
    uint32_t psc  = (tclk / 1000000u);
    if (psc > 0) psc -= 1u;
    TIM3->CR1   = 0;
    TIM3->PSC   = (uint16_t)psc;
    TIM3->ARR   = (uint16_t)(1000000u / s_pps - 1u);
    TIM3->CCR1  = s_pulse_us;
    TIM3->CCMR1 = (6u << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE;
    TIM3->CCER  = TIM_CCER_CC1E;
    TIM3->CR2   = (2u << TIM_CR2_MMS_Pos); /* TRGO on Update */
    TIM3->DIER  = TIM_DIER_UIE;
    TIM3->EGR   = TIM_EGR_UG;
    TIM3->SR    = 0;

    NVIC_SetPriority(TIM3_IRQn, 1);
    NVIC_EnableIRQ(TIM3_IRQn);
    NVIC_SetPriority(USART2_IRQn, 4);

    /* TIM2: buzzer PWM on CH3 (PB10), 1 MHz tick */
    TIM2->CR1   = 0;
    TIM2->PSC   = (uint16_t)psc;
    TIM2->ARR   = 500;
    TIM2->CCR3  = 0;
    TIM2->CCMR2 = (6u << TIM_CCMR2_OC3M_Pos) | TIM_CCMR2_OC3PE;
    TIM2->CCER  = TIM_CCER_CC3E;
    TIM2->EGR   = TIM_EGR_UG;
    TIM2->CR1   = TIM_CR1_CEN;

    TIM3->CR1  |= TIM_CR1_CEN;
    iwdg_init();
}

void fj_tx_apply(uint16_t pps, uint16_t pulse_us) {
    s_pps      = (pps < 20) ? 20 : ((pps > 1000) ? 1000 : pps);
    s_pulse_us = (pulse_us < 30) ? 30 : ((pulse_us > 250) ? 250 : pulse_us);
    TIM3->ARR  = (uint16_t)(1000000u / s_pps - 1u);
    TIM3->CCR1 = s_pulse_us;
}

void fj_set_delay_us(uint8_t delay_us) {
    s_delay_us = (delay_us < 4) ? 4 : ((delay_us > 80) ? 80 : delay_us);
}

void fj_set_integral_us(uint8_t integral_us) {
    s_integral = (integral_us < 8) ? 8 : ((integral_us > 64) ? 64 : integral_us);
}

void fj_read_aux(uint16_t &battery_mv, uint16_t &angle_raw) {
    ADC1->SR &= ~ADC_SR_JEOC;
    ADC1->CR2 |= ADC_CR2_JSWSTART;
    uint32_t guard = 50000u;
    while (!(ADC1->SR & ADC_SR_JEOC) && --guard) {}
    if (guard == 0) return; /* bounded timeout: keep previous values */
    uint32_t raw_bat = ADC1->JDR1 & 0x0FFFu;
    battery_mv = (uint16_t)((raw_bat * 4575u) / 1000u);
    angle_raw  = (uint16_t)(ADC1->JDR2 & 0x0FFFu);
}

void fj_audio(uint16_t hz, uint8_t volume) {
    if (hz < 80 || volume == 0) {
        TIM2->CCR3 = 0;
        return;
    }
    uint32_t arr = 1000000u / hz;
    if (arr < 20) arr = 20;
    if (arr > 65000) arr = 65000;
    TIM2->ARR  = (uint16_t)arr;
    uint8_t v  = (volume > 10) ? 10 : volume;
    TIM2->CCR3 = (uint16_t)((arr * v) / 20u); /* max 50% duty */
}

bool fj_take_frame(FjFrame &dst) {
    if (!s_ready_flag) return false;
    uint8_t idx = s_ready_idx;
    dst = s_frames[idx];
    s_ready_flag = 0;
    return true;
}

extern "C" void TIM3_IRQHandler(void) {
    if (!(TIM3->SR & TIM_SR_UIF)) return;
    TIM3->SR = ~TIM_SR_UIF;

    /* Integrate 4 gated windows from DMA buffer */
    FjFrame &f = s_frames[s_write_idx];
    for (int i = 0; i < 4; ++i) { f.sum[i] = 0; f.n[i] = 0; }
    f.sat = 0;

    uint16_t start = s_pulse_us + s_delay_us;
    uint16_t w = s_integral / 4;
    if (w < 2) w = 2;

    for (uint16_t k = 0; k < DMA_BUF_LEN; ++k) {
        uint16_t v = s_dma_buf[k] & 0x0FFFu;
        if (v >= 4090u) ++f.sat;
        if (k >= start && k < start + w * 4u) {
            int tap = (k - start) / w;
            if (tap >= 0 && tap < 4) {
                f.sum[tap] += v;
                ++f.n[tap];
            }
        }
    }

    uint8_t bin = (uint8_t)(s_pulse_cnt % 40u);
    uint16_t et_idx = start + bin;
    f.curve_bin = bin;
    f.curve_adc = (et_idx < DMA_BUF_LEN) ? (s_dma_buf[et_idx] & 0x0FFFu) : 0;
    f.t_ms = millis();

    s_ready_idx  = s_write_idx;
    s_write_idx ^= 1u;
    s_ready_flag = 1;
    ++s_pulse_cnt;
}
