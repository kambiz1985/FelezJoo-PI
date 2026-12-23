/*
 * x3clone v16.20-equivalent firmware  (ATmega328P @ 20 MHz, avr-libc only)
 *
 * Implements the pipeline proven by 15 sessions of runtime tracing of the
 * x3 3.35 image (see firmware/x3clone/CLASSIFIER_SPEC.md).  Claims are tagged
 * [P] proven / [E] empirical / [U] unknown, matching that document.
 *
 *   sample -> baseline subtract -> 20-phase tables -> 32-bit accumulate
 *          -> integer isqrt -> A,B,C -> ID = min(trunc(100*A/B), 99)
 *
 * NOT modelled: the ADC-to-accumulator link (open in the spec) and the FE
 * transform.  FE is shown raw/10 with sign as a placeholder [E].
 */

#include <avr/io.h>
#include <avr/eeprom.h>
#include <avr/pgmspace.h>
#include <util/delay.h>
#include <stdint.h>
#include <string.h>

/* ---------------------------------------------------------------- pins --- */
#define COIL_SENSE_BIT  PC5
#define KEY_UP_BIT      PC2
#define KEY_DOWN_BIT    PC4
#define KEY_LEFT_BIT    PC0
#define KEY_RIGHT_BIT   PC1

#define GATE_DDR        DDRB
#define GATE_PORT       PORTB
#define GATE_BIT        PB2          /* MOSFET gate via BS170 inverter */

#define LCD_DDR         DDRB
#define LCD_PORT        PORTB
#define LCD_RS          PB4
#define LCD_EN          PB5
/* LCD D4..D7 on PB0..PB3.  PB2 is shared with the gate: the gate is only
 * asserted during the pulse window, and lcd_nibble() forces PB2 low so LCD
 * traffic can never fire the coil.  Documented workaround for the shared pin. */

/* --------------------------------------------------------------- timing --- */
#define PULSE_US        160u         /* [P] */
#define SAMPLE_US       21u          /* [P] 21.4 us per conversion slot */
#define FRAME_US        4995u        /* [P] */
#define PHASES          20u          /* [P] */
#define CONV_PER_PHASE  7u           /* [P] */
#define LCD_CHAR_US     1600u        /* [P] 1.6 ms per character */

/* ------------------------------------------------------------ constants --- */
#define GATE_MAX        1500u        /* [P] 0x05DC: diff must be < this */
#define R16_ALERT       7u           /* [P] alert iff sum > thr + 7 */
#define FE_LO           25u          /* [E] empirical class band */
#define FE_HI           75u          /* [E] */

/* EEPROM layout [P] */
#define EE_PULSE        0x00
#define EE_PERIOD       0x02
#define EE_SENS         0x04
#define EE_DELAY        0x06
#define EE_ECHO         0x08
#define EE_BLANK        0x09
#define EE_COILERR      0x0A
#define EE_THRBASE      0x0B

/* --------------------------------------------------------------- state --- */
static uint16_t tbl[3][PHASES];      /* [P] ch1/ch2/ch3 phase tables */
static uint16_t base[3];             /* [P] 0x0541/0x0543/0x0545 baselines */
static uint32_t acc[3];              /* [P] 32-bit accumulators */
static uint16_t A, B, C;             /* [P] 0x03EF / 0x03F1 / 0x03F5 */
static uint16_t id_val;
static uint16_t mag_val;
static uint16_t fe_raw;

static uint16_t cfg_pulse, cfg_period, cfg_sens, cfg_delay;
static uint8_t  cfg_echo, cfg_coilerr;
static uint16_t cfg_thrbase;
static uint16_t thr;
static uint8_t  hit_frames;

/* --------------------------------------------------------------- isqrt --- */
#include "x3core.h"

/* ----------------------------------------------------------------- ADC --- */
/* [P] matches 0x44d8..0x44ea: start ADSC, poll until clear, read ADCL:ADCH. */
static uint16_t adc_read(void)
{
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC)) { }
    uint8_t lo = ADCL;
    uint8_t hi = ADCH;
    return (uint16_t)(lo | ((uint16_t)hi << 8));
}

static void adc_init(void)
{
    ADMUX  = 0x40;                    /* [P] REFS0, channel 0 */
    ADCSRA = (1 << ADEN) | 0x07;      /* /128 prescaler */
    (void)adc_read();
}

/* --------------------------------------------------------- acquisition --- */
/* [P] one phase: sample, subtract baseline, gate to 0 < d < 1500. */
static void sample_phase(uint8_t ph)
{
    for (uint8_t ch = 0; ch < 3; ch++) {
        uint16_t s = adc_read();
        _delay_us(SAMPLE_US);
        int16_t d = (int16_t)s - (int16_t)base[ch];
        if (d > 0 && d < (int16_t)GATE_MAX)
            tbl[ch][ph] = (uint16_t)d;   /* [P] 0x2ec2 / 0x2ec8 gate */
        else
            tbl[ch][ph] = 0;
    }
}

/* [P] 20-phase accumulate -> 32-bit sums -> isqrt -> A,B,C */
static void accumulate_phases(void)
{
    for (uint8_t ch = 0; ch < 3; ch++) acc[ch] = 0;
    for (uint8_t ph = 0; ph < PHASES; ph++) {
        for (uint8_t ch = 0; ch < 3; ch++) {
            uint32_t v = tbl[ch][ph];
            acc[ch] += v * v;          /* [P] 0x50c4 accumulate */
        }
    }
    /* [P] A = ch1, B = ch2, C = ch3, each isqrt of its 32-bit sum */
    A = isqrt32(acc[0]);
    B = isqrt32(acc[1]);
    C = isqrt32(acc[2]);
}

/* ----------------------------------------------------------------- LCD --- */
static void lcd_strobe(void)
{
    LCD_PORT |= (1 << LCD_EN);
    _delay_us(2);
    LCD_PORT &= ~(1 << LCD_EN);
    _delay_us(50);
}

static void lcd_nibble(uint8_t n)
{
    uint8_t v = (uint8_t)((LCD_PORT & ~0x0Fu) | (n & 0x0Fu));
    v &= (uint8_t)~(1 << GATE_BIT);      /* never fire the coil from the bus */
    LCD_PORT = v;
    lcd_strobe();
}

static void lcd_byte(uint8_t b, uint8_t rs)
{
    if (rs) LCD_PORT |= (1 << LCD_RS); else LCD_PORT &= ~(1 << LCD_RS);
    lcd_nibble((uint8_t)(b >> 4));
    lcd_nibble((uint8_t)(b & 0x0F));
    _delay_us(LCD_CHAR_US);              /* [P] 1.6 ms pacing */
}

static void lcd_cmd(uint8_t c) { lcd_byte(c, 0); }
static void lcd_chr(char c)    { lcd_byte((uint8_t)c, 1); }

static void lcd_init(void)
{
    LCD_DDR |= 0x0F | (1 << LCD_RS) | (1 << LCD_EN);
    _delay_ms(50);
    lcd_nibble(0x03); _delay_ms(5);
    lcd_nibble(0x03); _delay_us(150);
    lcd_nibble(0x03); _delay_us(150);
    lcd_nibble(0x02);                    /* 4-bit */
    lcd_cmd(0x28); lcd_cmd(0x0C); lcd_cmd(0x06); lcd_cmd(0x01);
    _delay_ms(2);
}

static void lcd_goto(uint8_t row, uint8_t col)
{
    lcd_cmd((uint8_t)(0x80 | (row ? 0x40 : 0x00) | col));
}

static void lcd_str(const char *s)
{
    while (*s) lcd_chr(*s++);
}

static void lcd_str_pad(const char *s, uint8_t n)
{
    uint8_t i = 0;
    while (i < n && s[i]) { lcd_chr(s[i]); i++; }
    while (i < n) { lcd_chr(' '); i++; }
}

/* 3-digit right aligned */
static void lcd_u3(uint16_t v)
{
    char b[4];
    if (v > 999) v = 999;
    b[0] = (char)('0' + (v / 100));
    b[1] = (char)('0' + ((v / 10) % 10));
    b[2] = (char)('0' + (v % 10));
    b[3] = 0;
    lcd_str(b);
}

/* ---------------------------------------------------------------- keys --- */
#define KEY_NONE 0
#define KEY_UP   1
#define KEY_DOWN 2
#define KEY_LEFT 3
#define KEY_RIGHT 4

static uint8_t key_raw(void)
{
    if (!(PINC & (1 << KEY_UP_BIT)))    return KEY_UP;
    if (!(PINC & (1 << KEY_DOWN_BIT)))  return KEY_DOWN;
    if (!(PINC & (1 << KEY_LEFT_BIT)))  return KEY_LEFT;
    if (!(PINC & (1 << KEY_RIGHT_BIT))) return KEY_RIGHT;
    return KEY_NONE;
}

/* debounce + auto-repeat for LEFT/RIGHT */
static uint8_t key_scan(void)
{
    static uint8_t last = KEY_NONE, rep = 0;
    uint8_t k = key_raw();
    if (k != last) { last = k; rep = 0; return k; }
    if (k == KEY_LEFT || k == KEY_RIGHT) {
        if (++rep >= 40) { rep = 30; return k; }   /* ~auto-repeat */
    }
    return KEY_NONE;
}

/* -------------------------------------------------------------- EEPROM --- */
static uint16_t ee_rd16(uint8_t a)
{
    return eeprom_read_word((const uint16_t *)(uintptr_t)a);
}
static void ee_wr16(uint8_t a, uint16_t v)
{
    eeprom_write_word((uint16_t *)(uintptr_t)a, v);
}

static void cfg_defaults(void)
{
    cfg_pulse = 160; cfg_period = 4995; cfg_sens = 8; cfg_delay = 0;
    cfg_echo = 0; cfg_coilerr = 0; cfg_thrbase = 300;
}

static void cfg_load(void)
{
    cfg_pulse   = ee_rd16(EE_PULSE);
    cfg_period  = ee_rd16(EE_PERIOD);
    cfg_sens    = ee_rd16(EE_SENS);
    cfg_delay   = ee_rd16(EE_DELAY);
    cfg_echo    = eeprom_read_byte((const uint8_t *)EE_ECHO);
    cfg_coilerr = eeprom_read_byte((const uint8_t *)EE_COILERR);
    cfg_thrbase = ee_rd16(EE_THRBASE);
    if (cfg_pulse == 0xFFFF && cfg_period == 0xFFFF) cfg_defaults();
    if (cfg_pulse  == 0xFFFF) cfg_pulse  = 160;
    if (cfg_period == 0xFFFF) cfg_period = 4995;
    if (cfg_sens   == 0xFFFF) cfg_sens   = 8;
    if (cfg_thrbase == 0xFFFF) cfg_thrbase = 300;
    thr = cfg_thrbase;
}

static void cfg_save(void)
{
    ee_wr16(EE_PULSE, cfg_pulse);
    ee_wr16(EE_PERIOD, cfg_period);
    ee_wr16(EE_SENS, cfg_sens);
    ee_wr16(EE_DELAY, cfg_delay);
    eeprom_write_byte((uint8_t *)EE_ECHO, cfg_echo);
    eeprom_write_byte((uint8_t *)EE_COILERR, cfg_coilerr);
    ee_wr16(EE_THRBASE, cfg_thrbase);
}

/* ---------------------------------------------------------------- menu --- */
#define MENU_ROWS 13
static const char k_row[MENU_ROWS][4] PROGMEM = {
    "PLS", "PER", "SEN", "DLY", "ECH", "THR", "THB",
    "CON", "BL ", "AUD", "COI", "DBG", "EXT"
};

static uint8_t menu_sel;
static uint8_t menu_open;

static uint16_t row_value(uint8_t r)
{
    switch (r) {
    case 0: return cfg_pulse;
    case 1: return cfg_period;
    case 2: return cfg_sens;
    case 3: return cfg_delay;
    case 4: return cfg_echo;
    case 5: return thr;
    case 6: return cfg_thrbase;
    case 7: return 7;
    case 8: return 7;
    case 9: return 1;
    case 10: return cfg_coilerr;
    case 11: return mag_val;
    default: return 0;
    }
}

static void row_set(uint8_t r, int8_t dir)
{
    int16_t v = (int16_t)row_value(r);
    switch (r) {
    case 0: v += dir * 5;   if (v < 20) v = 20;   if (v > 400) v = 400;  cfg_pulse = (uint16_t)v; break;
    case 1: v += dir * 50;  if (v < 1000) v = 1000; if (v > 20000) v = 20000; cfg_period = (uint16_t)v; break;
    case 2: v += dir;       if (v < 1) v = 1;     if (v > 99) v = 99;    cfg_sens = (uint16_t)v; break;
    case 3: v += dir;       if (v < 0) v = 0;     if (v > 99) v = 99;    cfg_delay = (uint16_t)v; break;
    case 4: v += dir;       if (v < 0) v = 0;     if (v > 20) v = 20;    cfg_echo = (uint8_t)v; break;
    case 5: v += dir * 10;  if (v < 0) v = 0;     if (v > 999) v = 999;  thr = (uint16_t)v; break;
    case 6: v += dir * 10;  if (v < 0) v = 0;     if (v > 999) v = 999;  cfg_thrbase = (uint16_t)v; thr = cfg_thrbase; break;
    case 10: v += dir;      if (v < 0) v = 0;     if (v > 1) v = 1;      cfg_coilerr = (uint8_t)v; break;
    default: break;
    }
}

static void menu_draw(void)
{
    char lbl[4];
    memcpy_P(lbl, k_row[menu_sel], 3);
    lbl[3] = 0;
    lcd_goto(0, 0);
    lcd_str_pad("MENU ", 6);
    lcd_str_pad(lbl, 3);
    lcd_goto(0, 11);
    lcd_u3((uint16_t)(menu_sel + 1));
    lcd_goto(1, 0);
    lcd_str_pad("VAL ", 4);
    lcd_u3(row_value(menu_sel));
    lcd_goto(1, 9);
    lcd_str_pad("    ", 4);
}

/* --------------------------------------------------------------- screen --- */
static void screen_main(void)
{
    lcd_goto(0, 0);
    lcd_str("ID:");
    lcd_u3(id_val);
    lcd_goto(0, 7);
    /* [E] class band: 25 <= ID <= 75 -> FE, else NON-FE.  Not a proven path. */
    if (id_val >= FE_LO && id_val <= FE_HI) lcd_str_pad("FE", 3);
    else                                   lcd_str_pad("NON-FE", 6);

    lcd_goto(0, 13);
    /* [E] FE placeholder: raw cell / 10 with sign.  Transform not proven. */
    lcd_chr('-');
    lcd_u3((uint16_t)(fe_raw / 10u));

    lcd_goto(1, 0);
    lcd_str_pad("MAG", 3);
    lcd_goto(1, 4);
    lcd_u3(mag_val);
}

/* ---------------------------------------------------------------- frame --- */
static void fire_pulse(void)
{
    GATE_PORT |= (1 << GATE_BIT);
    _delay_us(PULSE_US);
    GATE_PORT &= ~(1 << GATE_BIT);
}

static void run_frame(void)
{
    fire_pulse();
    for (uint8_t ph = 0; ph < PHASES; ph++) {
        for (uint8_t c = 0; c < CONV_PER_PHASE; c++) (void)adc_read();
        sample_phase(ph);
    }
    accumulate_phases();
    id_val  = compute_id(A, B);
    mag_val = compute_magnitude((uint16_t)((A + B + C) / 3u), thr);
    (void)detect((uint16_t)((A + B + C) / 3u), thr, &hit_frames);
}

/* ----------------------------------------------------------------- main --- */
int main(void)
{
    GATE_DDR |= (1 << GATE_BIT);
    GATE_PORT &= ~(1 << GATE_BIT);
    DDRC &= (uint8_t)~((1 << KEY_UP_BIT) | (1 << KEY_DOWN_BIT) |
                       (1 << KEY_LEFT_BIT) | (1 << KEY_RIGHT_BIT) | (1 << COIL_SENSE_BIT));
    PORTC |= (1 << KEY_UP_BIT) | (1 << KEY_DOWN_BIT) |
             (1 << KEY_LEFT_BIT) | (1 << KEY_RIGHT_BIT);

    adc_init();
    lcd_init();
    cfg_load();

    base[0] = base[1] = base[2] = cfg_thrbase;
    fe_raw = 0;
    hit_frames = 0;

    for (;;) {
        uint8_t k = key_scan();

        if (k == KEY_UP && !menu_open) {
            menu_open = 1; menu_sel = 0; menu_draw();
            continue;
        }
        if (menu_open) {
            if (k == KEY_UP)   { menu_sel = (uint8_t)((menu_sel + 1) % MENU_ROWS); menu_draw(); }
            if (k == KEY_DOWN) { menu_sel = (uint8_t)((menu_sel + MENU_ROWS - 1) % MENU_ROWS); menu_draw(); }
            if (k == KEY_LEFT)  { row_set(menu_sel, -1); menu_draw(); }
            if (k == KEY_RIGHT) { row_set(menu_sel, +1); menu_draw(); }
            if (menu_sel == MENU_ROWS - 1 && k == KEY_DOWN) {
                cfg_save(); menu_open = 0;
            }
            continue;
        }

        run_frame();
        screen_main();
        _delay_ms(2);
    }
}
