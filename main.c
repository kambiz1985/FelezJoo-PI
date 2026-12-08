/*
 * FelezJoo PI v3.35 - experimental rewrite for ATmega328P
 * Target: ATmega328P-PU, 20 MHz crystal, avr-gcc
 *
 * Pin map verified against the archived FelezJoo ATmega328P schematic:
 *   LCD RS=PD0, E=PD1, D4=PD2, D5=PD3, D6=PD4, D7=PB0
 *   TX pulse=PB2, audio=PB3
 *   OK=PB5, LEFT=PC5, UP=PC4, RIGHT=PC3, DOWN=PC2
 *   decay ADC=ADC0/PC0, battery ADC=ADC1/PC1
 *
 * This is an experimental source rewrite, not a drop-in binary replacement.
 * Measure the real decay waveform and calibrate SAMPLE_* and classifier
 * thresholds before programming a detector.
 */
#define F_CPU 20000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/eeprom.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdbool.h>

/* ---------- Pin definitions ---------- */
#define TX_PORT PORTB
#define TX_DDR  DDRB
#define TX_BIT  PB2
#define AUDIO_PORT PORTB
#define AUDIO_DDR  DDRB
#define AUDIO_BIT  PB3

#define LCD_PORTD PORTD
#define LCD_DDRD  DDRD
#define LCD_PORTB PORTB
#define LCD_DDRB  DDRB
#define LCD_RS    PD0
#define LCD_E     PD1
#define LCD_D4    PD2
#define LCD_D5    PD3
#define LCD_D6    PD4
#define LCD_D7    PB0

#define KEY_OK    PB5
#define KEY_LEFT  PC5
#define KEY_UP    PC4
#define KEY_RIGHT PC3
#define KEY_DOWN  PC2

#define ADC_SIGNAL 0u
#define ADC_BATTERY 1u

/* Battery divider from the supplied schematic: battery+ -> 22k -> ADC1 -> 4.7k -> GND. */
#define ADC_VREF_MV 5000UL
#define BATTERY_R_TOP_OHM 22000UL
#define BATTERY_R_BOTTOM_OHM 4700UL
#define BATTERY_AVERAGE_SAMPLES 16u
#define BATTERY_UPDATE_FRAMES 70u /* about 1 s at the PDF default 70 Hz */

/* Timer1 clock: 20 MHz / 8 = 2.5 MHz, one tick = 0.4 us. */
#define TIMER1_PRESCALE_BITS ((1u << CS11))
#define SEARCH_FREQUENCY_HZ 70u  /* operator guide calibration value */
#define FRAME_TICKS 35714u       /* 20 MHz / 8 / 70 Hz */
#define PULSE_WIDTH_US 200u      /* operator guide calibration value */
#define PULSE_TICKS 500u         /* 200 us at 20 MHz / 8 */

/* PDF v3.3 calibration starting point for the supplied 380 uH / 1 ohm loop. */
#define AUTO_DELAY_US 5u         /* firmware/receiver delay floor */
#define MANUAL_DELAY_US 40u     /* operator guide calibration value */
#define INTEGRATION_WIDTH_US 44u /* documented general-purpose default */
#define SAMPLE_A_US (AUTO_DELAY_US + MANUAL_DELAY_US)
#define SAMPLE_B_US (SAMPLE_A_US + (INTEGRATION_WIDTH_US / 2u))
#define SAMPLE_C_US (SAMPLE_A_US + INTEGRATION_WIDTH_US)

/* The analog front end is AC coupled around a virtual midpoint. */
#define ADC_MIDPOINT 512u
#define GROUND_LEVEL_DEFAULT 5u  /* wet/variable soil profile from operator guide */
#define SPEED_LEVEL_DEFAULT 10u  /* operator guide: Speed=10 */
#define SENSITIVITY_DEFAULT 15u  /* operator guide: Sensitivity=15 */
#define BASELINE_SHIFT GROUND_LEVEL_DEFAULT
#define IIR_SHIFT 3u
#define FRAME_COUNT 5u
#define ID_MIN 0
#define ID_MAX 99

/* Classifier thresholds are deliberately conservative starting values. */
#define FERROUS_RATIO_X1000 1140L
#define MIN_TARGET_SIGNAL 18L
#define MAX_ADC_DEVIATION 500L
/* Heuristic only: gold cannot be identified with certainty by this PI front end. */
#define GOLD_ID_MIN 35
#define GOLD_ID_MAX 65
#define GOLD_AC_RATIO_MIN_X1000 350L
#define GOLD_AC_RATIO_MAX_X1000 900L
#define STARTUP_SOIL_DELAY_S 3u
#define GROUND_SCAN_FRAMES 64u
#define GROUND_MARGIN 10u

struct eeprom_config {
    uint16_t magic;
    uint16_t pulse_ticks;
    uint16_t delay_a_us;
    uint16_t delay_b_us;
    uint16_t delay_c_us;
    uint16_t iron_ratio_x1000;
    uint16_t target_threshold;
};
struct eeprom_config EEMEM ee_config = {
    0xF338u, PULSE_TICKS, SAMPLE_A_US, SAMPLE_B_US, SAMPLE_C_US,
    FERROUS_RATIO_X1000, MIN_TARGET_SIGNAL
};
static struct eeprom_config cfg;

static volatile uint8_t frame_ready;
static volatile uint16_t frame_number;
static volatile uint16_t pulse_ticks_runtime;
static volatile uint16_t tone_remaining;

static uint16_t baseline = ADC_MIDPOINT;
static uint16_t runtime_target_threshold;
static uint16_t battery_mv;
static uint16_t battery_last_frame;
static uint16_t filtered_a, filtered_b, filtered_c;
static uint16_t a_hist[FRAME_COUNT], b_hist[FRAME_COUNT], c_hist[FRAME_COUNT];
static uint8_t hist_pos;
static int16_t stable_id = -1;
static uint8_t stable_class; /* 0=unknown, 1=ferrous, 2=non-ferrous */
static uint8_t stable_gold;
static uint8_t stable_count;

static inline uint16_t u16_absdiff(uint16_t x, uint16_t y) {
    return x > y ? x - y : y - x;
}

static void lcd_pulse(void) {
    LCD_PORTD |= _BV(LCD_E);
    _delay_us(2);
    LCD_PORTD &= (uint8_t)~_BV(LCD_E);
    _delay_us(40);
}

static void lcd_nibble(uint8_t n) {
    /* D4..D6 are on PORTD; D7 is on PB0 (physical pin 14). */
    if (n & 1u) LCD_PORTD |= _BV(LCD_D4); else LCD_PORTD &= (uint8_t)~_BV(LCD_D4);
    if (n & 2u) LCD_PORTD |= _BV(LCD_D5); else LCD_PORTD &= (uint8_t)~_BV(LCD_D5);
    if (n & 4u) LCD_PORTD |= _BV(LCD_D6); else LCD_PORTD &= (uint8_t)~_BV(LCD_D6);
    if (n & 8u) LCD_PORTB |= _BV(LCD_D7); else LCD_PORTB &= (uint8_t)~_BV(LCD_D7);
    lcd_pulse();
}

static void lcd_write(uint8_t value, bool data) {
    if (data) LCD_PORTD |= (1u << LCD_RS); else LCD_PORTD &= ~(1u << LCD_RS);
    lcd_nibble(value >> 4);
    lcd_nibble(value & 0x0Fu);
}

static void lcd_cmd(uint8_t c) { lcd_write(c, false); }
static void lcd_data(uint8_t c) { lcd_write(c, true); }

static void lcd_init(void) {
    LCD_DDRD |= _BV(LCD_RS) | _BV(LCD_E) | _BV(LCD_D4) |
                _BV(LCD_D5) | _BV(LCD_D6);
    LCD_DDRB |= _BV(LCD_D7);
    LCD_PORTD &= (uint8_t)~(_BV(LCD_RS) | _BV(LCD_E) | _BV(LCD_D4) |
                            _BV(LCD_D5) | _BV(LCD_D6));
    LCD_PORTB &= (uint8_t)~_BV(LCD_D7);
    _delay_ms(40);
    LCD_PORTD &= (uint8_t)~_BV(LCD_RS);
    LCD_PORTD &= (uint8_t)~_BV(LCD_E);
    /* HD44780 power-up sequence, sent as nibbles while still in 8-bit reset. */
    lcd_nibble(3); _delay_ms(5);
    lcd_nibble(3); _delay_us(200);
    lcd_nibble(3); _delay_us(200);
    lcd_nibble(2); _delay_us(200);
    lcd_cmd(0x28); _delay_us(50); /* 4-bit, 2-line, 5x8 */
    lcd_cmd(0x08); _delay_us(50); /* display off */
    lcd_cmd(0x01); _delay_ms(2);  /* clear */
    lcd_cmd(0x06); _delay_us(50); /* increment, no shift */
    lcd_cmd(0x0C); _delay_us(50); /* display on, cursor/blink off */
}

static void lcd_goto(uint8_t row, uint8_t col) {
    lcd_cmd((uint8_t)(0x80u + (row ? 0x40u : 0u) + col));
}

static void lcd_text(const char *s) { while (*s) lcd_data((uint8_t)*s++); }
static void lcd_u16(uint16_t x) {
    char b[6]; uint8_t i = 0;
    if (!x) { lcd_data('0'); return; }
    while (x && i < sizeof(b)) { b[i++] = (char)('0' + (x % 10u)); x /= 10u; }
    while (i) lcd_data((uint8_t)b[--i]);
}
static void lcd_i16(int16_t x) {
    if (x < 0) { lcd_data('-'); x = -x; }
    lcd_u16((uint16_t)x);
}

static void adc_init(void) {
    ADMUX = (1u << REFS0); /* AVCC reference, ADC0 initially */
    ADCSRA = (1u << ADEN) | (1u << ADPS2) | (1u << ADPS1) | (1u << ADPS0);
    DIDR0 = (1u << ADC0D) | (1u << ADC1D);
}

static uint16_t adc_read(uint8_t channel) {
    ADMUX = (uint8_t)((1u << REFS0) | (channel & 0x07u));
    ADCSRA |= (1u << ADSC);
    while (ADCSRA & (1u << ADSC)) {}
    return ADC;
}

static uint16_t battery_read_mv(void) {
    uint32_t sum = 0u;
    /* Discard the first conversion after switching from ADC0 to ADC1. */
    (void)adc_read(ADC_BATTERY);
    for (uint8_t i = 0u; i < BATTERY_AVERAGE_SAMPLES; i++) {
        sum += adc_read(ADC_BATTERY);
    }
    uint16_t average = (uint16_t)((sum + (BATTERY_AVERAGE_SAMPLES / 2u)) /
                                  BATTERY_AVERAGE_SAMPLES);
    uint32_t adc_mv = ((uint32_t)average * ADC_VREF_MV + 511UL) / 1023UL;
    uint32_t input_mv = (adc_mv * (BATTERY_R_TOP_OHM + BATTERY_R_BOTTOM_OHM) +
                         (BATTERY_R_BOTTOM_OHM / 2UL)) / BATTERY_R_BOTTOM_OHM;
    if (input_mv > 65535UL) input_mv = 65535UL;
    /* Leave the ADC multiplexer on the decay channel for the next timed sample. */
    (void)adc_read(ADC_SIGNAL);
    return (uint16_t)input_mv;
}

static void timer1_init(void) {
    TCCR1A = 0;
    TCCR1B = (1u << WGM12) | TIMER1_PRESCALE_BITS;
    OCR1A = FRAME_TICKS;
    OCR1B = PULSE_TICKS;
    TIMSK1 = (1u << OCIE1A) | (1u << OCIE1B);
    TX_DDR |= (1u << TX_BIT);
    TX_PORT &= ~(1u << TX_BIT);
}

ISR(TIMER1_COMPA_vect) {
    TX_PORT |= (1u << TX_BIT);
    OCR1B = pulse_ticks_runtime;
    frame_number++;
    frame_ready = 1u;
}

ISR(TIMER1_COMPB_vect) {
    TX_PORT &= ~(1u << TX_BIT);
}

static void audio_init(void) {
    AUDIO_DDR |= (1u << AUDIO_BIT);
    AUDIO_PORT &= ~(1u << AUDIO_BIT);
}

/* Timer2 audio: separate pitch bands for FE, NF and GOLD? candidates. */
ISR(TIMER2_COMPA_vect) {
    if (tone_remaining) {
        AUDIO_PORT ^= (1u << AUDIO_BIT);
        tone_remaining--;
    } else {
        AUDIO_PORT &= ~(1u << AUDIO_BIT);
        TIMSK2 &= ~(1u << OCIE2A);
    }
}

static void audio_tone(uint16_t frequency, uint8_t duration_ms) {
    if (!frequency || !duration_ms) {
        tone_remaining = 0;
        AUDIO_PORT &= ~(1u << AUDIO_BIT);
        TIMSK2 &= ~(1u << OCIE2A);
        return;
    }
    uint32_t ocr = (F_CPU / (2UL * 64UL * frequency)) - 1UL;
    if (ocr > 255UL) ocr = 255UL;
    OCR2A = (uint8_t)ocr;
    TCCR2A = (1u << WGM21);
    TCCR2B = (1u << CS22); /* /64 */
    tone_remaining = (uint16_t)(((uint32_t)duration_ms * 2UL * frequency) / 1000UL);
    TIMSK2 |= (1u << OCIE2A);
}

static uint16_t median5(uint16_t *v) {
    uint16_t a[FRAME_COUNT];
    for (uint8_t i = 0; i < FRAME_COUNT; i++) a[i] = v[i];
    for (uint8_t i = 1; i < FRAME_COUNT; i++) {
        uint16_t t = a[i]; uint8_t j = i;
        while (j && a[j - 1u] > t) { a[j] = a[j - 1u]; j--; }
        a[j] = t;
    }
    return a[FRAME_COUNT / 2u];
}

static uint16_t magnitude_from_adc(uint16_t raw) {
    uint16_t d = u16_absdiff(raw, baseline);
    return d > MAX_ADC_DEVIATION ? MAX_ADC_DEVIATION : d;
}

static uint16_t sample_after_us(uint16_t delay_us) {
    /* The PDF defines Delay after the TX pulse, not from the frame start. */
    uint16_t pulse_us = (uint16_t)(((uint32_t)pulse_ticks_runtime * 2UL + 2UL) / 5UL);
    uint16_t wait_us = pulse_us + delay_us;
    /* At 20 MHz, this delay is intentionally approximate; verify on scope. */
    while (wait_us >= 8u) { _delay_us(8); wait_us -= 8u; }
    while (wait_us--) _delay_us(1);
    return magnitude_from_adc(adc_read(ADC_SIGNAL));
}

static void update_baseline(uint16_t raw) {
    /* Very slow tracking prevents the ground response from becoming ID. */
    int16_t error = (int16_t)raw - (int16_t)baseline;
    baseline = (uint16_t)((int16_t)baseline + (error >> BASELINE_SHIFT));
}

static int16_t clamp_id(long x) {
    if (x < ID_MIN) return ID_MIN;
    if (x > ID_MAX) return ID_MAX;
    return (int16_t)x;
}

struct classification { int16_t id; uint8_t cls; uint8_t gold; uint16_t strength; };

static struct classification classify(uint16_t a, uint16_t b, uint16_t c) {
    struct classification r;
    uint16_t strength = a + b + c;
    long denominator = (long)b + 1L;
    /* The ID is a normalized decay-shape index, not raw amplitude. */
    long id = ((long)c * 70L + (long)a * 30L) * 99L / (denominator * 100L);
    if (id < 0) id = 0;
    r.id = clamp_id(id);
    r.strength = strength;
    r.gold = 0u;
    if (strength < runtime_target_threshold) r.cls = 0;
    else {
        long ratio = ((long)a * 1000L) / denominator;
        r.cls = ratio < cfg.iron_ratio_x1000 ? 1u : 2u;
        /* GOLD? means a stable non-ferrous shape in a calibrated range. */
        long ac_ratio = ((long)a * 1000L) / ((long)c + 1L);
        if (r.cls == 2u && r.id >= GOLD_ID_MIN && r.id <= GOLD_ID_MAX &&
            ac_ratio >= GOLD_AC_RATIO_MIN_X1000 && ac_ratio <= GOLD_AC_RATIO_MAX_X1000)
            r.gold = 1u;
    }
    return r;
}

static void stabilize(struct classification x) {
    if (x.cls == 0u) {
        stable_count = stable_count > 0u ? stable_count - 1u : 0u;
        if (!stable_count) { stable_id = -1; stable_class = 0; stable_gold = 0; }
        return;
    }
    if (stable_class != x.cls || stable_id < 0 || u16_absdiff((uint16_t)stable_id, (uint16_t)x.id) > 12u) {
        stable_id = x.id;
        stable_class = x.cls;
        stable_gold = x.gold;
        stable_count = 1u;
    } else {
        stable_id += (x.id - stable_id) >> IIR_SHIFT;
        stable_gold = (stable_gold && x.gold) ? 1u : 0u;
        if (stable_count < 20u) stable_count++;
    }
}

static void show_status(struct classification x, uint16_t a, uint16_t b, uint16_t c) {
    (void)a; (void)b; (void)c;
    lcd_goto(0, 0); lcd_text("ID:");
    if (stable_id < 0) lcd_text("--"); else lcd_i16(stable_id);
    lcd_text(" ");
    if (stable_class == 1u) lcd_text("FE ");
    else if (stable_class == 2u && stable_gold) lcd_text("GOLD");
    else if (stable_class == 2u) lcd_text("NF ");
    else lcd_text("-- ");
    lcd_text("S:"); lcd_u16(x.strength);
    lcd_goto(1, 0); lcd_text("BAT:");
    lcd_u16((uint16_t)(battery_mv / 1000u));
    lcd_data('.');
    lcd_data((uint8_t)('0' + ((battery_mv % 1000u) / 100u)));
    lcd_data('V');
    lcd_text(" S:"); lcd_u16(x.strength);
    lcd_text("    ");
}

static void audio_for_result(struct classification x) {
    /* Require several agreeing frames; do not make audio chatter with the ID. */
    if (x.cls == 0u || stable_count < 4u) {
        if (x.cls == 0u) audio_tone(0, 0);
        return;
    }
    if ((frame_number % 20u) != 0u) return; /* at most one chirp per 100 ms */
    if (stable_class == 1u) audio_tone(650u, 35u);
    else if (stable_gold) audio_tone(1900u, 55u);
    else audio_tone(1250u, 45u);
}

static void keys_init(void) {
    DDRB &= ~(1u << KEY_OK);
    PORTB |= (1u << KEY_OK);
    DDRC &= ~((1u << KEY_LEFT) | (1u << KEY_UP) | (1u << KEY_RIGHT) | (1u << KEY_DOWN));
    PORTC |= (1u << KEY_LEFT) | (1u << KEY_UP) | (1u << KEY_RIGHT) | (1u << KEY_DOWN);
}

static uint8_t key_pressed(void) {
    if (!(PINB & (1u << KEY_OK))) return 1u;
    if (!(PINC & (1u << KEY_LEFT))) return 2u;
    if (!(PINC & (1u << KEY_UP))) return 3u;
    if (!(PINC & (1u << KEY_RIGHT))) return 4u;
    if (!(PINC & (1u << KEY_DOWN))) return 5u;
    return 0u;
}

static void load_config(void) {
    eeprom_read_block(&cfg, &ee_config, sizeof(cfg));
    if (cfg.magic != 0xF338u || cfg.pulse_ticks < 100u || cfg.pulse_ticks > 1500u ||
        cfg.delay_a_us >= cfg.delay_b_us || cfg.delay_b_us >= cfg.delay_c_us ||
        cfg.iron_ratio_x1000 < 500u || cfg.iron_ratio_x1000 > 2000u) {
        cfg.magic = 0xF338u; cfg.pulse_ticks = PULSE_TICKS;
        cfg.delay_a_us = SAMPLE_A_US; cfg.delay_b_us = SAMPLE_B_US;
        cfg.delay_c_us = SAMPLE_C_US; cfg.iron_ratio_x1000 = FERROUS_RATIO_X1000;
        cfg.target_threshold = MIN_TARGET_SIGNAL;
        eeprom_update_block(&cfg, &ee_config, sizeof(cfg));
    }
    pulse_ticks_runtime = cfg.pulse_ticks;
}

static void wait_for_frame(void) {
    while (!frame_ready) {}
    frame_ready = 0u;
}

/*
 * Learn the local soil/noise floor. The coil must remain still and clear of
 * targets; contaminated metal lying under the coil will otherwise be learned
 * as part of the background and intentionally suppressed.
 */
static void calibrate_ground(uint8_t show_countdown) {
    uint32_t raw_sum = 0;
    uint32_t signal_sum = 0;
    uint16_t signal_max = 0;
    lcd_cmd(0x01); _delay_ms(2);
    lcd_text("Lift coil clear");
    if (show_countdown) {
        for (uint8_t s = STARTUP_SOIL_DELAY_S; s > 0u; s--) {
            lcd_goto(1, 0); lcd_text("Starting "); lcd_data((uint8_t)('0' + s)); lcd_text("       ");
            _delay_ms(1000);
        }
    } else {
        lcd_goto(1, 0); lcd_text("Hold still...   ");
        _delay_ms(700);
    }

    /* First estimate the AC midpoint used by the existing magnitude path. */
    for (uint8_t i = 0; i < 32u; i++) {
        raw_sum += adc_read(ADC_SIGNAL);
        _delay_ms(2);
    }
    baseline = (uint16_t)(raw_sum / 32u);

    lcd_cmd(0x01); _delay_ms(2); lcd_text("Learning soil");
    for (uint8_t i = 0; i < GROUND_SCAN_FRAMES; i++) {
        wait_for_frame();
        uint16_t a = sample_after_us(cfg.delay_a_us);
        uint16_t b = sample_after_us(cfg.delay_b_us);
        uint16_t c = sample_after_us(cfg.delay_c_us);
        uint16_t strength = a + b + c;
        signal_sum += strength;
        if (strength > signal_max) signal_max = strength;
        lcd_goto(1, 0); lcd_text("Frames "); lcd_u16((uint16_t)i + 1u); lcd_text("/64     ");
    }
    uint16_t mean = (uint16_t)(signal_sum / GROUND_SCAN_FRAMES);
    /* Mean plus margin and half the observed spread rejects soil excursions. */
    uint16_t spread_margin = (uint16_t)((signal_max > mean) ? ((signal_max - mean) / 2u) : 0u);
    runtime_target_threshold = mean + spread_margin + GROUND_MARGIN;
    if (runtime_target_threshold < cfg.target_threshold) runtime_target_threshold = cfg.target_threshold;
    lcd_cmd(0x01); _delay_ms(2); lcd_text("Soil learned");
    lcd_goto(1, 0); lcd_text("Noise="); lcd_u16(runtime_target_threshold); lcd_text("       ");
    _delay_ms(900);
}

int main(void) {
    cli();
    load_config();
    lcd_init(); adc_init(); audio_init(); keys_init(); timer1_init();
    for (uint8_t i = 0; i < FRAME_COUNT; i++) a_hist[i] = b_hist[i] = c_hist[i] = 0;
    sei();
    runtime_target_threshold = cfg.target_threshold;
    calibrate_ground(1u);
    battery_mv = battery_read_mv();
    lcd_cmd(0x01); _delay_ms(2);
    lcd_text("FelezJoo EXP"); lcd_goto(1, 0); lcd_text("20MHz ID/FE");
    _delay_ms(1000); audio_tone(1000u, 70u);

    uint16_t last_frame = 0;
    for (;;) {
        if (key_pressed() == 1u) { calibrate_ground(0u); while (key_pressed()) _delay_ms(20); }
        if (!frame_ready || last_frame == frame_number) continue;
        frame_ready = 0u; last_frame = frame_number;

        /* Do not adapt the baseline while a strong target is present. */
        uint16_t a = sample_after_us(cfg.delay_a_us);
        uint16_t b = sample_after_us(cfg.delay_b_us);
        uint16_t c = sample_after_us(cfg.delay_c_us);
        if ((uint16_t)(frame_number - battery_last_frame) >= BATTERY_UPDATE_FRAMES) {
            battery_mv = battery_read_mv();
            battery_last_frame = frame_number;
        }
        if (a < runtime_target_threshold && b < runtime_target_threshold && c < runtime_target_threshold) {
            update_baseline(adc_read(ADC_SIGNAL));
        }
        a_hist[hist_pos] = a; b_hist[hist_pos] = b; c_hist[hist_pos] = c;
        hist_pos = (hist_pos + 1u) % FRAME_COUNT;
        uint16_t ma = median5(a_hist), mb = median5(b_hist), mc = median5(c_hist);
        filtered_a += (ma - filtered_a) >> IIR_SHIFT;
        filtered_b += (mb - filtered_b) >> IIR_SHIFT;
        filtered_c += (mc - filtered_c) >> IIR_SHIFT;
        struct classification result = classify(filtered_a, filtered_b, filtered_c);
        stabilize(result);
        show_status(result, filtered_a, filtered_b, filtered_c);
        audio_for_result(result);
    }
}
