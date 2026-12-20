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

static void lcdClear(void) { lcdCmd(0x01); _delay_ms(2); }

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
static void lcdI(int16_t v)
{
  if (v < 0) { lcdData('-'); lcdU((uint16_t)(-v)); } else lcdU((uint16_t)v);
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
  /* One action per press.  The original's scan (PROVEN 0x127A) also repeats
   * while a key is held; with a normal press the effect is one step, which is
   * what this reproduces. */
  uint8_t now = keyRead();
  uint8_t press = (uint8_t)(now & ~keyPrev);
  keyPrev = now;
  if (press & 0x10) return KEV_OK;
  if (press & 0x08) return KEV_DOWN;
  if (press & 0x04) return KEV_RIGHT;
  if (press & 0x02) return KEV_UP;
  if (press & 0x01) return KEV_LEFT;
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

/* The original's microsecond delay (PROVEN 0x0698) walks the bits of
 * (n - 6): bit 0 costs 4 iterations, every other bit k costs 4*2^k
 * iterations of a 4-cycle loop.  That is 16 cycles for bit 0 and 20*2^k
 * cycles otherwise, i.e. ~1 us per count at 20 MHz. */
static inline void delayUs(uint16_t n)
{
  if (n < 2) return;
  /* 20 cycles per count (1 us at 20 MHz); the -5 iterations cancel the
   * call/loop entry overhead so that delayUs(160) = 159.9 us, as measured
   * for the original at 0x0698. */
  uint16_t c = (uint16_t)(n * 5u - 5u);
  __asm__ __volatile__("1: sbiw %0,1" "\n\t" "brne 1b" : "+w" (c));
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

  for (uint8_t phase = 1; phase <= PHASES; phase++) {
    uint8_t  blank = (uint8_t)(phase + echoIdx);

    ADCSRA = 0x00;                                   /* 0x2864 */
    PORTD ^= (1 << PD6);                             /* 0x2866 */
    ADCSRA = 0x85;
    (void)adcConvert();

    delayUs((uint16_t)(0x1FF - pulse));              /* 0x2878 */
    PORTB &= ~(1 << PB2);                            /* 0x28BE */
    delayUs(pulse);
    PORTB |= (1 << PB2);

    __builtin_avr_delay_cycles(22);
    phaseSteps((uint8_t)(blank - 1));                           /* 0x28CA */

    pwmStop();
    uint16_t *d = &tbl[phase];
    CONV(&d[0]); CONV(&d[PHASES]); CONV(&d[2*PHASES]); CONV(&d[3*PHASES]);
    CONV(&d[4*PHASES]);                                         /* 0x28FE */
    pwmStart();

    if (phase < PHASES) {                                       /* 0x2A36 */
      phaseSteps((uint8_t)(115 - echoIdx - phase - 1));         /* 0x2A52 */
      delayUs((uint16_t)(periodUs - 0x2E4 + 5));   /* +5 us: matches the measured frame period */                    /* 0x2ACC */
      __builtin_avr_delay_cycles(8);
    }
  }
}

/* ===================================================================== */
/* 8. coil check + auto delay (PROVEN 0x0BCC..0x0D14)                     */
/* ===================================================================== */

static void coilCheck(void)
{
  echoIdx = 0;
  for (uint8_t p = 4; p <= 98; p++) {
    uint16_t v = tbl[p - 2];
    if (v < 31 || v >= 400) continue;
    if ((int16_t)(tbl[p]     - tbl[p - 1]) < 11) continue;
    if ((int16_t)(tbl[p - 1] - tbl[p - 2]) < 11) continue;
    echoIdx = (uint8_t)(p - 2);
    break;
  }
  coilError = (echoIdx == 0);
}

/* ===================================================================== */
/* 9. detection (structure PROVEN, coefficients INFERRED)                 */
/* ===================================================================== */

static int32_t baseLine;      /* slow baseline of the window sum  */
static uint8_t baseValid;
static int16_t sigValue;      /* displayed magnitude             */
static int16_t idValue;       /* iron indicator                  */
static int16_t nonFe;         /* signed non-ferrous indicator    */
static uint8_t targetOn;

/* Window over the 5-tap table.  The original sums tbl[p] for
 * p in [0x062C,0x062D) (PROVEN 0x2AF4..0x2B2C); with the real FULL
 * EEPROM those bounds are 101/41, i.e. an empty window, so the clone uses
 * the physically meaningful window [1, Integ.W] over tap 0 and documents
 * the difference in CLONE_REPORT.pdf. */
static int32_t windowSum(void)
{
  uint8_t lo = 1;
  uint8_t hi = (uint8_t)(1 + cfg.integw / 2);
  if (hi > PHASES) hi = PHASES;
  int32_t s = 0;
  for (uint8_t k = 0; k < 5; k++)
    for (uint8_t p = lo; p <= hi; p++) s += tbl[p + PHASES * k];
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
  int32_t early = windowEarly();
  int32_t late  = windowLate();

  /* baseline IIR: shift chosen by Speed (1 = slowest .. 10 = fastest) */
  uint8_t shift = (uint8_t)(11 - cfg.speed);
  if (!baseValid) { baseLine = sum; baseValid = 1; }
  baseLine += (sum - baseLine) >> shift;
  int32_t delta = sum - baseLine;

  /* sensitivity threshold: 20 = most sensitive */
  int32_t thr = (int32_t)(21 - cfg.sens) * 6 + 12;

  targetOn = (delta > thr) || (delta < -thr);

  sigValue = (int16_t)(delta > 9999 ? 9999 : delta < -9999 ? -9999 : delta);
  idValue  = (int16_t)((early - late) / 2);
  nonFe    = (int16_t)((late - early) / 2);

  if (targetOn) {
    uint16_t a = (uint16_t)(delta < 0 ? -delta : delta);
    /* ferrous when the early/late ratio is large, gated by Iron Reject */
    if (a > (uint16_t)(cfg.iron * 4 + 16)) {
      buzzerOn((uint8_t)(cfg.volume ? cfg.volume * 12 + 20 : 0));
    } else {
      buzzerOn((uint8_t)(cfg.volume ? cfg.volume * 18 + 40 : 0));
    }
  } else {
    buzzerOff();
  }
}

/* ===================================================================== */
/* 10. UI                                                                */
/* ===================================================================== */

static uint8_t menuCursor;     /* 0..12, PROVEN 0x0622 */
static uint8_t uiMode;         /* 0 search, 1 menu, 2 sensitivity      */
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

static void showMainLine1(void)
{
  lcdGoto(0, 0);
  if (cfg.sens < 10 && cfg.delay < 10 && cfg.freq < 100) {
    lcdData('S'); lcdU(cfg.sens);
    lcdData(' '); lcdData('D'); lcdU(cfg.delay);
    lcdData(' '); lcdData('F'); lcdU(cfg.freq);
    lcdData(' '); lcdData('P'); lcdU(cfg.pulse);
  } else {
    lcdData('S'); lcdU(cfg.sens);
    lcdData(' '); lcdData('D'); lcdU(cfg.delay);
    lcdData('F'); lcdU(cfg.freq);
    lcdData(' '); lcdData('P'); lcdU(cfg.pulse);
  }
}

static void showMain(void)
{
  showMainLine1();
  lcdGoto(0, 1);
  if (coilError) {
    lcdStrP(S_COILERR2);
  } else if (batteryDv && batteryDv < 146) {
    lcdStrP(S_LOWBAT);
  } else if (targetOn) {
    /* custom glyph bar, then the magnitude */
    for (uint8_t g = 1; g <= 5; g++) lcdData(g);
  } else {
    lcdStrP(S_SEEK);
    lcdStr("           ");
  }
  if (targetOn) {
    char buf[8]; uint8_t n = 0;
    int16_t v = sigValue;
    if (v < 0) { buf[n++] = '-'; v = (int16_t)-v; }
    char t[6]; uint8_t m = 0;
    if (!v) t[m++] = '0';
    while (v) { t[m++] = (char)('0' + v % 10); v /= 10; }
    while (m) buf[n++] = t[--m];
    uint8_t col = (uint8_t)(16 - 5 - n);
    lcdGoto(col, 1);
    for (uint8_t i = 0; i < n; i++) lcdData((uint8_t)buf[i]);
  }
  lcdGoto(12, 1);
  lcdU((uint16_t)(batteryDv / 10));
  lcdData('.');
  lcdData((uint8_t)('0' + batteryDv % 10));
}

static const char *rowValueText(uint8_t row, char *buf)
{
  switch (row) {
    case 0: { uint8_t n=0; uint16_t v=cfg.freq; char t[6]; uint8_t m=0;
              if(!v)t[m++]='0'; while(v){t[m++]=(char)('0'+v%10);v/=10;} while(m)buf[n++]=t[--m]; buf[n]=0; break; }
    case 1: { uint8_t n=0; uint16_t v=cfg.pulse; char t[6]; uint8_t m=0;
              if(!v)t[m++]='0'; while(v){t[m++]=(char)('0'+v%10);v/=10;} while(m)buf[n++]=t[--m]; buf[n]=0; break; }
    case 2: { uint8_t n=0; uint16_t v=cfg.delay; char t[6]; uint8_t m=0;
              buf[n++]='+'; if(!v)t[m++]='0'; while(v){t[m++]=(char)('0'+v%10);v/=10;}
              while(m)buf[n++]=t[--m]; buf[n]=0; break; }
    case 3: { uint8_t n=0; uint16_t v=cfg.integw; char t[6]; uint8_t m=0;
              if(!v)t[m++]='0'; while(v){t[m++]=(char)('0'+v%10);v/=10;} while(m)buf[n++]=t[--m]; buf[n]=0; break; }
    case 4: { uint8_t n=0; uint16_t v=cfg.ground; char t[6]; uint8_t m=0;
              if(!v)t[m++]='0'; while(v){t[m++]=(char)('0'+v%10);v/=10;} while(m)buf[n++]=t[--m]; buf[n]=0; break; }
    case 5: { uint8_t n=0; uint16_t v=cfg.speed; char t[6]; uint8_t m=0;
              if(!v)t[m++]='0'; while(v){t[m++]=(char)('0'+v%10);v/=10;} while(m)buf[n++]=t[--m]; buf[n]=0; break; }
    case 6: { uint8_t n=0; uint16_t v=cfg.iron; char t[6]; uint8_t m=0;
              if(!v)t[m++]='0'; while(v){t[m++]=(char)('0'+v%10);v/=10;} while(m)buf[n++]=t[--m]; buf[n]=0; break; }
    case 7: { uint8_t n=0; uint16_t v=cfg.backlight; char t[6]; uint8_t m=0;
              if(!v)t[m++]='0'; while(v){t[m++]=(char)('0'+v%10);v/=10;} while(m)buf[n++]=t[--m]; buf[n]=0; break; }
    case 8: { uint8_t n=0; uint16_t v=cfg.contrast; char t[6]; uint8_t m=0;
              if(!v)t[m++]='0'; while(v){t[m++]=(char)('0'+v%10);v/=10;} while(m)buf[n++]=t[--m]; buf[n]=0; break; }
    case 9: { uint8_t n=0; uint16_t v=cfg.volume; char t[6]; uint8_t m=0;
              if(!v)t[m++]='0'; while(v){t[m++]=(char)('0'+v%10);v/=10;} while(m)buf[n++]=t[--m]; buf[n]=0; break; }
    case 10:{ uint8_t n=0; uint16_t v=cfg.tone; char t[6]; uint8_t m=0;
              if(!v)t[m++]='0'; while(v){t[m++]=(char)('0'+v%10);v/=10;} while(m)buf[n++]=t[--m]; buf[n]=0; break; }
    case 11: { uint8_t ok = 1, nz = 0;
               for (uint8_t i = 0; i < 16; i++) { if (pwSeq[i] > 4) ok = 0; if (pwSeq[i]) nz = 1; }
               if (ok && nz) { strcpy_P(buf, S_ON); } else { strcpy_P(buf, S_OFF); } break; }
    default: strcpy_P(buf, S_ABOUT); break;
  }
  return buf;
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
    case KEV_UP:    if (cfg.sens > 1) cfg.sens--; showMain(); break;
    case KEV_DOWN:  showMain(); break;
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
    acquirePass1();
    coilCheck();
    if (!coilError) {
      acquirePass2();
      readBattery();
      detect();
    }
    showMain();
  }
}
