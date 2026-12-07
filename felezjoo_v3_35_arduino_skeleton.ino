/*
 * FelezJoo "FULL v3.35" - Arduino skeleton rebuilt from felezjoo_full_edit_3_35.hex
 * ----------------------------------------------------------------------------
 * Target : ATmega328P @ 20 MHz  (delay_ms loop in the HEX = 20000 cycles/ms)
 * Source : machine-code analysis of the HEX (CodeVisionAVR-style C, no Arduino core).
 *
 * WHAT IS VERIFIED FROM THE HEX
 *   - LCD pin map, LCD init sequence, 16x2, custom characters
 *   - Banner / menu / message strings (exact text and order)
 *   - Button pins (PC2..PC5 with pull-ups), PB5 input, Timer0 dual PWM setup
 *   - EEPROM range checks done at boot (see readSettings)
 *   - 21-entry lookup table (flash 0x4D..0x61)
 *
 * WHAT IS NOT RECONSTRUCTED (marked TODO)
 *   - The pulse-induction timing / sampling / ground-balance / discrimination loop
 *   - Menu navigation logic and which button does what
 *   - Meaning of every EEPROM cell (only address, size and accepted range are known)
 *
 * WARNINGS
 *   - Timer0 is reconfigured for PWM below: on the Arduino core this breaks
 *     millis()/delay(). Use _delay_ms()/_delay_us() from <util/delay.h> instead
 *     (F_CPU must be 20000000UL).
 *   - LCD uses PD0/PD1 = Arduino pins 0/1, so Serial cannot be used.
 *   - Not compiled or tested on hardware.
 */

#define F_CPU 20000000UL
#include <avr/pgmspace.h>
#include <avr/eeprom.h>
#include <avr/wdt.h>
#include <util/delay.h>
#include <LiquidCrystal.h>

// ------------------------------------------------------------------ pins ----
// LCD (HD44780, 4-bit): RS=PD0, E=PD1, D4=PD2, D5=PD3, D6=PD4, D7=PB0
const uint8_t LCD_RS = 0, LCD_E = 1, LCD_D4 = 2, LCD_D5 = 3, LCD_D6 = 4, LCD_D7 = 8;
const uint8_t PIN_PD7_OUT = 7;      // driven LOW at LCD init (probably LCD RW)

// Buttons: PC2..PC5 as inputs with pull-up (pressed = LOW). Roles unknown.
const uint8_t BTN_PC2 = A2, BTN_PC3 = A3, BTN_PC4 = A4, BTN_PC5 = A5;

// PB5 (pin 13) is read as an input; PB2/PB3 (pins 10/11) and PB0 are outputs.
const uint8_t PIN_PB5_IN = 13;      // role unknown (signal/sense input)
const uint8_t PIN_PB2_OUT = 10;     // role unknown
const uint8_t PIN_PB3_OUT = 11;     // role unknown

// Timer0 fast-PWM outputs: OC0A = PD6 (pin 6), OC0B = PD5 (pin 5).
// Probably backlight / contrast / buzzer - assignment not verified.
const uint8_t PIN_PWM_A = 6, PIN_PWM_B = 5;

LiquidCrystal lcd(LCD_RS, LCD_E, LCD_D4, LCD_D5, LCD_D6, LCD_D7);

// ------------------------------------------------------- custom characters --
// 9 glyphs in flash (LCD CGRAM holds 8 at a time). #0 is the menu arrow.
const uint8_t GLYPHS[9][8] PROGMEM = {
  {0x08,0x0C,0x1E,0x1F,0x1E,0x0C,0x08,0x00},   // arrow
  {0x00,0x00,0x00,0x00,0x00,0x00,0x03,0x1F},   // rising bar graph steps
  {0x00,0x00,0x00,0x00,0x00,0x03,0x1F,0x1F},
  {0x00,0x00,0x00,0x00,0x03,0x1F,0x1F,0x1F},
  {0x00,0x00,0x00,0x03,0x1F,0x1F,0x1F,0x1F},
  {0x00,0x00,0x03,0x1F,0x1F,0x1F,0x1F,0x1F},
  {0x00,0x03,0x1F,0x1F,0x1F,0x1F,0x1F,0x1F},
  {0x03,0x1F,0x1F,0x1F,0x1F,0x1F,0x1F,0x1F},
  {0x02,0x05,0x04,0x04,0x04,0x14,0x08,0x00}    // note/tick-like symbol
};

// 21-entry descending table found right after the glyphs (flash 0x4D).
// Its length matches the 1..20 range of the EEPROM byte at 0x0F, but its use
// is NOT verified.
const uint8_t TABLE21[21] PROGMEM = {
  0xCD,0xAF,0x96,0x82,0x73,0x64,0x55,0x46,0x38,0x2E,0x24,
  0x1E,0x19,0x15,0x12,0x0F,0x0C,0x09,0x06,0x03,0x00
};

// ---------------------------------------------------------------- strings ---
// Banner (shown at power-up), 16 chars per line, text copied exactly.
const char S_BANNER1[] PROGMEM = " METALLDETECTOR0";
const char S_BANNER2[] PROGMEM = "   FULL v3.35   ";
const char S_BANNER3[] PROGMEM = " Hamid ( IRAN ) ";
const char S_BANNER4[] PROGMEM = "  Designed By:  ";
const char S_BANNER5[] PROGMEM = " on felezjoo f   ";   // (17 chars in the HEX)

// Patch banner added in this edited build (shown twice before the main program).
const char S_PATCH1[]  PROGMEM = "[METALLDETECTOR]";
const char S_PATCH2[]  PROGMEM = "<<<<<<START>>>>>>";

// Main menu, in original order.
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
const char* const MENU[13] PROGMEM = { M0,M1,M2,M3,M4,M5,M6,M7,M8,M9,M10,M11,M12 };

// Status line formats (printf style in the original): "S%u D%u F%u P%u",
// "S%u D%uF%u P%u", "%u (+%u)", "%c%u", "%u.%u", "!      -%u".
// Other messages: "Coil Error !", "Coil Error ", "     Delay:", "  Sensitivity:",
// "Balancing  ", "ID:             ", "    FE:", "NON-FE:", " FERRO:",
// "  High Power !", "   Press OK !", "    DEMO !!!", "Power Off  ", "Low Battery",
// " Old Password :", "Wrong Password !", " New Password :", "Confirm Password",
// "Password Changed", " A    B    C    ", "OFF", "ON ", "<!>".

// -------------------------------------------------------------- EEPROM ------
// Boot-time checks found in main(). Only address, size and accepted range are
// known; names are placeholders.
struct Settings {
  uint16_t w00;   // 35..999
  uint16_t w02;   // 100..500
  uint16_t w04;   // 0 or 0xFFFF = blank; 0x07DF (2015) is written to it at boot
  int8_t   b06;   // 0..10
  int8_t   b07;   // 0..10
  int8_t   b09;   // 0..98
  int8_t   b0A;   // 1..12
  int8_t   b0B;   // 10..98
  uint8_t  b0F;   // 1..20
  bool     w00ok, w02ok, b06ok, b07ok, b09ok, b0Aok, b0Bok, b0Fok;
};
Settings cfg;

void readSettings() {
  cfg.w00 = eeprom_read_word((uint16_t*)0x00);
  cfg.w02 = eeprom_read_word((uint16_t*)0x02);
  cfg.w04 = eeprom_read_word((uint16_t*)0x04);
  cfg.b06 = (int8_t)eeprom_read_byte((uint8_t*)0x06);
  cfg.b07 = (int8_t)eeprom_read_byte((uint8_t*)0x07);
  cfg.b09 = (int8_t)eeprom_read_byte((uint8_t*)0x09);
  cfg.b0A = (int8_t)eeprom_read_byte((uint8_t*)0x0A);
  cfg.b0B = (int8_t)eeprom_read_byte((uint8_t*)0x0B);
  cfg.b0F = eeprom_read_byte((uint8_t*)0x0F);

  cfg.w00ok = (cfg.w00 >= 35 && cfg.w00 < 1000);
  cfg.w02ok = (cfg.w02 >= 100 && cfg.w02 <= 500);
  cfg.b06ok = (cfg.b06 >= 0 && cfg.b06 <= 10);
  cfg.b07ok = (cfg.b07 >= 0 && cfg.b07 <= 10);
  cfg.b09ok = (cfg.b09 >= 0 && cfg.b09 < 99);
  cfg.b0Aok = (cfg.b0A >= 1 && cfg.b0A <= 12);
  cfg.b0Bok = (cfg.b0B >= 10 && cfg.b0B < 99);
  cfg.b0Fok = (cfg.b0F >= 1 && cfg.b0F <= 20);

  // Original: if word@4 is blank (0 or 0xFFFF) and word@0 is out of range,
  // the magic 2015 is written to word@4 (factory-default path follows).
  if ((cfg.w04 == 0 || cfg.w04 == 0xFFFF) && !cfg.w00ok) {
    eeprom_update_word((uint16_t*)0x04, 0x07DF);
  }
  // TODO: factory defaults (jump target 0x2230 in the HEX) not reconstructed.
}

// ----------------------------------------------------------------- helpers --
void printP(const char* p) {                    // print a PROGMEM string
  lcd.print((const __FlashStringHelper*)p);
}

void loadGlyphs() {
  uint8_t buf[8];
  for (uint8_t i = 0; i < 8; i++) {
    memcpy_P(buf, GLYPHS[i], 8);
    lcd.createChar(i, buf);
  }
}

// Timer0 dual fast-PWM as set in the HEX: TCCR0A=0xA3, TCCR0B=0x02 (clk/8).
void pwmStart() { TCCR0A = 0xA3; TCCR0B = 0x02; }
void pwmStop()  { TCCR0A = 0x00; TCCR0B = 0x00; }
void setPwmA(uint8_t v) { OCR0A = v; }          // PD6
void setPwmB(uint8_t v) { OCR0B = v; }          // PD5

bool pressed(uint8_t pin) { return digitalRead(pin) == LOW; }

// ------------------------------------------------------------------ setup ---
void setup() {
  wdt_disable();                                 // original clears the watchdog at reset

  pinMode(PIN_PD7_OUT, OUTPUT);  digitalWrite(PIN_PD7_OUT, LOW);
  pinMode(PIN_PB2_OUT, OUTPUT);
  pinMode(PIN_PB3_OUT, OUTPUT);
  pinMode(PIN_PB5_IN, INPUT);
  pinMode(PIN_PWM_A, OUTPUT);
  pinMode(PIN_PWM_B, OUTPUT);

  pinMode(BTN_PC2, INPUT_PULLUP);
  pinMode(BTN_PC3, INPUT_PULLUP);
  pinMode(BTN_PC4, INPUT_PULLUP);
  pinMode(BTN_PC5, INPUT_PULLUP);

  lcd.begin(16, 2);
  loadGlyphs();

  // Edited-build banner, shown twice
  for (uint8_t i = 0; i < 2; i++) {
    lcd.setCursor(0, 0); printP(S_PATCH1);
    _delay_ms(500);
    lcd.setCursor(0, 1); printP(S_PATCH2);
    _delay_ms(500);
  }

  // Original power-up splash
  lcd.clear();
  lcd.setCursor(0, 0); printP(S_BANNER1);
  lcd.setCursor(0, 1); printP(S_BANNER2);
  _delay_ms(1500);
  lcd.setCursor(0, 0); printP(S_BANNER4);
  lcd.setCursor(0, 1); printP(S_BANNER3);
  _delay_ms(1500);

  readSettings();
  pwmStart();
  // TODO: apply BackLight / Contrast / Volume to OCR0A / OCR0B once their
  //       EEPROM cells and PWM channel assignment are confirmed.
}

// ------------------------------------------------------------------- loop ---
void loop() {
  // TODO: not reconstructed from the HEX:
  //   - TX pulse generation and sample/hold timing (cycle-counted delay loops)
  //   - reading the detector signal (PB5 and/or other inputs)
  //   - ground balance, iron reject, discrimination (FE / NON-FE / FERRO)
  //   - menu navigation with the four buttons (PC2..PC5)
  //   - low-battery and coil-error checks
}
