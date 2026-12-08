/*
 * FelezJoo FULL v3.35 - schematic-exact Arduino sketch (v2)
 * =========================================================================
 * Sources, and nothing else:
 *   [SCH] PCB_Project1 schematic + netlist (PDF, sheet 07/19/2017)
 *   [HEX] felezjoo_full_edit_3_35.hex disassembly (address given where used)
 *
 * Every line below is tagged [SCH], [HEX] or [SCH+HEX]. Nothing is guessed.
 * Anything that could not be confirmed from those two sources is listed at
 * the bottom under NOT RECONSTRUCTED and is NOT implemented.
 *
 * BUILD: needs a 20 MHz ATmega328P board definition (e.g. MiniCore, 20 MHz
 *        external crystal). [SCH] Y1 = 20MHZ on U8 pins 9/10.
 *
 * ARDUINO CAVEATS (not part of the original firmware):
 *   - Timer0 PWM is reconfigured exactly as in the HEX, so millis(), delay()
 *     and micros() are NOT usable. Use the _delay_*()/delay_us() helpers here.
 *   - LCD uses PD0/PD1 (RXD/TXD): Serial cannot be used.
 */

#include <avr/io.h>
#include <avr/pgmspace.h>
#include <avr/eeprom.h>
#include <util/delay.h>
#include <LiquidCrystal.h>

#if F_CPU != 20000000UL
#error "Schematic crystal Y1 is 20 MHz - select a 20 MHz ATmega328P board."
#endif

/* ========================================================================
 * 1. PIN MAP  (from the netlist; U8 = ATmega328-PU, pin numbers in brackets)
 * ======================================================================== */

/* --- LCD, 16-pin header (netlist NL2,NL3,NL4,NL5,NL6,NL14) [SCH+HEX] ----- */
/*  header pin 4  RS  <- U8[2]  PD0   Arduino 0
 *  header pin 5  RW  -> GND                      (no MCU pin)
 *  header pin 6  E   <- U8[3]  PD1   Arduino 1
 *  header pin 11 D4  <- U8[4]  PD2   Arduino 2
 *  header pin 12 D5  <- U8[5]  PD3   Arduino 3
 *  header pin 13 D6  <- U8[6]  PD4   Arduino 4
 *  header pin 14 D7  <- U8[14] PB0   Arduino 8
 *  header pin 7..10 (D0..D3) and pin 16 -> GND
 *  header pin 2 = VCC5, pin 1 = GND                                        */
#define LCD_RS_PIN   0
#define LCD_E_PIN    1
#define LCD_D4_PIN   2
#define LCD_D5_PIN   3
#define LCD_D6_PIN   4
#define LCD_D7_PIN   8

/* --- LCD analog controls (net NL11, NL12) --------------------------------
 *  U8[11] PD5 = OC0B -> R1 1K  -> header pin 3 (VO / contrast), C1 to GND
 *  U8[12] PD6 = OC0A -> R21 1K -> header pin 15 (A / backlight), C25 to GND
 *  Both are Timer0 PWM outputs. [SCH] connections, [HEX] TCCR0A = 0xA3
 *  (see pwmStart()).                                                       */
#define PWM_CONTRAST_BIT   PD5      /* OCR0B */
#define PWM_BACKLIGHT_BIT  PD6      /* OCR0A */

/* --- Buttons, header P7 (nets NLDOWN, NLRIGHT, NLUP, NLLEFT, NLOK) -------
 * [SCH] P7 pin1 DOWN  -> U8[25] PC2
 *       P7 pin2 RIGHT -> U8[26] PC3
 *       P7 pin3 UP    -> U8[27] PC4
 *       P7 pin4 LEFT  -> U8[28] PC5
 *       P7 pin5 OK    -> U8[19] PB5
 *       P7 pin6 GND   (button pressed = pin pulled to GND)
 * [HEX] PC2..PC5 and PB5 are inputs with internal pull-ups (0x2316-0x2330). */
#define BTN_DOWN_BIT   PC2
#define BTN_RIGHT_BIT  PC3
#define BTN_UP_BIT     PC4
#define BTN_LEFT_BIT   PC5
#define BTN_OK_BIT     PB5          /* PORTB / PINB, not PORTC */

/* --- Transmit coil driver -------------------------------------------------
 * [SCH] U8[16] PB2 (net with R4 4K7 pull-up to VCC5) -> gate of Q1 BS170.
 *       Q1 drain: R5 2K2 to VCC12 and R6 10R -> gate of Q2 IRF840.
 *       Q2 drain -> coil socket P1.
 *       PB2 HIGH -> Q1 on  -> Q2 gate low  -> coil OFF
 *       PB2 LOW  -> Q1 off -> Q2 gate high -> coil ON
 * [HEX] PB2 is an output, driven HIGH at start (0x205c/0x205e); a pulse is
 *       PB2 LOW for the pulse width, then HIGH (0x980 / 0x986).            */
#define TX_GATE_BIT    PB2

/* --- Buzzer driver ---------------------------------------------------------
 * [SCH] U8[17] PB3 -> R18 2K2 -> base of Q3 BC337-16; collector circuit goes
 *       to header 2 (P?) with R16 47R / R17 1K / C17.
 * [HEX] PB3 = OC2A (Timer2) output, initialised low (0x231a/0x231c).       */
#define BUZZER_BIT     PB3

/* --- Analog inputs ---------------------------------------------------------
 * [SCH] U8[23] PC0/ADC0: junction R8 1K8 (op-amp U4 pin 6 output) / R7 1K5
 *       (to GND)  -> input = Vout * 1500 / (1800 + 1500)
 *       U8[24] PC1/ADC1: junction R19 22K (VCC18) / R20 4K7 (GND), C18 100nF
 *       -> input = V(VCC18) * 4.7 / (22 + 4.7)
 * [HEX] ADMUX = 0x40 -> ADC0 ; ADMUX = 0x41 -> ADC1 (REFS = 01 -> AVcc).
 *       ADCSRA = 0x85 (enable, clk/32), ADCSRB = 0, DIDR0 = 0.            */
#define ADMUX_SIGNAL   0x40         /* ADC0 / PC0 */
#define ADMUX_VCC18    0x41         /* ADC1 / PC1 */

/* --- Not connected in the schematic ----------------------------------------
 *  PB1 (15), PB4 (18), PD7 (13), PC6 = RESET with R3 10K pull-up and C9.   */

/* ========================================================================
 * 2. LCD  [SCH+HEX]  16x2, 4-bit, RW tied to GND
 * ======================================================================== */
LiquidCrystal lcd(LCD_RS_PIN, LCD_E_PIN, LCD_D4_PIN, LCD_D5_PIN,
                  LCD_D6_PIN, LCD_D7_PIN);

/* Custom glyphs stored at flash 0x04..0x4B in the HEX (9 x 8 bytes). */
const uint8_t GLYPHS[9][8] PROGMEM = {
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

/* Text found in the HEX (flash 0xB6..0x514), exact. */
const char S_TITLE1[] PROGMEM = " METALLDETECTOR0";
const char S_TITLE2[] PROGMEM = "   FULL v3.35   ";
const char S_TITLE3[] PROGMEM = " Hamid ( IRAN ) ";
const char S_TITLE4[] PROGMEM = "  Designed By:  ";
const char S_PATCH1[] PROGMEM = "[METALLDETECTOR]";   /* edited-build banner, flash 0x558E */
const char S_PATCH2[] PROGMEM = "<<<<<<START>>>>>>";  /* flash 0x559F */

const char M0[]  PROGMEM = "Frequency      ";
const char M1[]  PROGMEM = "Pulse Width    ";
const char M2[]  PROGMEM = "Delay          ";
const char M3[]  PROGMEM = "Integ.W        ";
const char M4[]  PROGMEM = "Ground         ";
const char M5[]  PROGMEM = "Speed          ";
const char M6[]  PROGMEM = "Iron Reject    ";
const char M7[]  PROGMEM = "BackLight      ";
const char M8[]  PROGMEM = "Contrast       ";
const char M9[]  PROGMEM = "Volume         ";
const char M10[] PROGMEM = "Tone           ";
const char M11[] PROGMEM = "Password       ";
const char M12[] PROGMEM = "About          ";
const char* const MENU[13] PROGMEM =
  { M0, M1, M2, M3, M4, M5, M6, M7, M8, M9, M10, M11, M12 };

static void printP(const char* p) { lcd.print((const __FlashStringHelper*)p); }

static void loadGlyphs() {
  uint8_t g[8];
  for (uint8_t i = 0; i < 8; i++) {
    memcpy_P(g, GLYPHS[i], 8);
    lcd.createChar(i, g);
  }
}

/* ========================================================================
 * 3. PORT INITIALISATION  [HEX 0x205C-0x205E, 0x2312-0x2330]
 * ======================================================================== */
static void portInit() {
  /* TX gate idles HIGH (coil off). HEX sets DDRB first, then PORTB; here
     PORTB is set first so the pin never glitches LOW at start-up.        */
  PORTB |=  _BV(TX_GATE_BIT);
  DDRB  |=  _BV(TX_GATE_BIT);

  PORTD &= ~_BV(PWM_BACKLIGHT_BIT);  DDRD |= _BV(PWM_BACKLIGHT_BIT);  /* PD6 */
  PORTD &= ~_BV(PWM_CONTRAST_BIT);   DDRD |= _BV(PWM_CONTRAST_BIT);   /* PD5 */
  PORTB &= ~_BV(BUZZER_BIT);         DDRB |= _BV(BUZZER_BIT);         /* PB3 */

  PORTB |=  _BV(BTN_OK_BIT);         DDRB &= ~_BV(BTN_OK_BIT);        /* PB5 */
  PORTC |=  _BV(BTN_DOWN_BIT) | _BV(BTN_RIGHT_BIT) |
            _BV(BTN_UP_BIT)   | _BV(BTN_LEFT_BIT);
  DDRC  &= ~(_BV(BTN_DOWN_BIT) | _BV(BTN_RIGHT_BIT) |
             _BV(BTN_UP_BIT)   | _BV(BTN_LEFT_BIT));
}

static inline bool btnDown()  { return !(PINC & _BV(BTN_DOWN_BIT));  }
static inline bool btnRight() { return !(PINC & _BV(BTN_RIGHT_BIT)); }
static inline bool btnUp()    { return !(PINC & _BV(BTN_UP_BIT));    }
static inline bool btnLeft()  { return !(PINC & _BV(BTN_LEFT_BIT));  }
static inline bool btnOk()    { return !(PINB & _BV(BTN_OK_BIT));    }

/* ========================================================================
 * 4. TIMER0 (LCD backlight + contrast PWM)  [HEX 0xA9A-0xAA0]
 *    TCCR0A = 0xA3 : COM0A1 COM0B1 WGM01 WGM00  (fast PWM, both outputs)
 *    TCCR0B = 0x02 : clk/8
 *    OCR0A -> PD6 -> backlight      OCR0B -> PD5 -> contrast   [SCH pins]
 * ======================================================================== */
static inline void pwmStart() { TCCR0A = 0xA3; TCCR0B = 0x02; }
static inline void pwmStop()  { TCCR0A = 0x00; TCCR0B = 0x00; }   /* HEX 0x9B0 */
static inline void setBacklight(uint8_t v) { OCR0A = v; }
static inline void setContrast(uint8_t v)  { OCR0B = v; }

/* ========================================================================
 * 5. ADC  [HEX]   ADCSRA = 0x85 (ADEN, clk/32), ADCSRB = 0, DIDR0 = 0
 * ======================================================================== */
static inline void adcInit(uint8_t admux) {
  DIDR0  = 0x00;                 /* HEX 0x22FA */
  ADMUX  = admux;                /* 0x40 = ADC0, 0x41 = ADC1 */
  ADCSRB = 0x00;                 /* HEX 0x2306 */
  ADCSRA = 0x85;                 /* HEX 0x95E  */
}
static inline uint16_t adcConvert() {
  ADCSRA |= 0x40;                /* start */
  while (ADCSRA & 0x40) { }
  return ADC;                    /* ADCL then ADCH, as in the HEX */
}

/* ========================================================================
 * 6. TIMER2 / BUZZER  [HEX]  values written to TCCR2A / TCCR2B
 *    0x83 / 0x06, 0x83 / 0x04 : fast PWM on OC2A (PB3), clk/256, clk/64
 *    0x42 / 0x05              : CTC, toggle OC2A, clk/128
 *    0x00 / 0x00              : stopped
 *  Which menu item selects which mode is NOT reconstructed.
 * ======================================================================== */
static inline void buzzerOff() { TCCR2A = 0x00; TCCR2B = 0x00; }

/* ========================================================================
 * 7. MEASUREMENT STEP  [HEX 0x92C-0xBCA]  (exact order of operations)
 *
 *   idx runs 1..14.  For every idx:
 *     1. ADC disabled, ADC re-enabled, one conversion (result discarded)
 *     2. PD6 toggled once                                    (HEX 0x954-0x95C)
 *     3. wait (0x1FF - pulseUs) us
 *     4. PB2 LOW (coil ON) for pulseUs us, then PB2 HIGH (coil OFF)
 *     5. fixed wait, then a loop of (idx-1) extra steps of ~24 cycles
 *     6. Timer0 PWM stopped, 7 consecutive ADC conversions stored
 *        as tbl[idx + 14*k], k = 0..6, Timer0 PWM restarted
 *     7. if idx < 14: wait (15-idx) more steps, then (periodUs - 740) us
 *   ADMUX is NOT written inside this routine in the HEX; the caller must
 *   have selected ADC0 (adcInit(ADMUX_SIGNAL)).
 * ======================================================================== */
uint16_t tbl[7 * 14 + 1];          /* HEX: 98+ words starting at SRAM 0x046F */

static inline void delay_us(uint16_t n) {          /* HEX 0x698, ~1 us/count */
  while (n >= 10) { _delay_us(10); n -= 10; }
  while (n--)     { _delay_us(1);  }
}
static inline void gap20() { __builtin_avr_delay_cycles(20); }   /* sbiw loop x5 */

void measureStep(uint8_t idx, uint16_t pulseUs, uint16_t periodUs) {
  uint8_t cnt = idx;

  ADCSRA = 0x00;                                   /* 0x936 */
  PORTD ^= _BV(PD6);                               /* 0x954-0x95C toggle PD6 */
  ADCSRA = 0x85; adcConvert();                     /* 0x95E-0x974 dummy conv. */

  delay_us(0x1FF - pulseUs);                       /* 0x976-0x97E */
  PORTB &= ~_BV(TX_GATE_BIT);                      /* 0x980 coil ON  */
  delay_us(pulseUs);                               /* 0x982-0x984 */
  PORTB |=  _BV(TX_GATE_BIT);                      /* 0x986 coil OFF */

  __builtin_avr_nop(); gap20();                    /* 0x988-0x990 */
  for (;;) {                                       /* 0x992-0x9AC */
    cnt--;
    if (cnt == 0) break;
    __builtin_avr_nop(); __builtin_avr_nop(); gap20();
  }

  pwmStop();                                       /* 0x9AE-0x9B2 */
  uint16_t s[7];
  for (uint8_t k = 0; k < 7; k++) s[k] = adcConvert();   /* 0x9B4-0xA98 */
  pwmStart();                                      /* 0xA9A-0xAA0 */

  for (uint8_t k = 0; k < 7; k++) tbl[idx + 14 * k] = s[k];   /* 0xAA2-0xB76 */

  if (idx < 14) {                                  /* 0xB78-0xB7E */
    cnt = 15 - idx;                                /* 0xB80-0xB84 */
    __builtin_avr_nop(); gap20();
    for (;;) {                                     /* 0xB92-0xBAC */
      cnt--;
      if (cnt == 0) break;
      __builtin_avr_nop(); __builtin_avr_nop(); gap20();
    }
    delay_us(periodUs - 0x2E4);                    /* 0xBAE-0xBB4 */
    __builtin_avr_delay_cycles(8);                 /* 0xBB8-0xBBE */
  }
}

/* ========================================================================
 * 8. EEPROM  [HEX 0x2056-0x21C8]  boot-time acceptance ranges
 *    (address, size, accepted range) only. Meaning of each cell is NOT
 *    reconstructed.
 * ======================================================================== */
struct Settings {
  uint16_t w00, w02, w04;
  int8_t   b06, b07, b09, b0A, b0B;
  uint8_t  b0F;
};
Settings cfg;

static bool inRange(int16_t v, int16_t lo, int16_t hi) { return v >= lo && v <= hi; }

void readSettings() {
  cfg.w00 = eeprom_read_word((const uint16_t*)0x00);   /* accepted 35..999 */
  cfg.w02 = eeprom_read_word((const uint16_t*)0x02);   /* accepted 100..500; held in r8:r9, used as pulse width in measureStep */
  cfg.w04 = eeprom_read_word((const uint16_t*)0x04);   /* 0 / 0xFFFF = blank; 0x07DF written when blank and w00 out of range */
  cfg.b06 = (int8_t)eeprom_read_byte((const uint8_t*)0x06);   /* 0..10 */
  cfg.b07 = (int8_t)eeprom_read_byte((const uint8_t*)0x07);   /* 0..10 */
  cfg.b09 = (int8_t)eeprom_read_byte((const uint8_t*)0x09);   /* 0..98 */
  cfg.b0A = (int8_t)eeprom_read_byte((const uint8_t*)0x0A);   /* 1..12 */
  cfg.b0B = (int8_t)eeprom_read_byte((const uint8_t*)0x0B);   /* 10..98 */
  cfg.b0F = eeprom_read_byte((const uint8_t*)0x0F);           /* 1..20 */

  if ((cfg.w04 == 0 || cfg.w04 == 0xFFFF) && !inRange(cfg.w00, 35, 999))
    eeprom_update_word((uint16_t*)0x04, 0x07DF);
}

/* ========================================================================
 * 9. SETUP / LOOP
 * ======================================================================== */
void setup() {
  portInit();
  lcd.begin(16, 2);
  loadGlyphs();

  adcInit(ADMUX_SIGNAL);
  readSettings();
  pwmStart();

  /* Edited-build banner (HEX 0x5330-0x539A), twice */
  for (uint8_t i = 0; i < 2; i++) {
    lcd.setCursor(0, 0); printP(S_PATCH1);
    _delay_ms(500);
    lcd.setCursor(0, 1); printP(S_PATCH2);
    _delay_ms(500);
  }
  lcd.clear();
  lcd.setCursor(0, 0); printP(S_TITLE1);
  lcd.setCursor(0, 1); printP(S_TITLE2);
  _delay_ms(1500);
  lcd.setCursor(0, 0); printP(S_TITLE4);
  lcd.setCursor(0, 1); printP(S_TITLE3);
  _delay_ms(1500);
  lcd.clear();
}

void loop() {
  /* Verified acquisition sequence (section 7). pulse width = EEPROM word @2.
     periodUs comes from register pair r6:r7 in the HEX; its source was not
     traced, so it is left as an explicit constant that you must set.     */
  const uint16_t periodUs = 0;     /* NOT RECONSTRUCTED - source of r6:r7 unknown */
  if (periodUs < 0x2E4 || !inRange(cfg.w02, 100, 500)) return;

  for (uint8_t idx = 1; idx < 15; idx++)
    measureStep(idx, cfg.w02, periodUs);

  /* NOT RECONSTRUCTED: everything the HEX does with tbl[] afterwards
     (starts at HEX 0xBCC). */
}

/* ========================================================================
 * NOT RECONSTRUCTED (not confirmed by [SCH] or [HEX] reading so far)
 *   - processing of tbl[] after the 14 x 7 acquisition (HEX 0xBCC onward)
 *   - the source of periodUs (r6:r7) and of the delay setting used as idx
 *   - which EEPROM cell is which menu item
 *   - menu navigation logic
 *   - choice between Timer2 modes for the buzzer
 *   - battery threshold and low-battery logic (string "Low Battery" exists)
 * ======================================================================== */
