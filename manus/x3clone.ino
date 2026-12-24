/*
 * FelezJoo PI — x3 3.35 FULL behavioural clone
 * ============================================
 * Target : ATmega328P-PU, 20 MHz external crystal (Y1), 5 V.
 * Build  : avr-gcc -mmcu=atmega328p -DF_CPU=20000000UL -Os   (see build.sh)
 *
 * Reconstructed from the read-only original image
 *   firmware/x3fix/x3_reference/x3_335_firmware_full.hex
 * and its disassembly x3_annotated.lst.  No BASCOM source was used.
 * Every address in the comments refers to that listing.
 *
 * Layout of this file
 *   1  strings                       (flash, exact bytes from the image)
 *   2  configuration + EEPROM        (map in EEPROM_MAP.md)
 *   3  LCD driver (HD44780, 4-bit)   (PROVEN 0x4760/0x477A/0x478A/0x4858)
 *   4  keys                          (PROVEN 0x0DE8/0x127A/0x1404)
 *   5  PWM + buzzer                  (PROVEN 0x23BC/0x1F74)
 *   6  ADC + delay primitives        (PROVEN 0x0698/0x0964)
 *   7  acquisition pass 1 / pass 2   (PROVEN 0x0858/0x26E6)
 *   8  coil check + auto delay       (PROVEN 0x0BCC/0x0D1A)
 *   9  detection                     (structure PROVEN 0x2AEA, coefficients INFERRED)
 *  10  UI: splash, delay, main, menu, sensitivity, password
 *  11  setup / loop
 */

#include <avr/io.h>
#include <avr/eeprom.h>
#include <avr/pgmspace.h>
#include <util/delay.h>
#include <stdint.h>
#include <string.h>

#ifndef F_CPU
#define F_CPU 20000000UL
#endif

/* ===================================================================== */
/* 1. strings — copied byte for byte out of the original image            */
/* ===================================================================== */

static const char S_BANNER1[] PROGMEM = "[METALLDETECTOR]";
static const char S_BANNER2[] PROGMEM = "<<<<<<START>>>>>>";
static const char S_DELAY[]   PROGMEM = "     Delay:";
static const char S_COILERR[] PROGMEM = "Coil Error !";
static const char S_COILERR2[] PROGMEM = "Coil Error";
static const char S_BALANCE[] PROGMEM = "Balancing";
static const char S_SEEK[]    PROGMEM = "_";
static const char S_LOWBAT[]  PROGMEM = "Low Battery";
static const char S_SENS[]    PROGMEM = "  Sensitivity:";
static const char S_IDNONFE[] PROGMEM = "ID:%u NON-FE:%d";
static const char S_OLDPASS[] PROGMEM = " Old Password :";
static const char S_NEWPASS[] PROGMEM = " New Password :";
static const char S_CONFPASS[] PROGMEM = "Confirm Password";
static const char S_WRONGPASS[] PROGMEM = "Wrong Password !";
static const char S_OFF[]     PROGMEM = "OFF";
static const char S_ON[]      PROGMEM = "ON";
static const char S_ABOUT[]   PROGMEM = "<!>";

/* 13 menu rows, 15 characters each (flash 0x02FC .. 0x0396) */
static const char MENU_NAMES[13][16] PROGMEM = {
  "Frequency      ", "Pulse Width    ", "Delay          ", "Integ.W        ",
  "Ground         ", "Speed          ", "Iron Reject    ", "BackLight      ",
  "Contrast       ", "Volume         ", "Tone           ", "Password       ",
  "About          "
};

/* 9 custom glyphs, flash 0x0004..0x004B (PROVEN) */
static const uint8_t GLYPHS[9][8] PROGMEM = {
  {0x08,0x0C,0x1E,0x1F,0x1E,0x0C,0x08,0x00},
  {0x00,0x00,0x00,0x00,0x00,0x00,0x03,0x1F},
  {0x00,0x00,0x00,0x00,0x00,0x03,0x1F,0x1F},
  {0x00,0x00,0x00,0x00,0x03,0x1F,0x1F,0x1F},
  {0x00,0x00,0x00,0x03,0x1F,0x1F,0x1F,0x1F},
  {0x00,0x00,0x03,0x1F,0x1F,0x1F,0x1F,0x1F},
  {0x00,0x03,0x1F,0x1F,0x1F,0x1F,0x1F,0x1F},
  {0x03,0x1F,0x1F,0x1F,0x1F,0x1F,0x1F,0x1F},
  {0x02,0x05,0x04,0x04,0x04,0x14,0x08,0x00}
};

/* ===================================================================== */
/* 2. configuration + EEPROM                                             */
/* ===================================================================== */

#define EE_FREQ     0x0000
#define EE_PULSE    0x0002
#define EE_MARKER   0x0004
#define EE_BACKLIGHT 0x0006
#define EE_VOLUME   0x0007
#define EE_CONTRAST 0x0008
#define EE_DELAY    0x0009
#define EE_TONE     0x000A
#define EE_INTEGW   0x000B
#define EE_GROUND   0x000C
#define EE_SPEED    0x000D
#define EE_IRON     0x000E
#define EE_SENS     0x000F
#define EE_PASSWORD 0x0010   /* 16 bytes */
#define EE_FULLMARK 0x03E8

struct Cfg {
  uint16_t freq;      /* 35..999 Hz    */
  uint16_t pulse;     /* 100..500 us   */
  uint8_t  backlight; /* 0..10         */
  uint8_t  volume;    /* 0..10         */
  uint8_t  contrast;  /* 0..30         */
  uint8_t  delay;     /* 0..98         */
  uint8_t  tone;      /* 1..12         */
  uint8_t  integw;    /* 10..98        */
  uint8_t  ground;    /* 0..10         */
  uint8_t  speed;     /* 1..10         */
  uint8_t  iron;      /* 0..30         */
  uint8_t  sens;      /* 1..20         */
};
static Cfg cfg;
static uint8_t pwSeq[16];        /* 16-key history for the password flow */

static uint8_t inRange8(uint8_t v, uint8_t lo, uint8_t hi) { return v >= lo && v <= hi; }

static void cfgLoad(void)
{
  cfg.freq      = eeprom_read_word((const uint16_t *)EE_FREQ);
  cfg.pulse     = eeprom_read_word((const uint16_t *)EE_PULSE);
  cfg.backlight = eeprom_read_byte((const uint8_t *)EE_BACKLIGHT);
  cfg.volume    = eeprom_read_byte((const uint8_t *)EE_VOLUME);
  cfg.contrast  = eeprom_read_byte((const uint8_t *)EE_CONTRAST);
  cfg.delay     = eeprom_read_byte((const uint8_t *)EE_DELAY);
  cfg.tone      = eeprom_read_byte((const uint8_t *)EE_TONE);
  cfg.integw    = eeprom_read_byte((const uint8_t *)EE_INTEGW);
  cfg.ground    = eeprom_read_byte((const uint8_t *)EE_GROUND);
  cfg.speed     = eeprom_read_byte((const uint8_t *)EE_SPEED);
  cfg.iron      = eeprom_read_byte((const uint8_t *)EE_IRON);
  cfg.sens      = eeprom_read_byte((const uint8_t *)EE_SENS);

  /* PROVEN(0x20A0..0x22E0): every cell is range-checked; a blank or
     out-of-range cell falls back to the factory value.  */
  if (cfg.freq  < 35 || cfg.freq  > 999) cfg.freq  = 200;
  if (cfg.pulse < 100 || cfg.pulse > 500) cfg.pulse = 160;
  if (!inRange8(cfg.backlight, 0, 10)) cfg.backlight = 5;
  if (!inRange8(cfg.volume,    0, 10)) cfg.volume    = 2;
  if (!inRange8(cfg.contrast,  0, 30)) cfg.contrast  = 17;
  if (!inRange8(cfg.delay,     0, 98)) cfg.delay     = 20;
  if (!inRange8(cfg.tone,      1, 12)) cfg.tone      = 10;
  if (!inRange8(cfg.integw,   10, 98)) cfg.integw    = 44;
  if (!inRange8(cfg.ground,    0, 10)) cfg.ground    = 5;
  if (!inRange8(cfg.speed,     1, 10)) cfg.speed     = 7;
  if (!inRange8(cfg.iron,      0, 30)) cfg.iron      = 14;
  if (!inRange8(cfg.sens,      1, 20)) cfg.sens      = 15;
  if (cfg.delay + 12 > 110) cfg.delay = 98;
  if (cfg.integw > 110 - cfg.delay) cfg.integw = 110 - cfg.delay;

  for (uint8_t i = 0; i < 16; i++) pwSeq[i] = eeprom_read_byte((const uint8_t *)(EE_PASSWORD + i));
}

static void cfgSave(void)
{
  eeprom_update_word((uint16_t *)EE_FREQ,  cfg.freq);
  eeprom_update_word((uint16_t *)EE_PULSE, cfg.pulse);
  eeprom_update_byte((uint8_t *)EE_BACKLIGHT, cfg.backlight);
  eeprom_update_byte((uint8_t *)EE_VOLUME,    cfg.volume);
  eeprom_update_byte((uint8_t *)EE_CONTRAST,  cfg.contrast);
  eeprom_update_byte((uint8_t *)EE_DELAY,     cfg.delay);
  eeprom_update_byte((uint8_t *)EE_TONE,      cfg.tone);
  eeprom_update_byte((uint8_t *)EE_INTEGW,    cfg.integw);
  eeprom_update_byte((uint8_t *)EE_GROUND,    cfg.ground);
  eeprom_update_byte((uint8_t *)EE_SPEED,     cfg.speed);
  eeprom_update_byte((uint8_t *)EE_IRON,      cfg.iron);
  eeprom_update_byte((uint8_t *)EE_SENS,      cfg.sens);
}

/* ===================================================================== */
/* 3. LCD driver — HD44780 4-bit, RS=PD0 E=PD1 D4..D6=PD2..PD4 D7=PB0    */
/* ===================================================================== */

#define LCD_RS_BIT 0
#define LCD_E_BIT  1
#define LCD_D4_BIT 2
#define LCD_D5_BIT 3
#define LCD_D6_BIT 4
#define LCD_D7_BIT 0    /* PORTB */

/* The original paces putchar at ~1.6 ms per character (PROVEN 0x47D4), which
 * would cost ~50 ms per frame if every cell were rewritten.  It therefore only
 * sends the cells whose content changed; mirror that with a shadow copy so the
 * frame budget stays inside the pulse train. */
static char lcdShadow[2][17];

static inline void lcdStrobe(void) { _delay_us(1); PORTD |= (1 << LCD_E_BIT); _delay_us(1); PORTD &= ~(1 << LCD_E_BIT); _delay_us(1); }

static void lcdNibble(uint8_t nib)
{
  PORTD = (PORTD & ~((1 << LCD_D4_BIT) | (1 << LCD_D5_BIT) | (1 << LCD_D6_BIT)))
        | (uint8_t)((nib & 0x07) << LCD_D4_BIT);
  if (nib & 0x08) PORTB |= (1 << LCD_D7_BIT); else PORTB &= ~(1 << LCD_D7_BIT);
  lcdStrobe();
}

static void lcdWrite(uint8_t b, uint8_t rs)
{
  if (rs) PORTD |= (1 << LCD_RS_BIT); else PORTD &= ~(1 << LCD_RS_BIT);
  lcdNibble(b >> 4);
  lcdNibble(b & 0x0F);
  _delay_us(40);
}

static void lcdCmd(uint8_t b)  { lcdWrite(b, 0); }
static void lcdByte(uint8_t b) { lcdWrite(b, 1); }
/* Text goes through the same per-character pacing as the original's putchar
 * (PROVEN 0x47D4): ~1.6 ms per character at 20 MHz. */
static void lcdData(uint8_t b) { lcdWrite(b, 1); _delay_us(1600); }

static void lcdClear(void)
{
  lcdCmd(0x01);
  _delay_ms(2);
  for (uint8_t r = 0; r < 2; r++)
    for (uint8_t i = 0; i < 17; i++) lcdShadow[r][i] = 0;
}

static void lcdGoto(uint8_t col, uint8_t row) { lcdCmd(0x80 | (row ? 0x40 : 0x00) | (col & 0x3F)); }

static void lcdInit(void)
{
  _delay_ms(15);
  PORTD &= ~(1 << LCD_RS_BIT);
  lcdNibble(0x03); _delay_ms(5);
  lcdNibble(0x03); _delay_us(150);
  lcdNibble(0x03); _delay_us(150);
  lcdNibble(0x02);                 /* 4-bit */
  lcdCmd(0x28);                    /* 2 lines, 5x8 */
  lcdCmd(0x0C);                    /* display on, cursor off */
  lcdCmd(0x06);                    /* entry mode increment */
  lcdClear();
}

static void lcdGlyphs(void)
{
  for (uint8_t g = 0; g < 9; g++) {
    lcdCmd(0x40 | (uint8_t)(g << 3));
    for (uint8_t r = 0; r < 8; r++) lcdByte(pgm_read_byte(&GLYPHS[g][r]));
  }
  lcdCmd(0x80);
}

/* --- text helpers ---------------------------------------------------- */
static void lcdStr(const char *s) { while (*s) lcdData((uint8_t)*s++); }
static void lcdStrP(const char *s) { char c; while ((c = (char)pgm_read_byte(s++))) lcdData((uint8_t)c); }

/* right aligned decimal (width 16 field, value right aligned) */
static void lcdU(uint16_t v)
{
  char buf[6]; uint8_t n = 0;
  if (v == 0) buf[n++] = '0';
  while (v) { buf[n++] = (char)('0' + v % 10); v /= 10; }
  while (n) lcdData((uint8_t)buf[--n]);
}

/* ===================================================================== */
/* 4. keys — active low, pull-ups; PB5 = OK, PC2..PC5 = DOWN/RIGHT/UP/LEFT */
/* ===================================================================== */

#define K_OK    (1 << 5)   /* PINB */
#define K_DOWN  (1 << 2)   /* PINC */
#define K_RIGHT (1 << 3)
#define K_UP    (1 << 4)
#define K_LEFT  (1 << 5)

enum { KEV_NONE = 0, KEV_OK = 1, KEV_LEFT = 2, KEV_RIGHT = 3, KEV_UP = 4, KEV_DOWN = 5 };

static uint8_t keyPrev;
static uint8_t heldKey;
static uint8_t repeatCnt;
static uint8_t uiMode;         /* 0 search, 1 menu, 2 sensitivity      */

static uint8_t keyRead(void)
{
  uint8_t b = 0;
  if (!(PINB & K_OK))    b |= 0x10;
  if (!(PINC & K_DOWN))  b |= 0x08;
  if (!(PINC & K_RIGHT)) b |= 0x04;
  if (!(PINC & K_UP))    b |= 0x02;
  if (!(PINC & K_LEFT))  b |= 0x01;
  return b;
}

/* Returns the code of a key that has just been pressed (edge triggered).
 * Code values match the original's 0x062E history: 1=LEFT 2=UP 3=RIGHT
 * 4=DOWN, and OK is reported separately.  PROVEN(0x0E14..0x0E38) */
static uint8_t keyEvent(void)
{
  /* PROVEN(0x127A): the original's scan re-fires a key while it is held, so a
   * held sensitivity key steps repeatedly (15 -> 13 over 300 ms on the real
   * timing).  The poll interval differs per mode -- ~5 ms per detection frame
   * on the main screen, 20 ms in the UI wait loop -- so the tick target is
   * scaled to keep roughly one step per 140 ms in both. */
  uint8_t now = keyRead();
  uint8_t press = (uint8_t)(now & ~keyPrev);
  keyPrev = now;

  uint8_t fired = KEV_NONE;
  if (press & 0x10) fired = KEV_OK;
  else if (press & 0x08) fired = KEV_DOWN;
  else if (press & 0x04) fired = KEV_RIGHT;
  else if (press & 0x02) fired = KEV_UP;
  else if (press & 0x01) fired = KEV_LEFT;

  if (fired != KEV_NONE) { heldKey = now; repeatCnt = 0; return fired; }

  if (!(now & heldKey)) { repeatCnt = 0; return KEV_NONE; }
  /* The original repeats on the sensitivity screen but not within a 250 ms hold
   * in the menu (measured), so the repeat is scoped to that page. */
  if (uiMode != 2) { repeatCnt = 0; return KEV_NONE; }

  const uint8_t target = 7;                 /* 7 x 20 ms ~ 140 ms per step */
  if (++repeatCnt < target) return KEV_NONE;
  repeatCnt = 0;
  if (heldKey & 0x10) return KEV_OK;
  if (heldKey & 0x08) return KEV_DOWN;
  if (heldKey & 0x04) return KEV_RIGHT;
  if (heldKey & 0x02) return KEV_UP;
  if (heldKey & 0x01) return KEV_LEFT;
  return KEV_NONE;
}

static void keyWaitRelease(void)
{
  while (keyRead()) { /* spin like PROVEN(0x0E96) */ }
  keyPrev = 0;
}

/* ===================================================================== */
/* 5. Timer0 PWM (backlight/contrast) and Timer2 PWM (buzzer)             */
/* ===================================================================== */

static inline void pwmStart(void) { TCCR0A = 0xA3; TCCR0B = 0x02; }   /* PROVEN 0x23BC */
static inline void pwmStop(void)  { TCCR0A = 0x00; TCCR0B = 0x00; }   /* PROVEN 0x09AE */
static inline void setBacklight(uint8_t v) { OCR0A = (uint8_t)(v * 14 - 142); } /* PROVEN 0x1FE2 */
static inline void setContrast(uint8_t v)  { OCR0B = (uint8_t)(v * 2); }  /* PROVEN 0x1840 */

static void buzzerOn(uint8_t duty)
{
  TCCR2A = 0x83; TCCR2B = 0x06; OCR2A = duty;   /* PROVEN 0x1F74 */
}
static void buzzerOff(void) { TCCR2A = 0x00; TCCR2B = 0x00; }  /* PROVEN 0x1F8A */

/* ===================================================================== */
/* 6. ADC + delay primitives                                              */
/* ===================================================================== */

static inline void adcSelect(uint8_t mux) { ADMUX = mux; }

static inline uint16_t adcConvert(void)          /* PROVEN 0x0964..0x0974 */
{
  ADCSRA |= 0x40;
  while (ADCSRA & 0x40) { }
  uint8_t lo = ADCL;                             /* ADCL first, PROVEN 0x0978 */
  return (uint16_t)(lo | ((uint16_t)ADCH << 8));
}

/* Single polled conversion stored straight into the sample table, so that the
 * start-to-start spacing is 13 cycles of overhead on top of the 13 ADC clocks
 * (measured 21.4 us for the original). */
#define CONV(dst) do { ADCSRA |= 0x40; while (ADCSRA & 0x40) { } *(dst) = ADC; } while (0)

/* The original's microsecond delay (PROVEN 0x0698..0x078C) walks the bits of
 * m = (n - 6) and runs 5*2^k iterations of a 4-cycle loop for every set bit,
 * testing only bits 0..14 (bit 15 is never probed).  Counting the prologue,
 * the fixed 4-iteration loop, the 15 bit tests and the epilogue gives
 *
 *     cycles = 113 + 20 * (m & 0x7FFF)
 *
 * which is what this reproduces: a 16-nop + sbiw/brne body is 20 cycles per
 * unit, and 113 cycles of fixed padding precede it.  The tail constant is
 * tuned so that call-to-return matches the original's 113 cycles. */
static inline void delayUs(uint16_t n)
{
  uint16_t m = (uint16_t)((uint16_t)(n - 6u) & 0x7FFFu);
  __builtin_avr_delay_cycles(105);
  if (m) {
    __asm__ __volatile__(
      "1:\n\t"
      ".rept 16\n\t" "nop\n\t" ".endr\n\t"
      "sbiw %0, 1\n\t"
      "brne 1b\n\t"
      : "+w" (m) : : "memory");
  }
}

/* n phase steps of 1.6 us each (32 cycles), counter based like the original
 * at PROVEN(0x0992); the bookkeeping cost is folded into the 32 cycles. */
static inline void phaseSteps(uint8_t n)
{
  if (!n) return;
  __asm__ __volatile__(
    "mov r26, %0" "\n\t"
    "1:" "\n\t"
    "nop" "\n\t" "nop" "\n\t"
    "ldi r24, 5" "\n\t" "ldi r25, 0" "\n\t"
    "2: sbiw r24, 1" "\n\t" "brne 2b" "\n\t"
    "nop" "\n\t" "nop" "\n\t" "nop" "\n\t"
    "nop" "\n\t" "nop" "\n\t" "nop" "\n\t"
    "dec r26" "\n\t" "brne 1b" "\n\t"
    : : "r" (n) : "r24", "r25", "r26");
}

static inline void gap20(void) { __builtin_avr_delay_cycles(20); }   /* 5 x sbiw loop */
static inline void step24(void) { __builtin_avr_nop(); __builtin_avr_nop(); gap20(); }

/* ===================================================================== */
/* 7. acquisition                                                        */
/* ===================================================================== */

#define PHASES 14
static uint16_t tbl[PHASES * 7 + 2];   /* [phase + 14*k], 1-based phases */

static uint16_t periodUs;              /* 1e6 / freq            */
static uint16_t gapUs;                 /* inter-pulse gap       */
static uint8_t  echoIdx;               /* coil-check result     */
static volatile uint8_t blankIdx; /* PROVEN(0x621): blank; volatile so the value is kept for inspection */
static uint8_t  coilError;
static uint8_t  frameCount;            /* repeats per frame     */

/* pass 1: 7 conversions x 14 phases (PROVEN 0x0858..0x0AD0) */
static void acquirePass1(void)
{
  uint16_t pulse = cfg.pulse;

  for (uint8_t phase = 1; phase <= PHASES; phase++) {
    ADCSRA = 0x00;                       /* 0x0936 */
    PORTD ^= (1 << PD6);                 /* 0x0954 backlight pin toggled */
    ADCSRA = 0x85;                       /* 0x095E */
    (void)adcConvert();                  /* discarded   */

    delayUs((uint16_t)(0x1FF - pulse));  /* 0x0976 */
    PORTB &= ~(1 << PB2);                /* coil on, 0x0980 */
    delayUs(pulse);                      /* 0x0982 */
    PORTB |= (1 << PB2);                 /* coil off, 0x0986 */

    __builtin_avr_delay_cycles(22);      /* 0x0988 first blank */
    phaseSteps((uint8_t)(phase - 1));    /* 0x0992 */

    pwmStop();                           /* 0x09AE */
    uint16_t *d = &tbl[phase];
    CONV(&d[0]); CONV(&d[PHASES]); CONV(&d[2*PHASES]); CONV(&d[3*PHASES]);
    CONV(&d[4*PHASES]); CONV(&d[5*PHASES]); CONV(&d[6*PHASES]);      /* 0x09B4 */
    pwmStart();                          /* 0x0A9A */

    if (phase < PHASES) {                                        /* 0x0B78 */
      phaseSteps((uint8_t)(15 - phase));
      delayUs((uint16_t)(periodUs - 0x2E4 + 5));   /* +5 us: matches the measured frame period */
      __builtin_avr_delay_cycles(8);
    }
  }
}

/* pass 2: 5 conversions x 14 phases with the window shifted by echoIdx
 * (PROVEN 0x26E6..0x2AE8) */
static void acquirePass2(void)
{
  uint16_t pulse = cfg.pulse;

  for (uint8_t phase = 0; phase < PHASES; phase++) {
    uint8_t  blank = (uint8_t)(phase + echoIdx);
    blankIdx = blank;                          /* 0x621 records the same value */

    ADCSRA = 0x00;                                   /* 0x2864 */
    PORTD ^= (1 << PD6);                             /* 0x2866 */
    ADCSRA = 0x85;
    (void)adcConvert();
    /* 0x28C0..0x28E6 (blank + staircase head) runs 17.9 us on the original;
     * the clone's shorter equivalent is padded to the same length.  The pad
     * sits before the pulse so off->sample1 is untouched. */
    __builtin_avr_delay_cycles(66);

    delayUs((uint16_t)(0x1FF - pulse));              /* 0x2878 */
    PORTB &= ~(1 << PB2);                            /* 0x28BE */
    delayUs(pulse);
    PORTB |= (1 << PB2);

    __builtin_avr_delay_cycles(18);      /* 0x28C0 fixed blank, trimmed 0.6 us to match the measured first-sample offset */
    phaseSteps((uint8_t)(blank - 1));                           /* 0x28CA */

    pwmStop();
    uint16_t *d = &tbl[phase];
    /* 0x28FE: sample 1 is read into r12:r13 and only written to the table at
     * 0x2996, after all five conversions.  Storing it here instead costs six
     * cycles before the second start and pushes sample 2 down the decay by
     * 3 counts on every phase. */
    uint16_t s0;
    ADCSRA |= 0x40; while (ADCSRA & 0x40) { } s0 = ADC;
    CONV(&d[PHASES]); CONV(&d[2*PHASES]); CONV(&d[3*PHASES]);
    CONV(&d[4*PHASES]);
    /* 0x2996..0x2A20: TCNT1 reload, tbl[phase] store and the 0x053D/0x053E
     * copy -- 97 cycles of bookkeeping the clone does not need but must
     * still spend, or every phase runs short. */
    d[0] = s0;                                                  /* 0x29A8 */
    __builtin_avr_delay_cycles(98);
    pwmStart();

    if (phase < PHASES - 1) {                                   /* 0x2A36 */
      phaseSteps((uint8_t)(115 - echoIdx - phase - 1));         /* 0x2A52 */
      /* 0x2A6E..0x2ACA: alert-state checks, the 107-iteration nop pad at
       * 0x2ABE and the 2-iteration pad -- 243 cycles when no target is
       * shown (the 0x2A94 audio branch is shorter and is not modelled). */
      __builtin_avr_delay_cycles(271);
      delayUs((uint16_t)(periodUs - 0x368));                     /* 0x2ACC: period - 872 */
      __builtin_avr_delay_cycles(8);
    }
  }
}

/* ===================================================================== */
/* 8. coil check + auto delay (PROVEN 0x0BCC..0x0D14)                     */
/* ===================================================================== */

/* 0x0BCC..0x0C98: one-shot echo scan over the 98-entry auto-delay table.
 * The two slope tests are unsigned: 0x0C3A is `sub/sbc` then `sbiw 0x0B` and
 * `brcs`, so a falling run underflows to a large value and passes.  Only a
 * rise of 0..10 fails.  Comparing signed silently skips every falling run and
 * lands on a later candidate (echoIdx 6 instead of 2 with a target). */
static void coilCheck(void)
{
  echoIdx = 0;
  for (uint8_t p = 4; p <= 98; p++) {
    uint16_t v = tbl[p - 2];
    if (v < 31 || v >= 400) continue;
    if ((uint16_t)(tbl[p]     - tbl[p - 1]) < 11) continue;
    if ((uint16_t)(tbl[p - 1] - tbl[p - 2]) < 11) continue;
    echoIdx = (uint8_t)(p - 2);
    break;
  }
  coilError = (echoIdx == 0);
}

/* ===================================================================== */
/* 9. detection - x3 ground filter + adaptive threshold (PROVEN)          */
/* ===================================================================== */
/* The x3 decision stage runs in two blocks, both read out of the listing:
 *
 *   0x2AEA..0x2B2C  sum = sum(tbl[i]) for i in [A,B)          (flat 98-tap)
 *   0x2B32..0x2B54  avg = (sum + prev) >> 1                     (2-tap smooth)
 *   0x2B56..0x2B5C  prev = sum
 *   0x2BF0..0x2C38  ring[1..5] <- first non-zero avgs (ground balance)
 *   0x2C3A..0x2CA0  thr = (ring[1]+..+ring[5]) / 5 - 1
 *   0x2CBC..0x2CD0  neg  = (thr >= avg + r17)                   (iron gate)
 *   0x2CD4..0x2D1E  confirm: r61B > r61D or avg+150+3*r17 < thr -> 0x053F
 *   0x3A4E..0x3A5A  alert = (avg > thr + r16)                   (accept gate)
 *   0x3A8A..0x3A96  strong = (avg > thr + r17)
 *
 * r16 / r17 are the per-Sensitivity accept / iron thresholds.  They are
 * computed by a float chain that was not decompiled; the values below were
 * measured on the original image for every menu setting (Sens 1..20) and
 * are PROVEN by measurement.  The window bounds A,B were likewise measured:
 * A = (int)(0.625*Delay + 0.5), B = A + (int)(0.625*Integ.W + 0.5).
 */

static uint8_t  winLo;         /* A, 0x062C */
static uint8_t  winHi;         /* B, 0x062D */
static uint16_t thrPos;        /* r16: accept threshold above baseline */
static uint16_t thrNeg;        /* r17: iron / negative threshold       */

static int32_t  sumPrev;       /* previous frame sum, Y+44 (0x2B5) */
static uint16_t ring[6];       /* 0x054D..0x0558 baseline ring      */
static uint16_t thrBase;       /* r10:r11 = mean(ring[1..5]) - 1    */
static uint16_t hitFrames;     /* 0x061B consecutive iron frames    */
static uint16_t hitPos;        /* 0x0619 consecutive target frames  */
static uint8_t  sigFlag;       /* 0x053F iron-signal flag           */
static uint16_t mag;           /* 0x053D |thr - avg|                */
static uint8_t  targetOn;      /* 0x3A4E alert (accept)             */
static uint8_t  strongOn;      /* 0x3A8A strong alert               */
static int16_t  sigValue;      /* displayed magnitude               */
static int16_t  idValue;       /* iron indicator (superseded)       */
static uint16_t idNum;         /* [P] ID = min(trunc(100*A/B),99)    */
static uint16_t feCell;        /* [E] 0x062B equivalent             */
static int16_t  feVal;         /* [E] 99-x applied, printed signed  */
static uint16_t lastSum;       /* window sum, shown on the debug page */

static const uint8_t THR_POS[21] PROGMEM = {
  0, 80, 65, 55, 45, 35, 30, 30, 30, 29, 24, 20, 16, 11, 9, 7, 6, 6, 6, 6, 6 };
static const uint8_t THR_NEG[21] PROGMEM = {
  0, 205, 175, 150, 130, 115, 100, 85, 70, 56, 46, 36, 30, 25, 21, 18, 15, 12, 9, 6, 3 };

/* (5x + 4) / 8 == (int)(0.625x + 0.5) for the menu ranges */
/* ===================================================================== */
/* 9a. PROVEN classifier maths (CLASSIFIER_SPEC.md sections 3 and 4)      */
/* ===================================================================== */

/* [P] 0x5170: 32-iteration shift/subtract integer square root. */
static uint16_t isqrt32(uint32_t n)
{
  uint32_t rem = n, root = 0, bit = 1UL << 30;
  while (bit > rem) bit >>= 2;
  while (bit) {
    if (rem >= root + bit) { rem -= root + bit; root = (root >> 1) + bit; }
    else root >>= 1;
    bit >>= 2;
  }
  return (uint16_t)root;
}

/* [P] sum of squares over a sample window (the original accumulates 32-bit
 * sums and takes the root afterwards, i.e. an RMS). */
static uint32_t windowSq(uint8_t lo, uint8_t hi)
{
  uint32_t s = 0;
  for (uint8_t i = lo; i < hi; i++) {
    uint16_t v = tbl[i];
    s += (uint32_t)v * v;
  }
  return s;
}

/* [P] ID = min(trunc(100*A/B), 99); A = isqrt(ch1), B = isqrt(ch2).
 * The clone's two channels are the early (tbl[1..3]) and late (tbl[4..7])
 * windows - the same pair the original feeds into ch1/ch2.  B == 0 -> 0. */
static uint16_t computeId(void)
{
  uint16_t a = isqrt32(windowSq(1, 4));
  uint16_t b = isqrt32(windowSq(4, 8));
  if (!b) return 0;
  uint32_t v = (100UL * (uint32_t)a) / (uint32_t)b;
  return (uint16_t)(v > 99u ? 99u : v);
}

static void computeWindow(void)
{
  winLo = (uint8_t)((cfg.delay * 5u + 4u) / 8u);
  winHi = (uint8_t)(winLo + (cfg.integw * 5u + 4u) / 8u);
  uint8_t s = cfg.sens > 20 ? 20 : cfg.sens;
  thrPos = pgm_read_byte(&THR_POS[s]);
  thrNeg = pgm_read_byte(&THR_NEG[s]);
}

static int32_t windowSum(void)
{
  /* pass 2 fills tbl[0..69] 0-based, so x3 index i is tbl[i] directly */
  int32_t s = 0;
  for (uint8_t i = winLo; i < winHi; i++) s += tbl[i];
  return s;
}

static int32_t windowEarly(void)
{
  int32_t s = 0;
  for (uint8_t p = 1; p <= 3; p++) s += tbl[p];
  return s;
}
static int32_t windowLate(void)
{
  int32_t s = 0;
  for (uint8_t p = 4; p <= 7; p++) s += tbl[p];
  return s;
}

static void detect(void)
{
  int32_t sum = windowSum();
  lastSum = (uint16_t)sum;

  /* 0x2B32: while thr is still 0 the average is not computed, so r3:r2 keeps
   * the raw sum (0x2B2E stores it there) and the baseline ring fills with sums */
  int32_t avg = thrBase ? (int32_t)(uint16_t)((sum + sumPrev) >> 1) : sum;
  sumPrev = sum;                                     /* 0x2B5A */

  if (!thrBase) {
    /* 0x2BF0..0x2C38: fill the first zero slot of ring[1..5] */
    for (uint8_t i = 1; i <= 5; i++)
      if (!ring[i]) { ring[i] = (uint16_t)avg; break; }
    if (ring[5]) {                                   /* 0x2C3A */
      uint32_t t = (uint32_t)ring[1] + ring[2] + ring[3] + ring[4] + ring[5];
      thrBase = (uint16_t)(t / 5u - 1u);             /* 0x2C9E */
    }
    targetOn = strongOn = sigFlag = 0;
    sigValue = 0;
    return;
  }

  /* 0x2CBC: instantaneous iron flag = (thr >= avg + r17) */
  uint8_t neg = ((int32_t)thrBase - (int32_t)avg) >= (int32_t)thrNeg;

  /* 0x2CD4..0x2D1E: confirm gate uses the *previous* frame's counter */
  if (neg) {
    if (hitFrames > 8 || (hitFrames >= 2 && avg + 150 + 3 * (int32_t)thrNeg < (int32_t)thrBase))
      sigFlag = 1;
  }
  if (sigFlag) mag = (uint16_t)((int32_t)thrBase - avg);

  /* 0x2D22..0x2D50: consecutive iron frames, clamped at 144 (cpi 145) */
  if (neg) { if (hitFrames < 144) hitFrames++; } else { hitFrames = 0; sigFlag = 0; }

  /* 0x3A4E accept gate: d > thrPos shows the target; d > thrNeg additionally
   * switches to the depth readout (0x3ADA) once 0x0619 passes 0x061D + 2. */
  int32_t d = avg - (int32_t)thrBase;
  if (d > (int32_t)thrPos) {
    if (hitPos < 144) hitPos++;                      /* 0x3A9A..0x3AC2 */
    targetOn = 1;
  } else {
    hitPos = 0;                                      /* 0x3A78 / 0x3A82 */
    targetOn = 0;
  }
  /* 0x3AC4: the readout needs the counter past 0x061D + 2 (= 10) */
  strongOn = d > (int32_t)thrNeg && hitPos > 10;
  /* 0x3ADA: magnitude = (sum - thr) / 3, clamped at 0x3E7 */
  int32_t q = d > 0 ? d / 3 : 0;
  sigValue = (int16_t)(q > 999 ? 999 : q);
  /* [P] proven classifier: ID = min(trunc(100*A/B),99), A/B = isqrt of the
   * two channel accumulators.  Replaces the earlier (windowEarly -
   * windowLate)/2 reading, which was retracted after the 0x311c/0x311e
   * writer trace. */
  idNum = computeId();
  idValue = (int16_t)idNum;

  /* [E] FE cell (0x062B).  The original stores a value and applies
   * x := 99 - x at 0x33ea before printing it signed.  The sign and scale
   * were never proven, so this reproduces the *shape* only: the window
   * difference clamped to 0..99, then the 99-x step. */
  {
    int32_t cell = (windowLate() - windowEarly()) / 2;
    if (cell < 0) cell = 0;
    if (cell > 99) cell = 99;
    feCell = (uint16_t)cell;
    feVal  = (int16_t)(99 - cell);
  }

  /* Audio follows the iron (negative) path only: 0x3564 tests 0x053F. */
  if (sigFlag) {
    uint16_t a = (uint16_t)((int32_t)thrBase - avg);
    uint8_t duty = (uint8_t)(a > (uint16_t)thrNeg ? (a - thrNeg > 150 ? 15 : (a - thrNeg) / 10) : 0);
    buzzerOn((uint8_t)(duty + cfg.volume > 45 ? duty + cfg.volume : 45));
  } else {
    buzzerOff();
  }
}

/* ===================================================================== */
/* 10. UI                                                                */
/* ===================================================================== */

static uint8_t menuCursor;     /* 0..12, PROVEN 0x0622 */
static uint16_t batteryDv;     /* 0.1 V units                          */

static void readBattery(void)
{
  adcSelect(0x41);                              /* PROVEN 0x2AEA */
  uint16_t raw = adcConvert();
  adcSelect(0x40);
  /* 4.7k / 26.7k divider, AVcc 5 V, 10 bit -> 0.1 V units (INFERRED) */
  batteryDv = (uint16_t)((((uint32_t)raw * 13350u + 24064u) / 48128u) + 3u);
}

static void showSplash(void)
{
  lcdClear();
  lcdGoto(0, 0); lcdStrP(S_BANNER1);
  _delay_ms(1000);
  lcdGoto(0, 1); lcdStrP(S_BANNER2);
  _delay_ms(1000);
  lcdGoto(0, 1); lcdStr("                ");
  _delay_ms(1025);
  lcdGoto(0, 1); lcdStrP(S_BANNER2);
  _delay_ms(1000);
  lcdGoto(0, 1); lcdStr("                ");
  _delay_ms(25);
  lcdClear();
}

/* "     Delay:" + "   N (+M)" */
static void showDelayScreen(uint16_t measured, uint8_t setting)
{
  lcdClear();
  lcdGoto(0, 0); lcdStrP(S_DELAY);
  _delay_ms(60);
  lcdGoto(4, 1);
  char buf[16]; uint8_t n = 0;
  /* "%u (+%u)" */
  char tmp[6]; uint8_t m = 0;
  uint16_t v = measured;
  if (!v) tmp[m++] = '0';
  while (v) { tmp[m++] = (char)('0' + v % 10); v /= 10; }
  while (m) buf[n++] = tmp[--m];
  buf[n++] = ' '; buf[n++] = '('; buf[n++] = '+';
  m = 0; v = setting;
  if (!v) tmp[m++] = '0';
  while (v) { tmp[m++] = (char)('0' + v % 10); v /= 10; }
  while (m) buf[n++] = tmp[--m];
  buf[n++] = ')';
  for (uint8_t i = 0; i < n; i++) lcdData((uint8_t)buf[i]);
}

static void lcdFlush(uint8_t row, const char *s, uint8_t n)
{
  for (uint8_t i = 0; i < n; i++) {
    if (lcdShadow[row][i] == s[i]) continue;
    lcdGoto(i, row);
    lcdData((uint8_t)s[i]);
    lcdShadow[row][i] = s[i];
  }
}

static uint8_t putNum(char *b, uint8_t n, uint16_t v)
{
  char t[6]; uint8_t m = 0;
  if (!v) t[m++] = '0';
  while (v) { t[m++] = (char)('0' + v % 10); v /= 10; }
  while (m) b[n++] = t[--m];
  return n;
}

static void showMainLine1(void)
{
  char b[17];
  uint8_t n = 0;
  for (uint8_t i = 0; i < 16; i++) b[i] = ' ';
  b[16] = 0;

  /* The original enters the ID/FE line only on the iron-signal path.  A
   * positive target keeps the normal search/settings line on row 1; its
   * magnitude is still shown on row 2 through targetOn. */
  if (sigFlag) {
    /* [P] display map, proven: "ID:nn" at cols 3-4 (site 0x31ac),
     * class word right-aligned to col 11, ':' at 12, signed FE at 13-15
     * (site 0x342c, format %c%u). */
    b[0] = 'I'; b[1] = 'D'; b[2] = ':';
    uint16_t v = idNum > 99u ? 99u : idNum;
    b[3] = (char)('0' + v / 10);
    b[4] = (char)('0' + v % 10);

    /* [E] class band: FE iff 25 <= ID <= 75.  This is a fit to the class
     * strings the original prints, not the firmware's own decision. */
    const char *cls = (idNum >= 25u && idNum <= 75u) ? "FE" : "NON-FE";
    uint8_t len = 0;
    while (cls[len]) len++;
    uint8_t c0 = (uint8_t)(12u - len);
    for (uint8_t i = 0; i < len; i++) b[c0 + i] = cls[i];

    /* [E] FE value, always negative on the iron path in the observed data */
    b[12] = ':';
    b[13] = '-';
    int16_t f = feVal;
    if (f < 0) f = (int16_t)-f;
    if (f > 99) f = 99;
    b[14] = (char)('0' + f / 10);
    b[15] = (char)('0' + f % 10);
  } else {
    b[n++] = 'S'; n = putNum(b, n, cfg.sens);
    b[n++] = ' '; b[n++] = 'D'; n = putNum(b, n, cfg.delay);
    if (cfg.sens < 10 && cfg.delay < 10 && cfg.freq < 100) b[n++] = ' ';
    b[n++] = 'F'; n = putNum(b, n, cfg.freq);
    b[n++] = ' '; b[n++] = 'P'; n = putNum(b, n, cfg.pulse);
  }
  lcdFlush(0, b, 16);
}

static void showMainLine2(void)
{
  char buf[13];

  for (uint8_t i = 0; i < 12; i++) buf[i] = ' ';
  buf[12] = 0;

  if (coilError) {
    const char *p = "Coil Error";
    for (uint8_t i = 0; p[i]; i++) buf[i] = p[i];
  } else if (batteryDv && batteryDv < 146) {
    const char *p = "Low Battery";
    for (uint8_t i = 0; p[i]; i++) buf[i] = p[i];
  } else if (sigFlag) {
    for (uint8_t i = 0; i < 6; i++) buf[i] = (char)(i + 1);      /* glyph bar */
    char t[5]; uint8_t m = 0; uint16_t v = mag;
    if (!v) t[m++] = '0';
    while (v) { t[m++] = (char)('0' + v % 10); v /= 10; }
    uint8_t col = (uint8_t)(11 - m);
    while (m) buf[col++] = t[--m];
  } else if (targetOn) {
    /* 0x3B14: "!      -%u" -- literal '-' at column 7, then the /3 magnitude */
    buf[0] = '!';
    char d[4]; uint8_t k = 0; uint16_t v = (uint16_t)sigValue;
    if (!v) d[k++] = '0';
    while (v) { d[k++] = (char)('0' + v % 10); v /= 10; }
    buf[7] = '-';
    uint8_t col = 8;
    while (k) buf[col++] = d[--k];
  } else {
    buf[0] = '_';
  }

  char b[17];
  for (uint8_t i = 0; i < 16; i++) b[i] = ' ';
  b[16] = 0;
  for (uint8_t i = 0; i < 12; i++) b[i] = buf[i];
  uint8_t n = putNum(b, 12, (uint16_t)(batteryDv / 10));
  b[n++] = '.';
  b[n] = (char)('0' + batteryDv % 10);
  lcdFlush(1, b, 16);
}

static void showMain(void)
{
  showMainLine1();
  showMainLine2();
}

/* Main-screen page ring (0x0622).  UP walks main -> window sum -> main and
 * DOWN inserts the Delay page; the original's A/B/C page is not reconstructed
 * here because its three source values were not traced. */
static uint8_t pageMode;      /* 0 main, 1 Delay, 2 window sum */

static void showSumPage(void)
{
  char b[17];
  uint8_t n = 0;
  for (uint8_t i = 0; i < 16; i++) b[i] = ' ';
  b[16] = 0;
  b[n++] = 0;                  /* custom glyph 0, as the original writes */
  b[n++] = '=';
  n = putNum(b, n, lastSum);
  lcdFlush(0, b, 16);
  showMainLine2();
}

static void showPage(void)
{
  if (pageMode == 2) { showSumPage(); return; }

  char l1[17], l2[17];
  uint8_t n = 0, m = 0;
  char t[6];
  uint16_t v;
  for (uint8_t i = 0; i < 16; i++) { l1[i] = ' '; l2[i] = ' '; }
  l1[16] = l2[16] = 0;
  for (uint8_t i = 0; i < 11; i++) l1[i] = (char)pgm_read_byte(&S_DELAY[i]);
  l2[n++] = ' '; l2[n++] = ' '; l2[n++] = ' '; l2[n++] = ' ';
  v = (uint16_t)(echoIdx * 2 + 1);
  while (v) { t[m++] = (char)('0' + v % 10); v /= 10; }
  while (m) l2[n++] = t[--m];
  l2[n++] = ' '; l2[n++] = '('; l2[n++] = '+';
  m = 0; v = cfg.delay;
  while (v) { t[m++] = (char)('0' + v % 10); v /= 10; }
  while (m) l2[n++] = t[--m];
  l2[n++] = ')';
  lcdFlush(0, l1, 16);
  lcdFlush(1, l2, 16);
}

static void fmtU(char *buf, uint16_t v)
{
  char t[6]; uint8_t m = 0, n = 0;
  if (!v) t[m++] = '0';
  while (v) { t[m++] = (char)('0' + v % 10); v /= 10; }
  while (m) buf[n++] = t[--m];
  buf[n] = 0;
}

static void rowValueText(uint8_t row, char *buf)
{
  switch (row) {
    case 0:  fmtU(buf, cfg.freq); break;
    case 1:  fmtU(buf, cfg.pulse); break;
    case 2:  buf[0] = '+'; fmtU(buf + 1, cfg.delay); break;
    case 3:  fmtU(buf, cfg.integw); break;
    case 4:  fmtU(buf, cfg.ground); break;
    case 5:  fmtU(buf, cfg.speed); break;
    case 6:  fmtU(buf, cfg.iron); break;
    case 7:  fmtU(buf, cfg.backlight); break;
    case 8:  fmtU(buf, cfg.contrast); break;
    case 9:  fmtU(buf, cfg.volume); break;
    case 10: fmtU(buf, cfg.tone); break;
    case 11: {
      uint8_t ok = 1, nz = 0;
      for (uint8_t i = 0; i < 16; i++) { if (pwSeq[i] > 4) ok = 0; if (pwSeq[i]) nz = 1; }
      strcpy_P(buf, (ok && nz) ? S_ON : S_OFF);
      break;
    }
    default: strcpy_P(buf, S_ABOUT); break;
  }
}

static void showMenuLine(uint8_t row, uint8_t line, uint8_t selected)
{
  char val[8];
  lcdGoto(0, line);
  lcdData(selected ? 0x00 : ' ');
  lcdStrP(MENU_NAMES[row]);
  rowValueText(row, val);
  uint8_t len = (uint8_t)strlen(val);
  uint8_t col = (uint8_t)(len >= 3 ? 16 - len : 13);   /* 3-char value field */
  lcdGoto(col, line);
  lcdStr(val);
}

/* Two-row window that scrolls with the cursor: the selected row sits on the
 * bottom line, except for row 0 which is shown on the top line. */
static void showMenu(void)
{
  uint8_t top = (menuCursor == 0) ? 0 : (uint8_t)(menuCursor - 1);
  lcdClear();
  showMenuLine(top, 0, top == menuCursor);
  if (top < 12) showMenuLine((uint8_t)(top + 1), 1, (uint8_t)(top + 1) == menuCursor);
}

static const char S_TITLE1[] PROGMEM = " METALLDETECTOR0";
static const char S_TITLE2[] PROGMEM = "   FULL v3.35   ";
static const char S_TITLE3[] PROGMEM = " Hamid ( IRAN ) ";
static const char S_TITLE4[] PROGMEM = "  Designed By:  ";

static void showAbout(void)
{
  lcdClear();
  lcdGoto(0, 0); lcdStrP(S_TITLE1);
  lcdGoto(0, 1); lcdStrP(S_TITLE2);
  _delay_ms(1000);
  lcdClear();
  lcdGoto(0, 0); lcdStrP(S_TITLE4);
  lcdGoto(0, 1); lcdStrP(S_TITLE3);
  _delay_ms(1000);
}

static void showSensitivity(void)
{
  lcdClear();
  lcdGoto(0, 0); lcdStrP(S_SENS);
  lcdGoto((uint8_t)(9 - (cfg.sens >= 10 ? 2 : 1)), 1);
  lcdU(cfg.sens);
}

/* ---- password flow (PROVEN 0x0DE8/0x0ECA) --------------------------- */
static void waitKeys(uint8_t *seq, uint8_t n)
{
  uint8_t i = 0;
  keyWaitRelease();
  while (i < n) {
    uint8_t k = keyEvent();
    if (k && k != KEV_OK) { seq[i++] = k; }
    else if (k == KEV_OK) { seq[i++] = 0; }
  }
}

static void passwordFlow(void)
{
  uint8_t buf[16];
  lcdClear();
  lcdGoto(0, 0); lcdStrP(S_OLDPASS);
  waitKeys(buf, 16);
  uint8_t ok = 1;
  for (uint8_t i = 0; i < 16; i++) if (buf[i] != pwSeq[i]) { ok = 0; break; }
  if (!ok) {
    lcdGoto(0, 1); lcdStrP(S_WRONGPASS);
    _delay_ms(1500);
    return;
  }
  lcdClear();
  lcdGoto(0, 0); lcdStrP(S_NEWPASS);
  waitKeys(buf, 16);
  lcdClear();
  lcdGoto(0, 0); lcdStrP(S_CONFPASS);
  uint8_t buf2[16];
  waitKeys(buf2, 16);
  if (memcmp(buf, buf2, 16) == 0) {
    for (uint8_t i = 0; i < 16; i++) eeprom_update_byte((uint8_t *)(EE_PASSWORD + i), buf[i]);
  } else {
    lcdGoto(0, 1); lcdStrP(S_WRONGPASS);
    _delay_ms(1500);
  }
}

/* ---- menu value editor (PROVEN 0x1404..0x1BFE) ---------------------- */
static void menuEdit(uint8_t row, int8_t dir)
{
  switch (row) {
    case 0: { int16_t v = (int16_t)cfg.freq + dir;
              if (v < 35) v = 999; else if (v > 999) v = 35;
              cfg.freq = (uint16_t)v; break; }
    case 1: { int16_t v = (int16_t)cfg.pulse + 5 * dir;
              if (v < 100) v = 500; else if (v > 500) v = 100;
              cfg.pulse = (uint16_t)v; break; }
    case 2: { int16_t v = (int16_t)cfg.delay + 2 * dir;
              if (v < 0) v = 0;
              if (v > 110 - cfg.integw) v = (int16_t)(110 - cfg.integw);
              cfg.delay = (uint8_t)v; break; }
    case 3: { int16_t v = (int16_t)cfg.integw + 2 * dir;
              if (v < 10) v = 10;
              if (v > 110 - cfg.delay) v = (int16_t)(110 - cfg.delay);
              cfg.integw = (uint8_t)v; break; }
    case 4: { int16_t v = cfg.ground + dir; if (v < 0) v = 10; if (v > 10) v = 0; cfg.ground = (uint8_t)v; break; }
    case 5: { int16_t v = cfg.speed + dir; if (v < 1 || v > 10) v = cfg.speed; cfg.speed = (uint8_t)v; break; }
    case 6: { int16_t v = cfg.iron + dir; if (v < 0) v = 0; if (v > 30) v = 30; cfg.iron = (uint8_t)v; break; }
    case 7: { int16_t v = cfg.backlight + dir; if (v < 0) v = 10; if (v > 10) v = 0; cfg.backlight = (uint8_t)v;
              setBacklight(cfg.backlight); break; }
    case 8: { int16_t v = cfg.contrast + dir; if (v < 0) v = 0; if (v > 30) v = 30; cfg.contrast = (uint8_t)v;
              setContrast(cfg.contrast); break; }
    case 9: { int16_t v = cfg.volume + dir; if (v < 0) v = 10; if (v > 10) v = 0; cfg.volume = (uint8_t)v; break; }
    case 10:{ int16_t v = cfg.tone + 2 * dir; if (v < 1) v = 12; if (v > 12) v = 1; cfg.tone = (uint8_t)v; break; }
    default: break;
  }
}

/* ---- UI dispatch ---------------------------------------------------- */
static void uiMainKey(uint8_t k)
{
  switch (k) {
    case KEV_OK:    uiMode = 1; showMenu(); break;
    case KEV_LEFT:  uiMode = 2; cfg.sens = (cfg.sens > 1) ? (uint8_t)(cfg.sens - 1) : 1; showSensitivity(); break;
    case KEV_RIGHT: uiMode = 2; cfg.sens = (cfg.sens < 20) ? (uint8_t)(cfg.sens + 1) : 20; showSensitivity(); break;
    case KEV_UP:    pageMode = (pageMode == 0) ? 2 : 0; if (pageMode) showPage(); else showMain(); break;
    case KEV_DOWN:  pageMode = (pageMode == 1) ? 0 : 1; if (pageMode) showPage(); else showMain(); break;
    default: break;
  }
}

static void uiMenuKey(uint8_t k)
{
  switch (k) {
    case KEV_DOWN:  menuCursor = (uint8_t)((menuCursor + 1) % 13); showMenu(); break;   /* PROVEN 0x127E */
    case KEV_UP:    menuCursor = (uint8_t)((menuCursor + 12) % 13); showMenu(); break;  /* PROVEN 0x12A2 */
    case KEV_LEFT:  if (menuCursor < 11) { menuEdit(menuCursor, -1); showMenu(); } break;
    case KEV_RIGHT: if (menuCursor < 11) { menuEdit(menuCursor, +1); showMenu(); }
                    else if (menuCursor == 12) { showAbout(); showMenu(); }
                    break;
    case KEV_OK:
      if (menuCursor == 11) passwordFlow();
      cfgSave();
      uiMode = 0;
      lcdClear();
      showMain();
      break;
    default: break;
  }
}

/* ===================================================================== */
/* 11. setup / loop                                                      */
/* ===================================================================== */

static void portInit(void)
{
  PORTB |= (1 << PB2);                 /* TX gate idles high (coil off) */
  DDRB  |= (1 << PB2) | (1 << PB3) | (1 << PB0);
  DDRB  &= ~(1 << PB5); PORTB |= (1 << PB5);        /* OK pull-up */

  DDRD  |= (1 << PD0) | (1 << PD1) | (1 << PD2) | (1 << PD3) | (1 << PD4)
         | (1 << PD5) | (1 << PD6);
  PORTD &= ~((1 << PD5) | (1 << PD6));

  DDRC  &= ~((1 << PC2) | (1 << PC3) | (1 << PC4) | (1 << PC5));
  PORTC |=  (1 << PC2) | (1 << PC3) | (1 << PC4) | (1 << PC5);

  DIDR0  = 0x00;                       /* PROVEN 0x22FA */
  ADMUX  = 0x40;                       /* PROVEN 0x22FE */
  ADCSRB = 0x00;                       /* PROVEN 0x2306 */
  ADCSRA = 0x85;                       /* PROVEN 0x095E */
}

static void computeTiming(void)
{
  /* PROVEN(0x1ECC..0x1EE8): period = (int)(1000000.0 / freq) */
  periodUs = (uint16_t)(1000000UL / cfg.freq);
  /* inter-pulse gap = remainder of the period (PROVEN 0x27EE) */
  gapUs = (uint16_t)(periodUs - 0x2E4 - 0x1F0);
  frameCount = (uint8_t)(2 + cfg.speed);        /* PROVEN 0x0629 scaling, INFERRED */
}

int main(void)
{
  portInit();
  lcdInit();
  lcdGlyphs();
  cfgLoad();
  pwmStart();
  setBacklight(cfg.backlight);
  setContrast(cfg.contrast);

  _delay_ms(500);
  showSplash();

  computeTiming();
  computeWindow();

  /* The original holds a blank screen for 5.25 s between the splash and the
   * auto-delay measurement (observed 4625 -> 9875 ms in avr8js).  The loop
   * that produces the pause was not traced, so it is reproduced as a fixed
   * settling delay.  INFERRED */
  _delay_ms(5075);

  /* start-up auto-delay: one pass 1 + coil check + "Delay: n (+m)" */
  acquirePass1();
  coilCheck();
  if (coilError) {
    showDelayScreen(0, cfg.delay);
    lcdGoto(0, 1); lcdStr("  "); lcdStrP(S_COILERR);
    _delay_ms(600);
  } else {
    showDelayScreen((uint16_t)(echoIdx * 2 + 1), cfg.delay);
    _delay_ms(600);
  }

  lcdClear();
  uiMode = 0;
  readBattery();
  showMainLine1();
  _delay_ms(75);
  lcdGoto(0, 1); lcdStrP(S_BALANCE);
  _delay_ms(325);
  showMain();

  for (;;) {
    uint8_t k = keyEvent();
    if (k) {
      if (uiMode == 0) uiMainKey(k);
      else if (uiMode == 1) uiMenuKey(k);
      else {
        if (k == KEV_UP || k == KEV_DOWN || k == KEV_OK) { uiMode = 0; showMain(); }
        else if (k == KEV_LEFT) { if (cfg.sens > 1) cfg.sens--; showSensitivity(); }
        else if (k == KEV_RIGHT) { if (cfg.sens < 20) cfg.sens++; showSensitivity(); }
      }
    }

    if (uiMode != 0) { _delay_ms(20); continue; }

    delayUs(gapUs);
    /* the search loop runs pass 2 only: PROVEN 0x470A jmp 0x2848 -> 0x2854 */
    acquirePass2();
    readBattery();
    detect();
    if (pageMode) showPage(); else showMain();
  }
}
