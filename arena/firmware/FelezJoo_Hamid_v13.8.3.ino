/* =====================================================================
 *  FelezJoo PI Metal Detector - طرح مهندس حمید
 *  Firmware v13.8.3-Hamid  (optimized / bug-fixed build of v13.7.14)
 *  MCU: ATmega328P @ 20 MHz (external crystal)
 *
 *  تغییرات اصلی نسبت به v13.7.14:
 *   1) رفع باگ EEPROM: طول بلوک تنظیمات (156) با داده واقعی (154) نمی‌خواند
 *      و در نتیجه تنظیمات و کالیبراسیون هرگز ذخیره نمی‌شد.
 *   2) زمان‌بندی دقیق PPS با تایمر 2 (فرکانس پالس دیگر به بار پردازشی و
 *      نمایشگر وابسته نیست؛ صفرکردن/کالیبراسیون/جستجو همگی با همان PPS).
 *   3) رفع بایاس شیفت حسابی در ردیابی baseline (baseline فقط به سمت پایین
 *      حرکت می‌کرد و پس از مدتی بوق کاذب ایجاد می‌شد). اکنون دقت Q8 دارد.
 *   4) صدا: تایمر 1 فقط هنگام تغییر فرکانس دوباره تنظیم می‌شود (حذف کلیک و
 *      قطع و وصل صدا در هر فریم).
 *   5) EMA برای ID/AC از اولین نمونه شروع می‌شود (نه از صفر) => ID سریع‌تر و
 *      دقیق‌تر.
 *   6) درایور LCD حدود ۷ برابر سریع‌تر (کمتر شدن لرزش زمانی پالس).
 *   7) نمایش و بوق «OVERLOAD» به‌جای پیغام گمراه‌کننده TX Error و سکوت
 *      روی فلز بزرگ/نزدیک.
 *   8) کلید راست دیگر به‌صورت تصادفی NS را ذخیره/پاک نمی‌کند (فقط OK)،
 *      و بعد از ذخیره NS پیغام تایید/خطا نمایش داده می‌شود.
 *   9) غیرفعال کردن Watchdog در ابتدای راه‌اندازی (جلوگیری از ریست حلقه‌ای).
 *  10) قابل کامپایل هم در Arduino IDE و هم با avr-gcc خالص.
 *
 *  v13.8.1: پایه‌ها دقیقاً مطابق شماتیک PCB_Project1 (Altium) اصلاح شد:
 *   - TX از طریق BS170 معکوس می‌شود: PB2=LOW => IRF840 روشن (پالس).
 *   - صدا روی PB3/OC2A (پایه ۱۷) است، نه PB1 (PB1 در شماتیک آزاد است).
 *   - D7 نمایشگر روی PD5 (پایه ۱۱)؛ PD6 = نور پس‌زمینه (R21).
 *   - کلیدها: DOWN=PC2 RIGHT=PC3 UP=PC4 LEFT=PC5 OK=PB5.
 *   - PC1 = تقسیم ولتاژ باتری (R19=22K / R20=4K7 از VCC18).
 *   - تایمبیس به تایمر 1 منتقل شد (تایمر 2 برای صدا لازم است).
 *  v13.8.2: مطابق نقشه PCB واقعی (FelezJoo PI 77x70mm):
 *   - D7 = PD5 (پایه ۱۱) و کنتراست VO = PB0 (پایه ۱۴) از R1 1K + C1 10uF.
 *     PB0 خروجی PWM سخت‌افزاری ندارد => PWM نرم‌افزاری با وقفه‌های تایمر 0.
 *  v13.8.3: انتخاب برد با BOARD_VARIANT (فقط D7 و کنتراست بین دو برد فرق دارند):
 *   - BOARD_FLEZJOO5 : PCB «FLEZJOO5» (IRF840 + LF357 + L7812/L7805) و شماتیک PDF
 *                      D7 = PB0 (پایه ۱۴)، VO = PD5 (پایه ۱۱) از 1K.
 *   - BOARD_PI_77x70 : PCB «FelezJoo PI 77x70mm» (IRF740/IRFP460 + 7812/7805)
 *                      D7 = PD5 (پایه ۱۱)، VO = PB0 (پایه ۱۴) از R1 1K.
 * ===================================================================== */

#undef F_CPU
#define F_CPU 20000000UL

#include <avr/io.h>
#include <avr/wdt.h>
#include <avr/interrupt.h>
#include <avr/eeprom.h>
#include <avr/pgmspace.h>
#include <util/delay.h>
#include <string.h>
#include <stdint.h>

/* =====================================================================
 * PINOUT — طبق شماتیک (Sheet1.SchDoc)
 * ===================================================================== */

/* ---- انتخاب برد: فقط یکی را فعال بگذارید ---- */
#define BOARD_FLEZJOO5 1
#define BOARD_PI_77x70 2
#ifndef BOARD_VARIANT
#define BOARD_VARIANT BOARD_FLEZJOO5
#endif

// --- LCD 16x2 (4-bit) ---
#define LCD_RS_PIN PD0 // پایه ۲ میکرو  -> LCD 4
#define LCD_E_PIN  PD1 // پایه ۳ میکرو  -> LCD 6
#define LCD_D4_PIN PD2 // پایه ۴ میکرو  -> LCD 11
#define LCD_D5_PIN PD3 // پایه ۵ میکرو  -> LCD 12
#define LCD_D6_PIN PD4 // پایه ۶ میکرو  -> LCD 13
#if BOARD_VARIANT == BOARD_FLEZJOO5
#define LCD_D7_ON_PORTB 1 // D7 = PB0، پایه ۱۴ میکرو -> LCD 14
#define LCD_D7_PIN PB0
#define LCD_VO_PIN PD5    // پایه ۱۱ میکرو -> 1K -> LCD 3 (کنتراست)
#define LCD_VO_PORT PORTD
#define LCD_VO_DDR  DDRD
#elif BOARD_VARIANT == BOARD_PI_77x70
#define LCD_D7_ON_PORTB 0 // D7 = PD5، پایه ۱۱ میکرو -> LCD 14
#define LCD_D7_PIN PD5
#define LCD_VO_PIN PB0    // پایه ۱۴ میکرو -> R1 1K (+C1 10uF به زمین) -> LCD 3 (کنتراست)
#define LCD_VO_PORT PORTB
#define LCD_VO_DDR  DDRB
#else
#error "BOARD_VARIANT نامعتبر است"
#endif
#define LCD_BL_PIN PD6 // پایه ۱۲ میکرو -> R21 1K + C25 -> LCD 15 (نور پس‌زمینه)

// --- TX & Audio (PORTB) ---
#define TX_PIN      PB2 // پایه ۱۶ میکرو -> گیت BS170 (R4 4K7 بالاکش) -> IRF840
#define TX_ACTIVE_LOW 1 // BS170 معکوس‌کننده است: PB2=LOW => ماسفت قدرت روشن
#define AUDIO_PIN   PB3 // پایه ۱۷ میکرو (OC2A) -> R18 2K2 -> BC337 -> بلندگو
#define UNUSED_PORTB_MASK ((1<<PB1)|(1<<PB4)) // پایه‌های ۱۵ و ۱۸ آزاد

// --- Keys (active-low, internal pull-ups) ---
#define KEY_DOWN_PIN  PC2 // پایه ۲۵ میکرو
#define KEY_RIGHT_PIN PC3 // پایه ۲۶ میکرو
#define KEY_UP_PIN    PC4 // پایه ۲۷ میکرو
#define KEY_LEFT_PIN  PC5 // پایه ۲۸ میکرو
#define KEY_OK_PIN    PB5 // پایه ۱۹ میکرو (روی PORTB)
#define KEY_MASK_C ((1<<KEY_DOWN_PIN)|(1<<KEY_RIGHT_PIN)|(1<<KEY_UP_PIN)|(1<<KEY_LEFT_PIN))
#define KEY_MASK_B (1<<KEY_OK_PIN)

// --- ADC ---
#define ADC_CH_SIGNAL  0    // PC0, پایه ۲۳ میکرو (خروجی LF357 از تقسیم R8/R7)
#define ADC_CH_BATT    1    // PC1, پایه ۲۴ میکرو (VCC18 از تقسیم R19/R20)
#define ADC_CH_BANDGAP 0x0E // مرجع داخلی 1.1V جهت اندازه‌گیری دقیق Vcc
#define BATT_DIV_TOP_OHM    22000UL   // R19
#define BATT_DIV_BOT_OHM     4700UL   // R20

/* ===================================================================== */
#define FW_VERSION_STR       "v13.8.3-Hamid"
#define TX_PPS_DEFAULT       200
#define TX_PW_DEFAULT_US     150
#define TX_PW_MIN_US         150
#define TX_PW_MAX_US         250
#define TX_PPS_MIN           50
#define TX_PPS_MAX           300

#define ADC_PRESCALER_BITS   ((1<<ADPS2)|(1<<ADPS1)|(1<<ADPS0))   // /128 -> 156 kHz
#define ADC_CONV_US          83                                   // 13 ADC clocks

#define TAP_INTERVAL_01_US   90
#define TAP_INTERVAL_12_US   100
#define TAP_INTERVAL_23_US   120

#define DELAY_MIN_US         5
#define DELAY_MAX_US         250
#define DELAY_DEFAULT_US     20

#define ADC_SAT_LEVEL        1015
#define FILTER_IIR_SHIFT     2
#define NOISE_ALPHA_SHIFT    4
#define BASELINE_ALPHA_SHIFT 8
#define NOISE_GATE_MULT      6
#define NOISE_GATE_MIN       40

#define MEDIAN_WIN           5
#define FIFO_CORR_LEN        4

#define THRESHOLD_MIN        120   // حد آستانه برای جلوگیری از بوق نویز
#define THRESHOLD_MAX        4000
#define STRENGTH_OVERLOAD    3000
#define STABLE_FRAMES        6
#define OVERLOAD_FRAMES      4

#define NOSENS_REJECT_SCORE  100000L
#define NEG_RATIO_IRON_GATE  180
#define NEG_RATIO_PENALTY    100000L

#define LDA_DELTA_CLAMP      100000L
#define SCORE_INVALID        0x7FFFFFFFL

#define EEPROM_MAGIC         0xF379u
#define EEPROM_VERSION       21
#define EEPROM_BASE          2

#define NS_MAX_PROFILES      4
#define NS_ID_TOLERANCE      14
#define NS_AC_TOLERANCE      180

#define GOLD_MODEL_COUNT     4
#define TAP_COUNT            4

/* طول دقیق داده سریال‌شده (قبلا اشتباها 156 تعریف شده بود) */
#define LDA_MODEL_BYTES       (5*4 + 1)
#define EEPROM_PAYLOAD_BYTES  (13 + (GOLD_MODEL_COUNT+1)*LDA_MODEL_BYTES + 1 + NS_MAX_PROFILES*8 + 2)
#define EEPROM_SETTINGS_BYTES (EEPROM_PAYLOAD_BYTES + 2)

#define MENU_TICK_MS         20
#define AUTOSAVE_IDLE_MS     2000

#define CAL_FRAMES_PER_STEP  8
#define CAL_STEPS            16

#define CAL_VAR_MIN          100L
#define CAL_VAR_MAX          1000000L
#define CAL_DET_MIN          1000L
#define CAL_INV_MAX          10000L
#define CAL_SCALE            1000000L

#define BANDGAP_MV           1100UL

/* تایمر 1: شمارنده آزاد 16 بیتی با پیش‌تقسیم 256 => هر تیک 12.8us (سرریز هر 839ms) */
#define TB_PRESCALER         256UL
#define TB_TICKS_PER_SEC     (F_CPU / TB_PRESCALER)
#define CONTRAST_DEFAULT     0      /* 0 = VO ثابت 0V (بدون PWM، کمترین نویز) */
#define CONTRAST_MAX         9

#define LCD_REFRESH_HZ       10
#define BATT_PERIOD_FRAMES   250


namespace FelezJoo {

/* ==================== TYPE DEFINITIONS ==================== */
typedef struct { int32_t x; uint8_t primed; } ema_t;

typedef struct {
    uint16_t tap_raw[TAP_COUNT];
    int16_t  tap_signed[TAP_COUNT];
    int16_t  baseline_tap[TAP_COUNT];
    uint8_t  baseline_ready;
} sampling_state_t;

typedef struct {
    int32_t  center_id;
    int32_t  center_ac;
    int32_t  inv_cov_xx;
    int32_t  inv_cov_xy;
    int32_t  inv_cov_yy;
    uint8_t  valid;
} lda_model_t;

typedef enum { CLS_SOIL=0, CLS_IRON, CLS_NONFE, CLS_GOLD } detect_class_t;

typedef struct {
    detect_class_t cls;
    int32_t score_soil, score_gold, best_gold_idx;
    uint8_t gold_valid;
    int32_t strength, id, ac, neg_ratio;
    uint8_t ns_rejected, void_active, void_meter, overload;
} detect_result_t;

typedef struct {
    uint8_t     version;
    uint16_t    frequency;
    uint16_t    pulse_width;
    uint16_t    delay_us;
    uint8_t     iron_reject, soil_reject, sens, gold_mode, tone;
    lda_model_t model_gold[GOLD_MODEL_COUNT];
    lda_model_t model_soil;
    uint8_t     gold_count, ns_count;
    int32_t     ns_id[NS_MAX_PROFILES];
    int32_t     ns_ac[NS_MAX_PROFILES];
    uint8_t     void_mode;
    uint8_t     contrast;
} settings_t;

typedef enum { KEY_NONE=0, KEY_OK, KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT } keycode_t;
typedef enum { CAL_NONE=0, CAL_GOLD_1, CAL_GOLD_2, CAL_GOLD_3, CAL_GOLD_4, CAL_SOIL } cal_target_t;
typedef struct { int64_t sum_id, sum_ac, sum_id2, sum_ac2, sum_id_ac; uint16_t count; } acc_t;

typedef enum {
    MI_FREQUENCY=0, MI_PW, MI_DELAY, MI_TONE, MI_CONTRAST, MI_IRON, MI_SOIL, MI_SENS, MI_GOLDMODE,
    MI_NS_CAPTURE, MI_NS_CLEAR, MI_VOID_MODE,
    MI_CAL_GOLD1, MI_CAL_GOLD2, MI_CAL_GOLD3, MI_CAL_GOLD4, MI_CAL_SOIL, MI_CAL_CLEAR,
    MI_SAVE_EXIT, MI_COUNT
} menu_item_t;

/* ==================== GLOBAL VARIABLES ==================== */
static settings_t       cfg;
static sampling_state_t g_smp;
static ema_t s_ema_strength, s_ema_id, s_ema_ac;

static detect_class_t s_stable_cls    = CLS_SOIL;
static detect_class_t s_candidate_cls = CLS_SOIL;
static uint8_t        s_candidate_cnt = 0;

static uint8_t  s_settings_dirty;
static uint16_t s_idle_ms;

static int32_t  s_base_q8[TAP_COUNT];          // baseline با 8 بیت اعشار
static int16_t  s_tap_hist[TAP_COUNT][3];
static int16_t  s_tap_iir[TAP_COUNT];
static int16_t  s_fifo_corr[TAP_COUNT][FIFO_CORR_LEN];
static uint8_t  s_fifo_pos = 0;
static uint8_t  s_hist_pos = 0;
static uint16_t s_noise_floor;

static uint16_t s_ns_hit_count = 0;
static uint8_t  s_ns_last_match = 0;

static uint8_t  s_settings_reset = 0;
static uint8_t  s_eeprom_buf[EEPROM_SETTINGS_BYTES];

static keycode_t s_key_last = KEY_NONE;
static uint16_t  s_key_hold = 0;

static int32_t s_win[MEDIAN_WIN]; static uint8_t s_win_idx=0, s_win_filled=0;

static uint16_t s_audio_freq = 0;

static volatile uint16_t s_tb_ovf = 0;
static uint32_t s_next_frame = 0;

/* ==================== FORWARD DECLARATIONS ==================== */
static void settings_save(void);
static void settings_touch(void);

/* ==================== SMALL HELPERS ==================== */
static inline int32_t clamp_i32(int32_t v,int32_t lo,int32_t hi){ return (v<lo)?lo:((v>hi)?hi:v); }
static inline int32_t abs_i32(int32_t v) { return (v<0)?-v:v; }
static inline int16_t sat_i16(int32_t v) { return (int16_t)clamp_i32(v, -32768L, 32767L); }
/* شیفت حسابی با گرد کردن (حذف بایاس منفی شیفت ساده روی اعداد منفی) */
static inline int32_t asr_round(int32_t v, uint8_t s) { return (v + (1L << (s-1))) >> s; }

static void wdt_delay_ms(uint16_t ms) { while (ms--) { wdt_reset(); _delay_ms(1); } }

/* ==================== TIME BASE (Timer1) ==================== */
ISR(TIMER1_OVF_vect) { s_tb_ovf++; }

static void timebase_init(void) {
    TIMSK1 = 0;
    TCCR1A = 0;                          // normal mode, بدون خروجی
    TCCR1B = (1<<CS12);                  // clk/256
    TCCR1C = 0;
    TCNT1  = 0;
    TIFR1  = (1<<TOV1)|(1<<OCF1A)|(1<<OCF1B)|(1<<ICF1);
    TIMSK1 = (1<<TOIE1);
}

static uint32_t ticks_now(void) {
    uint8_t sreg = SREG; cli();
    uint16_t hi = s_tb_ovf;
    uint16_t lo = TCNT1;
    if ((TIFR1 & (1<<TOV1)) && lo < 0x8000u) hi++;
    SREG = sreg;
    return ((uint32_t)hi << 16) | lo;
}

static uint32_t frame_period_ticks(void) {
    return (TB_TICKS_PER_SEC + cfg.frequency/2) / cfg.frequency;
}

static void frame_sync_reset(void) { s_next_frame = ticks_now(); }

/* انتظار تا شروع فریم بعدی؛ اگر عقب افتاده باشیم (منو، بوق، ...) دوباره همگام می‌شود */
static void frame_wait(void) {
    uint32_t period = frame_period_ticks();
    s_next_frame += period;
    int32_t late = (int32_t)(ticks_now() - s_next_frame);
    if (late > (int32_t)period) { frame_sync_reset(); return; }
    while ((int32_t)(ticks_now() - s_next_frame) < 0) { wdt_reset(); }
}

/* ==================== LCD DRIVER ==================== */
#if LCD_D7_ON_PORTB
#define LCD_DATA_MASK_D ((1<<LCD_D4_PIN)|(1<<LCD_D5_PIN)|(1<<LCD_D6_PIN))
#define LCD_DDRB_BITS   (1<<LCD_D7_PIN)
#define LCD_DDRD_VO     (1<<LCD_VO_PIN)
#define LCD_DDRB_VO     0
#else
#define LCD_DATA_MASK_D ((1<<LCD_D4_PIN)|(1<<LCD_D5_PIN)|(1<<LCD_D6_PIN)|(1<<LCD_D7_PIN))
#define LCD_DDRB_BITS   0
#define LCD_DDRD_VO     0
#define LCD_DDRB_VO     (1<<LCD_VO_PIN)
#endif

static void lcd_nibble(uint8_t n) {
    uint8_t d = PORTD & ~LCD_DATA_MASK_D;
    if (n & 0x01) d |= (1<<LCD_D4_PIN);
    if (n & 0x02) d |= (1<<LCD_D5_PIN);
    if (n & 0x04) d |= (1<<LCD_D6_PIN);
#if LCD_D7_ON_PORTB
    PORTD = d;
    if (n & 0x08) PORTB |= (1<<LCD_D7_PIN); else PORTB &= ~(1<<LCD_D7_PIN);
#else
    if (n & 0x08) d |= (1<<LCD_D7_PIN);
    PORTD = d;
#endif
    _delay_us(1);
    PORTD |= (1<<LCD_E_PIN);
    _delay_us(1);                        // PW(E) >= 450ns
    PORTD &= ~(1<<LCD_E_PIN);
    _delay_us(1);
}

static void lcd_byte(uint8_t b, uint8_t rs) {
    if (rs) PORTD |= (1<<LCD_RS_PIN); else PORTD &= ~(1<<LCD_RS_PIN);
    lcd_nibble(b >> 4);
    lcd_nibble(b & 0x0F);
    _delay_us(50);                       // HD44780: 37us per instruction (+margin)
}

static void lcd_init(void) {
    DDRD |= (1<<LCD_RS_PIN)|(1<<LCD_E_PIN)|LCD_DATA_MASK_D;
    DDRB |= LCD_DDRB_BITS;
    PORTD &= ~((1<<LCD_E_PIN)|(1<<LCD_RS_PIN));
    wdt_delay_ms(100);

    lcd_nibble(0x03); _delay_ms(5);
    lcd_nibble(0x03); _delay_ms(5);
    lcd_nibble(0x03); _delay_us(150);
    lcd_nibble(0x02); _delay_ms(2);

    lcd_byte(0x28, 0); _delay_ms(1);     // 4-bit, 2 lines, 5x8
    lcd_byte(0x08, 0); _delay_ms(1);     // display off
    lcd_byte(0x01, 0); _delay_ms(3);     // clear
    lcd_byte(0x06, 0); _delay_ms(1);     // entry mode
    lcd_byte(0x0C, 0); _delay_ms(1);     // display on, cursor off
}

/* کنتراست: PWM نرم‌افزاری روی پایه VO (تایمر 0، clk/8 => 9.8kHz، صاف‌شده با R1/C1).
 * در پنجره نمونه‌برداری وقفه‌ها بسته‌اند، پس VO در آن لحظه سوئیچ نمی‌کند.
 * مقدار 0 => خروجی ثابت LOW (VO=0V، بدون هیچ وقفه‌ای).
 * تایمر 0 در این firmware برای millis()/delay() آردوینو استفاده نمی‌شود. */
ISR(TIMER0_COMPA_vect) { LCD_VO_PORT |=  (1<<LCD_VO_PIN); }
ISR(TIMER0_COMPB_vect) { LCD_VO_PORT &= ~(1<<LCD_VO_PIN); }

static void lcd_contrast_apply(uint8_t level) {
    TIMSK0 = 0;
    LCD_VO_DDR |= (1<<LCD_VO_PIN);
    if (level == 0) {
        TCCR0A = 0; TCCR0B = 0;
        LCD_VO_PORT &= ~(1<<LCD_VO_PIN);
        return;
    }
    if (level > CONTRAST_MAX) level = CONTRAST_MAX;
    OCR0A  = 0;                                         // شروع دوره => HIGH
    OCR0B  = (uint8_t)(level * 12u);                    // 0.23V در هر پله
    TCCR0A = (1<<WGM01)|(1<<WGM00);                     // Fast PWM، بدون خروجی سخت‌افزاری
    TCCR0B = (1<<CS01);                                 // clk/8
    TIFR0  = (1<<OCF0A)|(1<<OCF0B)|(1<<TOV0);
    TIMSK0 = (1<<OCIE0A)|(1<<OCIE0B);
}

static void lcd_backlight(uint8_t on) {
    DDRD |= (1<<LCD_BL_PIN);
    if (on) PORTD |= (1<<LCD_BL_PIN); else PORTD &= ~(1<<LCD_BL_PIN);
}

static void lcd_clear(void)        { lcd_byte(0x01,0); _delay_ms(2); }
static void lcd_goto(uint8_t row, uint8_t col) { lcd_byte(0x80 | ((row?0x40:0) + (col & 0x0F)), 0); }
static void lcd_putc(char c)       { lcd_byte((uint8_t)c,1); }
static void lcd_puts16(const char *s) {
    uint8_t i=0; while(i<16 && s[i]) { lcd_putc(s[i++]); } while(i<16){ lcd_putc(' '); i++; }
}
static void lcd_puts16_P(const char *s) {
    uint8_t i=0;
    while(i<16) { char c = (char)pgm_read_byte(s+i); if(!c) break; lcd_putc(c); i++; }
    while(i<16) { lcd_putc(' '); i++; }
}
static void lcd_msg2_P(const char *l1, const char *l2) {
    lcd_goto(0,0); lcd_puts16_P(l1); lcd_goto(1,0); lcd_puts16_P(l2);
}

/* ==================== KEYPAD DRIVER ==================== */
static void keys_init(void) {
    DDRC  &= ~KEY_MASK_C;
    PORTC |=  KEY_MASK_C;
    DDRB  &= ~KEY_MASK_B;
    PORTB |=  KEY_MASK_B;
}

static keycode_t keys_raw(void) {
    if (!(PINB & (1<<KEY_OK_PIN)))  return KEY_OK;
    uint8_t p = PINC;
    if (!(p & (1<<KEY_UP_PIN)))    return KEY_UP;
    if (!(p & (1<<KEY_DOWN_PIN)))  return KEY_DOWN;
    if (!(p & (1<<KEY_LEFT_PIN)))  return KEY_LEFT;
    if (!(p & (1<<KEY_RIGHT_PIN))) return KEY_RIGHT;
    return KEY_NONE;
}

static keycode_t keys_get_press(void) {
    keycode_t now = keys_raw();
    if (now == KEY_NONE) { s_key_last = KEY_NONE; s_key_hold = 0; return KEY_NONE; }
    if (now != s_key_last) {
        wdt_delay_ms(20);
        if (keys_raw() == now) { s_key_last = now; s_key_hold = 0; return now; }
    }
    return KEY_NONE;
}

static keycode_t keys_get_repeat(void) {
    keycode_t now = keys_raw();
    if (now == KEY_NONE) { s_key_last = KEY_NONE; s_key_hold = 0; return KEY_NONE; }
    if (now != s_key_last) {
        wdt_delay_ms(20);
        if (keys_raw() == now) { s_key_last = now; s_key_hold = 0; return now; }
        return KEY_NONE;
    }
    s_key_hold++;
    if (s_key_hold == 25) return now;
    if (s_key_hold > 25 && (s_key_hold % 10) == 0) return now;
    return KEY_NONE;
}

static void keys_reset(void) { s_key_last = KEY_NONE; s_key_hold = 0; }

static void keys_wait_release(void) {
    uint8_t stable = 0;
    while (stable < 3) {
        wdt_delay_ms(10);
        if (keys_raw() == KEY_NONE) stable++; else stable = 0;
    }
    keys_reset();
}

static void keys_wait_ok(void) {
    keys_wait_release();
    while (keys_get_press() != KEY_OK) wdt_delay_ms(20);
    keys_wait_release();
}

/* ==================== ADC & VCC MONITOR ==================== */
static void adc_init(void) {
    DIDR0  = (1<<ADC0D)|(1<<ADC1D);      // قطع بافر دیجیتال PC0/PC1 (نویز کمتر)
    ADMUX  = (1<<REFS0) | (ADC_CH_SIGNAL & 0x0F);
    ADCSRA = (1<<ADEN) | ADC_PRESCALER_BITS;
    ADCSRA |= (1<<ADSC);
    while (ADCSRA & (1<<ADSC));
}

static inline uint16_t adc_read(uint8_t ch) {
    ADMUX = (ADMUX & 0xF0) | (ch & 0x0F);
    ADCSRA |= (1<<ADSC);
    while (ADCSRA & (1<<ADSC));
    return ADC;
}

/* ولتاژ VCC18 (بعد از دیود D1) به میلی‌ولت؛ Vcc واقعی با bandgap اندازه‌گیری می‌شود */
static uint16_t battery_read_mv(void) {
    uint16_t sum = 0;
    adc_read(ADC_CH_BANDGAP);
    _delay_us(300);
    for (uint8_t i = 0; i < 8; i++) sum += adc_read(ADC_CH_BANDGAP);
    uint16_t bg = sum / 8;
    if (bg < 10) bg = 10;
    uint32_t vcc_mv = (BANDGAP_MV * 1024UL) / bg;
    if (vcc_mv > 6000UL) vcc_mv = 6000UL;

    adc_read(ADC_CH_BATT);
    sum = 0;
    for (uint8_t i = 0; i < 8; i++) sum += adc_read(ADC_CH_BATT);
    adc_read(ADC_CH_SIGNAL);
    uint32_t mv = ((uint32_t)sum * vcc_mv / 8192UL)
                  * (BATT_DIV_TOP_OHM + BATT_DIV_BOT_OHM) / BATT_DIV_BOT_OHM;
    if (mv > 65000UL) mv = 65000UL;
    return (uint16_t)mv;
}

/* ==================== AUDIO (PB3 / OC2A) ==================== */
/* تایمر 2 در حالت CTC با toggle روی OC2A: f = F_CPU / (2*N*(OCR2A+1)) */
static void audio_stop(void) {
    TCCR2A = 0; TCCR2B = 0;
    PORTB &= ~(1<<AUDIO_PIN);
    s_audio_freq = 0;
}

static void audio_init(void) {
    PORTB &= ~(1<<AUDIO_PIN);
    DDRB  |=  (1<<AUDIO_PIN);
    TIMSK2 = 0; ASSR = 0;
    audio_stop();
}

static void audio_tone(uint16_t freq_hz) {
    static const uint16_t presc[7] PROGMEM = {1, 8, 32, 64, 128, 256, 1024};
    if (freq_hz < 50) { audio_stop(); return; }
    if (freq_hz == s_audio_freq) return;   // بدون تغییر => بدون کلیک
    uint8_t cs = 7; uint32_t top = 255;
    for (uint8_t i = 0; i < 7; i++) {
        uint32_t n = pgm_read_word(&presc[i]);
        uint32_t t = (F_CPU + n * freq_hz) / (2UL * n * freq_hz);
        if (t >= 1 && t <= 256) { cs = i + 1; top = t - 1; break; }
    }
    uint8_t sreg = SREG; cli();
    TCCR2A = (1<<COM2A0) | (1<<WGM21);   // CTC, toggle OC2A
    OCR2A  = (uint8_t)top;
    if (TCNT2 > OCR2A) TCNT2 = 0;
    TCCR2B = cs;                         // CS2[2:0]
    SREG = sreg;
    s_audio_freq = freq_hz;
}

static void audio_beep(uint16_t freq, uint16_t ms) {
    if (freq < 50) return;
    audio_tone(freq); wdt_delay_ms(ms); audio_stop();
}

/* ==================== TX PULSE (PB2) ==================== */
/* حلقه 4 سیکلی => 5 دور در هر میکروثانیه در 20MHz */
static inline void delay_us_var(uint16_t us) {
    uint32_t n32 = (uint32_t)us * (F_CPU / 4000000UL);
    if (n32 == 0) return;
    if (n32 > 65535UL) n32 = 65535UL;
    uint16_t n = (uint16_t)n32;
    asm volatile ("1: sbiw %0, 1\n\t brne 1b\n\t" : "+w" (n) : : "cc");
}

#if TX_ACTIVE_LOW
#define TX_ON()  (PORTB &= ~(1<<TX_PIN))
#define TX_OFF() (PORTB |=  (1<<TX_PIN))
#else
#define TX_ON()  (PORTB |=  (1<<TX_PIN))
#define TX_OFF() (PORTB &= ~(1<<TX_PIN))
#endif

static void tx_init(void) {
    TX_OFF();
    DDRB |= (1<<TX_PIN);
}

static inline void tx_pulse(void) {
    TX_ON();
    delay_us_var(cfg.pulse_width);
    TX_OFF();
}

/* ==================== SAMPLING ==================== */
static void sampling_filter_reset(void) {
    memset(s_tap_hist,0,sizeof(s_tap_hist));
    memset(s_tap_iir,0,sizeof(s_tap_iir));
    memset(s_fifo_corr,0,sizeof(s_fifo_corr));
    s_fifo_pos=0; s_hist_pos=0; s_noise_floor=8;
}

static void sampling_init(void) { memset(&g_smp,0,sizeof(g_smp)); memset(s_base_q8,0,sizeof(s_base_q8)); sampling_filter_reset(); }

static int16_t median3_i16(int16_t a, int16_t b, int16_t c) {
    if (a>b) { int16_t t=a; a=b; b=t; }
    if (b>c) { b=c; }
    return (a>b) ? a : b;
}

/* یک فریم: پالس + 4 نمونه. خروجی 0 یعنی اشباع (Overload) */
static uint8_t sampling_run(void) {
    uint16_t tap_raw[TAP_COUNT];
    uint8_t sreg = SREG; cli();
    tx_pulse();
    delay_us_var(cfg.delay_us);
    tap_raw[0] = adc_read(ADC_CH_SIGNAL);
    delay_us_var(TAP_INTERVAL_01_US - ADC_CONV_US);
    tap_raw[1] = adc_read(ADC_CH_SIGNAL);
    delay_us_var(TAP_INTERVAL_12_US - ADC_CONV_US);
    tap_raw[2] = adc_read(ADC_CH_SIGNAL);
    delay_us_var(TAP_INTERVAL_23_US - ADC_CONV_US);
    tap_raw[3] = adc_read(ADC_CH_SIGNAL);
    SREG = sreg;

    uint8_t sat_count = 0;
    for (uint8_t i = 0; i < TAP_COUNT; i++) {
        g_smp.tap_raw[i] = tap_raw[i];
        if (tap_raw[i] > ADC_SAT_LEVEL) sat_count++;
    }
    if (sat_count >= 2) {
        memset(g_smp.tap_signed, 0, sizeof(g_smp.tap_signed));
        return 0;
    }
    if (!g_smp.baseline_ready) {
        memset(g_smp.tap_signed, 0, sizeof(g_smp.tap_signed));
        return 1;
    }

    uint16_t raw_strength = 0;
    int16_t raw_diff[TAP_COUNT];
    for (uint8_t i=0;i<TAP_COUNT;i++) {
        raw_diff[i] = (int16_t)tap_raw[i] - g_smp.baseline_tap[i];
        raw_strength += (uint16_t)abs_i32(raw_diff[i]);
    }

    uint32_t gate = (uint32_t)s_noise_floor * NOISE_GATE_MULT + NOISE_GATE_MIN;
    if (raw_strength < gate) {
        /* ردیابی آرام baseline (alpha = 1/256) با دقت Q8 => بدون بایاس */
        for (uint8_t i=0;i<TAP_COUNT;i++) {
            int32_t target_q8 = (int32_t)tap_raw[i] << 8;
            s_base_q8[i] += (target_q8 - s_base_q8[i]) >> BASELINE_ALPHA_SHIFT;
            g_smp.baseline_tap[i] = (int16_t)asr_round(s_base_q8[i], 8);
        }
        int32_t nf = (int32_t)s_noise_floor + asr_round((int32_t)raw_strength - (int32_t)s_noise_floor, NOISE_ALPHA_SHIFT);
        s_noise_floor = (uint16_t)clamp_i32(nf, 1, 65535L);
    }

    for (uint8_t i=0;i<TAP_COUNT;i++) {
        s_tap_hist[i][s_hist_pos] = raw_diff[i];
        int16_t med = median3_i16(s_tap_hist[i][0], s_tap_hist[i][1], s_tap_hist[i][2]);
        s_tap_iir[i] = sat_i16((int32_t)s_tap_iir[i] + asr_round((int32_t)med - s_tap_iir[i], FILTER_IIR_SHIFT));
    }
    if (++s_hist_pos >= 3) s_hist_pos = 0;
    if (++s_fifo_pos >= FIFO_CORR_LEN) s_fifo_pos = 0;
    for (uint8_t i=0;i<TAP_COUNT;i++) {
        s_fifo_corr[i][s_fifo_pos] = s_tap_iir[i];
        int32_t corr_sum = 0;
        for (uint8_t f=0;f<FIFO_CORR_LEN;f++) corr_sum += s_fifo_corr[i][f];
        g_smp.tap_signed[i] = (int16_t)asr_round(corr_sum, 2);   // FIFO_CORR_LEN = 4
    }
    return 1;
}

static void sampling_autozero_n(uint16_t N) {
    int32_t sum[TAP_COUNT] = {0};
    uint16_t count = 0;
    g_smp.baseline_ready = 0;
    frame_sync_reset();
    for (uint16_t n=0;n<N;n++) {
        frame_wait();
        if (!sampling_run()) continue;
        for (uint8_t i=0;i<TAP_COUNT;i++) sum[i] += (int32_t)g_smp.tap_raw[i];
        count++;
    }
    if (count==0) return;
    for (uint8_t i=0;i<TAP_COUNT;i++) {
        int32_t b = (sum[i] + count/2) / count;
        g_smp.baseline_tap[i] = (int16_t)b;
        s_base_q8[i] = b << 8;
    }
    g_smp.baseline_ready = 1;
    sampling_filter_reset();
    memset(g_smp.tap_signed, 0, sizeof(g_smp.tap_signed));
}

static void sampling_autozero(void)      { sampling_autozero_n(64); }
static void sampling_autozero_fast(void) { sampling_autozero_n(16); }

static int32_t sampling_strength(void) {
    int32_t s=0;
    for (uint8_t i=0;i<TAP_COUNT;i++) s += abs_i32(g_smp.tap_signed[i]);
    return s;
}

static int32_t sampling_id(void) {
    int32_t t0=g_smp.tap_signed[0],t1=g_smp.tap_signed[1],t2=g_smp.tap_signed[2],t3=g_smp.tap_signed[3];
    int32_t w = (t0-t1)*5 + (t1-t2)*3 + (t2-t3)*2 + t3;
    int32_t s = abs_i32(t0+t1+t2+t3); if (s<1) s=1;
    return (w*33)/s;                     // == (w*99)/(s*3)
}

static int32_t sampling_ac(void) {
    int32_t t0=abs_i32(g_smp.tap_signed[0]), t3=abs_i32(g_smp.tap_signed[3]);
    return (t0*1000)/(t3+1);
}

/* ==================== DETECTION ==================== */
static void median5_reset(void) { memset(s_win,0,sizeof(s_win)); s_win_idx=0; s_win_filled=0; }
static int32_t median5(int32_t sample) {
    s_win[s_win_idx++] = sample;
    if (s_win_idx >= MEDIAN_WIN) { s_win_idx=0; s_win_filled=1; }
    if (!s_win_filled) return sample;
    int32_t t[MEDIAN_WIN];
    memcpy(t, s_win, sizeof(t));
    for (uint8_t i=1;i<MEDIAN_WIN;i++) {
        int32_t k=t[i]; int8_t j=(int8_t)(i-1);
        while (j>=0 && t[j]>k) { t[j+1]=t[j]; j--; }
        t[j+1]=k;
    }
    return t[MEDIAN_WIN/2];
}

/* EMA با ضریب 1/4؛ اولین نمونه مقدار اولیه را تعیین می‌کند */
static void ema_reset(ema_t *k) { k->x=0; k->primed=0; }
static int32_t ema_update(ema_t *k, int32_t m) {
    if (!k->primed) { k->x=m; k->primed=1; return m; }
    int32_t r = m - k->x;
    k->x += (r>=0) ? (r>>2) : -((-r)>>2);
    return k->x;
}

static void lda_model_clamp(lda_model_t *m) {
    if (!m->valid) { memset(m,0,sizeof(lda_model_t)); return; }
    m->valid=1;
    m->inv_cov_xx = clamp_i32(m->inv_cov_xx, 0, CAL_INV_MAX);
    m->inv_cov_yy = clamp_i32(m->inv_cov_yy, 0, CAL_INV_MAX);
    m->inv_cov_xy = clamp_i32(m->inv_cov_xy, -CAL_INV_MAX, CAL_INV_MAX);
}

/* فاصله ماهالانوبیس به توان 2 (مقیاس CAL_SCALE) */
static int32_t lda_score(const lda_model_t *m, int32_t id, int32_t ac) {
    if (!m || !m->valid) return SCORE_INVALID;
    int32_t dx = clamp_i32(id - m->center_id, -LDA_DELTA_CLAMP, LDA_DELTA_CLAMP);
    int32_t dy = clamp_i32(ac - m->center_ac, -LDA_DELTA_CLAMP, LDA_DELTA_CLAMP);
    int64_t xx = (int64_t)dx*dx, yy = (int64_t)dy*dy, xy = (int64_t)dx*dy;
    int64_t q = xx*m->inv_cov_xx + 2*xy*m->inv_cov_xy + yy*m->inv_cov_yy;
    return (q<0)?0:((q>SCORE_INVALID)?SCORE_INVALID:(int32_t)q);
}

static int8_t gold_select(int32_t id, int32_t ac, int32_t *out_score) {
    int8_t best=-1; int32_t bs=SCORE_INVALID;
    for (uint8_t i=0;i<cfg.gold_count;i++) {
        if (!cfg.model_gold[i].valid) continue;
        int32_t s=lda_score(&cfg.model_gold[i], id, ac);
        if (s<bs){ bs=s; best=(int8_t)i; }
    }
    *out_score = bs;
    return best;
}

static void detection_reset(void) {
    ema_reset(&s_ema_strength); ema_reset(&s_ema_id); ema_reset(&s_ema_ac);
    median5_reset();
    s_stable_cls=CLS_SOIL; s_candidate_cls=CLS_SOIL; s_candidate_cnt=0; s_ns_last_match=0;
}

static inline void detection_force_soil(detect_result_t *r) {
    r->cls=CLS_SOIL; s_stable_cls=CLS_SOIL; s_candidate_cls=CLS_SOIL; s_candidate_cnt=0;
}

static uint8_t ns_match(int32_t id, int32_t ac) {
    for (uint8_t i=0;i<cfg.ns_count && i<NS_MAX_PROFILES;i++) {
        int32_t ac_tol = abs_i32(cfg.ns_ac[i])/5;
        if (ac_tol < NS_AC_TOLERANCE) ac_tol = NS_AC_TOLERANCE;
        if (abs_i32(id-cfg.ns_id[i])<=NS_ID_TOLERANCE && abs_i32(ac-cfg.ns_ac[i])<=ac_tol) return 1;
    }
    return 0;
}

static uint8_t void_meter_read(void) {
    int32_t v = abs_i32((int32_t)g_smp.tap_signed[0]-g_smp.tap_signed[1])
              + abs_i32((int32_t)g_smp.tap_signed[2]-g_smp.tap_signed[3]);
    int32_t m = v/20L;
    return (m>100)?100:(uint8_t)m;
}

static int32_t detection_threshold(void) {
    int32_t user_margin  = THRESHOLD_MIN + (int32_t)(9u-cfg.sens)*5;
    int32_t noise_margin = (int32_t)s_noise_floor*4L + 8L;
    int32_t threshold = (user_margin>noise_margin)?user_margin:noise_margin;
    return (threshold > THRESHOLD_MAX) ? THRESHOLD_MAX : threshold;
}

static void detection_run(detect_result_t *r) {
    memset(r,0,sizeof(*r));
    r->best_gold_idx=-1; r->score_gold=SCORE_INVALID; r->score_soil=SCORE_INVALID;
    int32_t st = ema_update(&s_ema_strength, median5(sampling_strength()));
    r->strength=st;

    r->void_active = cfg.void_mode ? 1 : 0;
    if (r->void_active) r->void_meter = void_meter_read();

    if (st > STRENGTH_OVERLOAD) {        // سیگنال خیلی قوی => Overload
        r->overload=1;
        detection_force_soil(r);
        return;
    }

    int32_t threshold = detection_threshold();
    if (st < threshold) {
        s_ns_last_match=0; ema_reset(&s_ema_id); ema_reset(&s_ema_ac);
        detection_force_soil(r); return;
    }

    int32_t id = ema_update(&s_ema_id, sampling_id());
    int32_t ac = ema_update(&s_ema_ac, sampling_ac());
    r->id=id; r->ac=ac;
    r->neg_ratio = (abs_i32(g_smp.tap_signed[0])*1000)/(st?st:1);

    int32_t eff_iron = NEG_RATIO_IRON_GATE;
    if (st < threshold*3L) eff_iron += (threshold*3L - st)*2L;

    if (ns_match(id, ac)) {
        r->ns_rejected=1;
        if (!s_ns_last_match && s_ns_hit_count<999) s_ns_hit_count++;
        s_ns_last_match=1; detection_force_soil(r); return;
    }
    s_ns_last_match=0;

    int32_t score_gold;
    r->best_gold_idx = gold_select(id, ac, &score_gold);

    int32_t score_soil = SCORE_INVALID;
    if (cfg.model_soil.valid) score_soil = lda_score(&cfg.model_soil, id, ac);

    if (r->neg_ratio > eff_iron && score_gold != SCORE_INVALID)
        score_gold = (score_gold < SCORE_INVALID-NEG_RATIO_PENALTY) ? (score_gold+NEG_RATIO_PENALTY) : SCORE_INVALID;

    r->score_gold=score_gold; r->score_soil=score_soil;
    r->gold_valid=(score_gold!=SCORE_INVALID);

    if (cfg.soil_reject>0 && cfg.model_soil.valid) {
        if (score_soil < (int32_t)cfg.soil_reject*100000L) { detection_force_soil(r); return; }
    }

    uint8_t gold_focus = (cfg.gold_mode==1 && r->gold_valid && score_gold<(NOSENS_REJECT_SCORE/2L));

    detect_class_t cls;
    if (cfg.gold_mode==3) cls=CLS_NONFE;
    else if (gold_focus || (r->gold_valid && score_gold<NOSENS_REJECT_SCORE)) cls=CLS_GOLD;
    else if (r->neg_ratio>eff_iron) cls=CLS_IRON;
    else cls=CLS_NONFE;

    if (cls==s_stable_cls) { s_candidate_cls=cls; s_candidate_cnt=0; }
    else {
        if (cls==s_candidate_cls) { if (s_candidate_cnt<STABLE_FRAMES) s_candidate_cnt++; }
        else { s_candidate_cls=cls; s_candidate_cnt=1; }
        if (s_candidate_cnt>=STABLE_FRAMES) { s_stable_cls=cls; s_candidate_cnt=0; }
    }
    r->cls=s_stable_cls;
    if (r->cls==CLS_IRON && (cfg.iron_reject>0 || cfg.gold_mode==2)) r->gold_valid=0;
}

/* ==================== SETTINGS EEPROM ==================== */
static void settings_defaults(void) {
    memset(&cfg,0,sizeof(cfg));
    cfg.version=EEPROM_VERSION; cfg.frequency=TX_PPS_DEFAULT; cfg.pulse_width=TX_PW_DEFAULT_US;
    cfg.delay_us=DELAY_DEFAULT_US; cfg.sens=5; cfg.tone=5; cfg.contrast=CONTRAST_DEFAULT; s_settings_dirty=1;
}

static void settings_clamp(void) {
    cfg.frequency   = (uint16_t)clamp_i32(cfg.frequency,   TX_PPS_MIN,   TX_PPS_MAX);
    cfg.pulse_width = (uint16_t)clamp_i32(cfg.pulse_width, TX_PW_MIN_US, TX_PW_MAX_US);
    cfg.delay_us    = (uint16_t)clamp_i32(cfg.delay_us,    DELAY_MIN_US, DELAY_MAX_US);
    if (cfg.sens>9)        cfg.sens=5;
    if (cfg.iron_reject>9) cfg.iron_reject=0;
    if (cfg.soil_reject>9) cfg.soil_reject=0;
    if (cfg.gold_mode>3)   cfg.gold_mode=0;
    if (cfg.tone>9)        cfg.tone=5;
    if (cfg.gold_count>GOLD_MODEL_COUNT) cfg.gold_count=0;
    if (cfg.ns_count>NS_MAX_PROFILES)    cfg.ns_count=0;
    if (cfg.void_mode>1)   cfg.void_mode=0;
    if (cfg.contrast>CONTRAST_MAX) cfg.contrast=CONTRAST_DEFAULT;
    for (uint8_t i=0;i<GOLD_MODEL_COUNT;i++) lda_model_clamp(&cfg.model_gold[i]);
    lda_model_clamp(&cfg.model_soil);
}

static uint16_t crc16_ccitt(const uint8_t *d, uint16_t len) {
    uint16_t crc=0xFFFF;
    while (len--) {
        crc ^= (uint16_t)(*d++)<<8;
        for (uint8_t i=0;i<8;i++) crc = (crc&0x8000) ? (uint16_t)((crc<<1)^0x1021) : (uint16_t)(crc<<1);
    }
    return crc;
}

static uint8_t *ser_u8 (uint8_t *b, uint8_t v)  { *b++=v; return b; }
static uint8_t *ser_u16(uint8_t *b, uint16_t v) { *b++=(uint8_t)v; *b++=(uint8_t)(v>>8); return b; }
static uint8_t *ser_i32(uint8_t *b, int32_t v)  { uint32_t u=(uint32_t)v; for(uint8_t k=0;k<4;k++){ *b++=(uint8_t)u; u>>=8; } return b; }
static const uint8_t *des_u8 (const uint8_t *b, uint8_t *v)  { *v=*b++; return b; }
static const uint8_t *des_u16(const uint8_t *b, uint16_t *v) { *v=(uint16_t)b[0]|((uint16_t)b[1]<<8); return b+2; }
static const uint8_t *des_i32(const uint8_t *b, int32_t *v)  { uint32_t u=0; for(int8_t k=3;k>=0;k--) u=(u<<8)|b[k]; *v=(int32_t)u; return b+4; }

static uint8_t *ser_model(uint8_t *b, const lda_model_t *m){
    b=ser_i32(b,m->center_id); b=ser_i32(b,m->center_ac);
    b=ser_i32(b,m->inv_cov_xx); b=ser_i32(b,m->inv_cov_xy); b=ser_i32(b,m->inv_cov_yy);
    return ser_u8(b,m->valid);
}
static const uint8_t *des_model(const uint8_t *b, lda_model_t *m){
    b=des_i32(b,&m->center_id); b=des_i32(b,&m->center_ac);
    b=des_i32(b,&m->inv_cov_xx); b=des_i32(b,&m->inv_cov_xy); b=des_i32(b,&m->inv_cov_yy);
    return des_u8(b,&m->valid);
}

static uint16_t settings_serialize(uint8_t *buf) {
    uint8_t *b=buf;
    b=ser_u8(b,cfg.version); b=ser_u16(b,cfg.frequency); b=ser_u16(b,cfg.pulse_width);
    b=ser_u16(b,cfg.delay_us); b=ser_u8(b,cfg.iron_reject); b=ser_u8(b,cfg.soil_reject);
    b=ser_u8(b,cfg.sens); b=ser_u8(b,cfg.gold_mode); b=ser_u8(b,cfg.tone); b=ser_u8(b,cfg.gold_count);
    for (uint8_t n=0;n<GOLD_MODEL_COUNT;n++) b=ser_model(b,&cfg.model_gold[n]);
    b=ser_model(b,&cfg.model_soil);
    b=ser_u8(b,cfg.ns_count);
    for (uint8_t n=0;n<NS_MAX_PROFILES;n++){ b=ser_i32(b,cfg.ns_id[n]); b=ser_i32(b,cfg.ns_ac[n]); }
    b=ser_u8(b,cfg.void_mode);
    b=ser_u8(b,cfg.contrast);
    return (uint16_t)(b-buf);
}

static uint16_t settings_deserialize(const uint8_t *buf) {
    const uint8_t *b=buf;
    b=des_u8(b,&cfg.version); b=des_u16(b,&cfg.frequency); b=des_u16(b,&cfg.pulse_width);
    b=des_u16(b,&cfg.delay_us); b=des_u8(b,&cfg.iron_reject); b=des_u8(b,&cfg.soil_reject);
    b=des_u8(b,&cfg.sens); b=des_u8(b,&cfg.gold_mode); b=des_u8(b,&cfg.tone); b=des_u8(b,&cfg.gold_count);
    for (uint8_t n=0;n<GOLD_MODEL_COUNT;n++) b=des_model(b,&cfg.model_gold[n]);
    b=des_model(b,&cfg.model_soil);
    b=des_u8(b,&cfg.ns_count);
    for (uint8_t n=0;n<NS_MAX_PROFILES;n++){ b=des_i32(b,&cfg.ns_id[n]); b=des_i32(b,&cfg.ns_ac[n]); }
    b=des_u8(b,&cfg.void_mode);
    b=des_u8(b,&cfg.contrast);
    return (uint16_t)(b-buf);
}

static void settings_load(void) {
    uint16_t magic = eeprom_read_word((const uint16_t *)0);
    if (magic!=EEPROM_MAGIC || eeprom_read_byte((const uint8_t*)EEPROM_BASE)!=EEPROM_VERSION) {
        lcd_clear(); lcd_puts16_P(PSTR("EEPROM Reset")); wdt_delay_ms(1000);
        settings_defaults(); s_settings_reset=1; return;
    }
    eeprom_read_block(s_eeprom_buf, (const void *)EEPROM_BASE, sizeof(s_eeprom_buf));
    uint16_t stored_crc = (uint16_t)s_eeprom_buf[EEPROM_PAYLOAD_BYTES] | ((uint16_t)s_eeprom_buf[EEPROM_PAYLOAD_BYTES+1]<<8);
    if (stored_crc != crc16_ccitt(s_eeprom_buf, EEPROM_PAYLOAD_BYTES)) {
        lcd_clear(); lcd_puts16_P(PSTR("EEPROM CRC Err")); wdt_delay_ms(1000);
        settings_defaults(); s_settings_reset=1; return;
    }
    if (settings_deserialize(s_eeprom_buf) != EEPROM_PAYLOAD_BYTES) {
        settings_defaults(); s_settings_reset=1; return;
    }
    settings_clamp();
    s_settings_dirty=0;
}

static void settings_save(void) {
    wdt_reset(); cfg.version=EEPROM_VERSION;
    uint16_t len = settings_serialize(s_eeprom_buf);
    if (len != EEPROM_PAYLOAD_BYTES) return;
    uint16_t crc = crc16_ccitt(s_eeprom_buf, len);
    s_eeprom_buf[len++]=(uint8_t)crc; s_eeprom_buf[len++]=(uint8_t)(crc>>8);
    for (uint16_t i=0;i<len;i++) {       // update بایت‌به‌بایت با ریست watchdog
        wdt_reset();
        eeprom_update_byte((uint8_t *)(EEPROM_BASE + i), s_eeprom_buf[i]);
    }
    eeprom_update_word((uint16_t *)0, EEPROM_MAGIC);
    s_settings_dirty=0; s_idle_ms=0;
}

static void settings_touch(void) { s_settings_dirty=1; s_idle_ms=0; }

/* ==================== CALIBRATION ==================== */
static int32_t clamp_i64_i32(int64_t v){ return (v>2147483647LL)?2147483647L:((v<-2147483647LL)?-2147483647L:(int32_t)v); }
static int32_t clamp_inv64(int64_t v){ return (v>CAL_INV_MAX)?CAL_INV_MAX:((v<-CAL_INV_MAX)?-CAL_INV_MAX:(int32_t)v); }

static void cal_collect(cal_target_t target) {
    acc_t acc; memset(&acc,0,sizeof(acc));
    lcd_clear(); lcd_msg2_P(PSTR("Lift coil!"), PSTR("Press OK"));
    keys_wait_ok();
    lcd_clear(); lcd_puts16_P(PSTR("Zeroing..."));
    sampling_autozero_fast(); median5_reset();

    lcd_clear(); lcd_msg2_P(PSTR("Place target"), PSTR("Press OK"));
    keys_wait_ok();

    lcd_clear(); lcd_puts16_P(PSTR("Calibrating..."));
    const uint16_t total = CAL_FRAMES_PER_STEP * CAL_STEPS;
    frame_sync_reset();
    for (uint16_t i=0;i<total;i++) {
        frame_wait();
        sampling_run();
        int32_t cs = sampling_strength();
        int32_t cg = (int32_t)THRESHOLD_MIN*2L + (int32_t)s_noise_floor*4L;
        if (cs > cg) {
            int32_t id=sampling_id(), ac=sampling_ac();
            acc.sum_id+=id; acc.sum_ac+=ac;
            acc.sum_id2+=(int64_t)id*id; acc.sum_ac2+=(int64_t)ac*ac;
            acc.sum_id_ac+=(int64_t)id*ac;
            if (acc.count<0xFFFF) acc.count++;
        }
        if (((i+1)%CAL_FRAMES_PER_STEP)==0) {
            char bar[17];
            uint8_t n=(uint8_t)((i+1)/CAL_FRAMES_PER_STEP); if(n>16) n=16;
            for (uint8_t k=0;k<16;k++) bar[k]=(k<n)?'#':' ';
            bar[16]=0; lcd_goto(1,0); lcd_puts16(bar);
        }
    }
    if (acc.count<2) {
        lcd_clear(); lcd_puts16_P(PSTR("No signal!")); audio_beep(300,500); wdt_delay_ms(1000);
        sampling_autozero_fast();
        return;
    }

    int64_t c=(int64_t)acc.count, mi=acc.sum_id/c, ma=acc.sum_ac/c;
    int64_t vi=(acc.sum_id2/c)-(mi*mi), va=(acc.sum_ac2/c)-(ma*ma);
    if (vi<CAL_VAR_MIN) vi=CAL_VAR_MIN;
    if (va<CAL_VAR_MIN) va=CAL_VAR_MIN;
    if (vi>CAL_VAR_MAX) vi=CAL_VAR_MAX;
    if (va>CAL_VAR_MAX) va=CAL_VAR_MAX;
    int64_t cov=(acc.sum_id_ac/c)-(mi*ma);
    int64_t cvl=(vi<va)?vi:va;
    if (cov>cvl)  cov=cvl;
    if (cov<-cvl) cov=-cvl;
    int64_t det=(vi*va)-(cov*cov); if (det<0) det=0;

    lda_model_t m;
    m.center_id=clamp_i64_i32(mi); m.center_ac=clamp_i64_i32(ma);
    if (det<CAL_DET_MIN) {
        m.inv_cov_xx=(int32_t)(CAL_SCALE/vi); m.inv_cov_yy=(int32_t)(CAL_SCALE/va); m.inv_cov_xy=0;
    } else {
        m.inv_cov_xx=clamp_inv64((CAL_SCALE*va)/det);
        m.inv_cov_yy=clamp_inv64((CAL_SCALE*vi)/det);
        m.inv_cov_xy=clamp_inv64(-(CAL_SCALE*cov)/det);
    }
    m.valid=1; lda_model_clamp(&m);

    if (target>=CAL_GOLD_1 && target<=CAL_GOLD_4) {
        uint8_t idx=(uint8_t)(target-CAL_GOLD_1);
        cfg.model_gold[idx]=m; if(idx>=cfg.gold_count) cfg.gold_count=idx+1;
    } else if (target==CAL_SOIL) { cfg.model_soil=m; }

    settings_save();
    lcd_clear(); lcd_puts16_P(PSTR("Saved")); audio_beep(1500,200); wdt_delay_ms(500);
    lcd_clear(); lcd_msg2_P(PSTR("Lift target"), PSTR("Then press OK"));
    keys_wait_ok();
    sampling_autozero_fast();
    lcd_clear(); lcd_puts16_P(PSTR("Ready")); wdt_delay_ms(800);
}

static void cal_clear_all(void) {
    memset(cfg.model_gold,0,sizeof(cfg.model_gold));
    memset(&cfg.model_soil,0,sizeof(cfg.model_soil));
    cfg.gold_count=0; settings_save();
}

static uint8_t ns_capture_current(const detect_result_t *r) {
    if (!r || cfg.ns_count>=NS_MAX_PROFILES) return 0;
    int32_t ng = (int32_t)s_noise_floor*4L + 8L;
    int32_t ms = (THRESHOLD_MIN>ng)?THRESHOLD_MIN:ng;
    if (r->strength < ms) return 0;
    cfg.ns_id[cfg.ns_count]=r->id; cfg.ns_ac[cfg.ns_count]=r->ac; cfg.ns_count++;
    settings_save();
    return 1;
}

static void ns_clear_all(void) {
    cfg.ns_count=0; memset(cfg.ns_id,0,sizeof(cfg.ns_id)); memset(cfg.ns_ac,0,sizeof(cfg.ns_ac));
    settings_save();
}

/* ==================== MENU ==================== */
static const char menu_names_prog[MI_COUNT][16] PROGMEM = {
    "Frequency","Pulse Width","Delay","Tone","LCD Contrast",
    "Iron Reject","Soil Reject","Sensitivity","Gold Mode",
    "Not Sens","Clear NS","Void Search",
    "Cal Gold 1","Cal Gold 2","Cal Gold 3","Cal Gold 4",
    "Cal Soil","Clear Models","Save & Exit"
};

static uint8_t u16_to_str(uint16_t v, char *out) {
    char t[5]; uint8_t n=0, p=0;
    do { t[n++]=(char)('0'+(v%10u)); v/=10u; } while (v && n<5);
    while (n) out[p++]=t[--n];
    return p;
}

static void menu_show(uint8_t sel) {
    char line[17];
    memset(line,' ',16); line[16]=0; line[0]='>';
    const char *base = menu_names_prog[sel];
    for (uint8_t i=0;i<15;i++){ char c=(char)pgm_read_byte(base+i); if(!c) break; line[i+1]=c; }
    lcd_goto(0,0); lcd_puts16(line);

    uint16_t num=0; uint8_t numeric=1;
    const char *unit = 0;
    switch (sel) {
        case MI_FREQUENCY: num=cfg.frequency;   unit=PSTR(" Hz"); break;
        case MI_PW:        num=cfg.pulse_width; unit=PSTR(" us"); break;
        case MI_DELAY:     num=cfg.delay_us;    unit=PSTR(" us"); break;
        case MI_TONE:      num=cfg.tone;        break;
        case MI_CONTRAST:  num=cfg.contrast;    break;
        case MI_IRON:      num=cfg.iron_reject; break;
        case MI_SOIL:      num=cfg.soil_reject; break;
        case MI_SENS:      num=cfg.sens;        break;
        case MI_GOLDMODE:  num=cfg.gold_mode;   break;
        default: numeric=0; break;
    }
    lcd_goto(1,0);
    if (sel==MI_VOID_MODE) { lcd_puts16_P(cfg.void_mode?PSTR("Status: ON"):PSTR("Status: OFF")); return; }
    if (!numeric) {
        switch (sel) {
            case MI_NS_CAPTURE: lcd_puts16_P(PSTR("OK=Capture NS")); break;
            case MI_NS_CLEAR:   lcd_puts16_P(PSTR("OK=Clear all NS")); break;
            case MI_CAL_CLEAR:  lcd_puts16_P(PSTR("OK=Clear models")); break;
            case MI_SAVE_EXIT:  lcd_puts16_P(PSTR("OK=Save & exit")); break;
            default:            lcd_puts16_P(PSTR("OK=Calibrate")); break;
        }
        return;
    }
    char v[17]; uint8_t p=0;
    memcpy(v,"Val:",4); p=4;
    p += u16_to_str(num, v+p);
    if (unit) { char c; while (p<16 && (c=(char)pgm_read_byte(unit++))) v[p++]=c; }
    v[p]=0; lcd_puts16(v);
}

static void menu_autosave_tick(keycode_t k) {
    if (k!=KEY_NONE) { s_idle_ms=0; return; }
    if (!s_settings_dirty) { s_idle_ms=0; return; }
    if (s_idle_ms<AUTOSAVE_IDLE_MS) s_idle_ms+=MENU_TICK_MS;
    if (s_idle_ms>=AUTOSAVE_IDLE_MS) settings_save();
}

static void menu_flash_P(const char *msg, uint16_t beep_hz) {
    lcd_goto(1,0); lcd_puts16_P(msg);
    audio_beep(beep_hz, 80);
    wdt_delay_ms(700);
}

static uint8_t menu_adjust(uint8_t sel, int8_t dir) {
    switch (sel) {
        case MI_FREQUENCY:
            if (dir>0 && cfg.frequency+10<=TX_PPS_MAX)  { cfg.frequency+=10; return 1; }
            if (dir<0 && cfg.frequency>=TX_PPS_MIN+10)  { cfg.frequency-=10; return 1; }
            break;
        case MI_PW:
            if (dir>0 && cfg.pulse_width+5<=TX_PW_MAX_US) { cfg.pulse_width+=5; return 1; }
            if (dir<0 && cfg.pulse_width>=TX_PW_MIN_US+5) { cfg.pulse_width-=5; return 1; }
            break;
        case MI_DELAY:
            if (dir>0 && cfg.delay_us+5<=DELAY_MAX_US)  { cfg.delay_us+=5; return 1; }
            if (dir<0 && cfg.delay_us>=DELAY_MIN_US+5)  { cfg.delay_us-=5; return 1; }
            break;
        case MI_TONE:     { uint8_t *p=&cfg.tone;        if (dir>0 && *p<9){(*p)++; return 1;} if (dir<0 && *p>0){(*p)--; return 1;} } break;
        case MI_CONTRAST: { uint8_t *p=&cfg.contrast;    if (dir>0 && *p<CONTRAST_MAX){(*p)++; lcd_contrast_apply(*p); return 1;} if (dir<0 && *p>0){(*p)--; lcd_contrast_apply(*p); return 1;} } break;
        case MI_IRON:     { uint8_t *p=&cfg.iron_reject; if (dir>0 && *p<9){(*p)++; return 1;} if (dir<0 && *p>0){(*p)--; return 1;} } break;
        case MI_SOIL:     { uint8_t *p=&cfg.soil_reject; if (dir>0 && *p<9){(*p)++; return 1;} if (dir<0 && *p>0){(*p)--; return 1;} } break;
        case MI_SENS:     { uint8_t *p=&cfg.sens;        if (dir>0 && *p<9){(*p)++; return 1;} if (dir<0 && *p>0){(*p)--; return 1;} } break;
        case MI_GOLDMODE: { uint8_t *p=&cfg.gold_mode;   if (dir>0 && *p<3){(*p)++; return 1;} if (dir<0 && *p>0){(*p)--; return 1;} } break;
        case MI_VOID_MODE:
            if (dir>0 && !cfg.void_mode) { cfg.void_mode=1; return 1; }
            if (dir<0 &&  cfg.void_mode) { cfg.void_mode=0; return 1; }
            break;
        default: break;
    }
    return 0;
}

static void menu_run(const detect_result_t *current) {
    uint8_t sel=0; lcd_clear(); menu_show(sel);
    while (1) {
        wdt_reset(); keycode_t k=keys_get_repeat();
        if (k==KEY_UP)        { sel=(sel==0)?MI_COUNT-1:sel-1; menu_show(sel); }
        else if (k==KEY_DOWN) { sel=(sel+1)%MI_COUNT; menu_show(sel); }
        else if (k==KEY_RIGHT || k==KEY_LEFT) {
            if (menu_adjust(sel, (k==KEY_RIGHT)?1:-1)) settings_touch();
            menu_show(sel);
        } else if (k==KEY_OK) {
            switch (sel) {
                case MI_NS_CAPTURE:
                    if (cfg.ns_count>=NS_MAX_PROFILES) menu_flash_P(PSTR("NS list full"), 300);
                    else if (ns_capture_current(current)) menu_flash_P(PSTR("NS saved"), 1500);
                    else menu_flash_P(PSTR("No target!"), 300);
                    keys_wait_release();
                    break;
                case MI_NS_CLEAR:  ns_clear_all(); menu_flash_P(PSTR("NS cleared"), 1500); keys_wait_release(); break;
                case MI_CAL_GOLD1: cal_collect(CAL_GOLD_1); keys_wait_release(); break;
                case MI_CAL_GOLD2: cal_collect(CAL_GOLD_2); keys_wait_release(); break;
                case MI_CAL_GOLD3: cal_collect(CAL_GOLD_3); keys_wait_release(); break;
                case MI_CAL_GOLD4: cal_collect(CAL_GOLD_4); keys_wait_release(); break;
                case MI_CAL_SOIL:  cal_collect(CAL_SOIL);   keys_wait_release(); break;
                case MI_CAL_CLEAR:
                    cal_clear_all(); lcd_clear(); lcd_puts16_P(PSTR("Cleared"));
                    keys_wait_release(); wdt_delay_ms(800);
                    break;
                case MI_SAVE_EXIT:
                    settings_save();
                    lcd_clear(); lcd_msg2_P(PSTR("Lift coil"), PSTR("Then press OK"));
                    keys_wait_ok();
                    lcd_clear(); lcd_puts16_P(PSTR("Zeroing..."));
                    sampling_autozero_fast();
                    lcd_clear();
                    return;
                default: break;
            }
            lcd_clear(); menu_show(sel);
        }
        menu_autosave_tick(k);
        wdt_delay_ms(MENU_TICK_MS);
    }
}

/* ==================== SYSTEM INIT & UI ==================== */
static void system_init(void) {
    cli();
#if TX_ACTIVE_LOW
    PORTB = (1<<TX_PIN) | UNUSED_PORTB_MASK;    // TX خاموش از همان ابتدا
#else
    PORTB = UNUSED_PORTB_MASK;
#endif
    PORTD = (1<<PD7);                           // PD7 آزاد => pull-up
    PORTC = 0;
    DDRD  = (1<<LCD_RS_PIN)|(1<<LCD_E_PIN)|LCD_DATA_MASK_D|LCD_DDRD_VO|(1<<LCD_BL_PIN);
    DDRB  = (1<<TX_PIN)|(1<<AUDIO_PIN)|LCD_DDRB_BITS|LCD_DDRB_VO;
    DDRC  = 0;
    UCSR0B = 0;                          // PD0/PD1 مال LCD هستند، نه UART
    keys_init();
    timebase_init();
    sei();
}

static uint8_t i32_to_str(int32_t v, char *buf, uint8_t maxlen) {
    uint8_t n=0, p=0;
    uint32_t u = (v<0)?(uint32_t)(-(int64_t)v):(uint32_t)v;
    char tmp[11];
    do { tmp[n++]=(char)('0'+(u%10)); u/=10; } while (u>0 && n<10);
    if (v<0 && p<maxlen-1) buf[p++]='-';
    while (n>0 && p<maxlen-1) buf[p++]=tmp[--n];
    buf[p]=0;
    return p;
}

static void put3(char *d, uint16_t v) {
    d[0]=(char)('0'+(v/100u)%10u); d[1]=(char)('0'+(v/10u)%10u); d[2]=(char)('0'+v%10u);
}

static void show_detection(const detect_result_t *r, uint16_t bat_mv, uint8_t overload) {
    char line[17]; uint8_t p;
    memset(line,' ',16); line[16]=0;
    if (overload) {
        memcpy(line,"OVERLOAD!",9);
    } else if (r->void_active) {
        memcpy(line,"VOID MTR:",9); put3(line+9, r->void_meter);
    } else {
        const char *lbl;
        switch (r->cls) {
            case CLS_GOLD:  lbl="GOLD ID:"; break;
            case CLS_IRON:  lbl="IRON ID:"; break;
            case CLS_NONFE: lbl="SILV ID:"; break;
            default:        lbl="SOIL ID:"; break;
        }
        memcpy(line,lbl,8); p=8;
        char num[12]; i32_to_str(r->id, num, sizeof(num));
        uint8_t i=0; while (num[i] && p<13) line[p++]=num[i++];
        if (num[i]) line[13]='~';
    }
    if (r->ns_rejected) { line[14]='N'; line[15]='S'; }
    lcd_goto(0,0); lcd_puts16(line);

    char l2[17]; uint8_t q=0;
    memset(l2,' ',16); l2[16]=0;
    if (r->ns_rejected) { memcpy(l2,"NS:",3); put3(l2+3, s_ns_hit_count); q=7; }
    else {                                   // نوار قدرت سیگنال
        int32_t th = detection_threshold();
        uint8_t bars = (r->strength > th) ? (uint8_t)clamp_i32((r->strength - th) / 64 + 1, 0, 6) : 0;
        for (uint8_t i=0;i<6;i++) l2[i] = (i<bars) ? (char)0xFF : ' ';
        q=7;
    }
    uint16_t whole=bat_mv/1000u, frac=(bat_mv%1000u)/100u;
    memcpy(l2+q,"Bat:",4); q+=4;
    if (whole>=10) l2[q++]=(char)('0'+(whole/10u)%10u);
    l2[q++]=(char)('0'+(whole%10u)); l2[q++]='.';
    l2[q++]=(char)('0'+frac);
    if (q<16) l2[q++]='V';
    lcd_goto(1,0); lcd_puts16(l2);
}

static uint16_t target_tone(const detect_result_t *r) {
    if (r->cls==CLS_SOIL) return 0;
    if (r->cls==CLS_IRON && (cfg.iron_reject>0 || cfg.gold_mode==2)) return 0;
    uint16_t base = (r->cls==CLS_GOLD)?1200:((r->cls==CLS_NONFE)?850:300);
    uint32_t offset = (r->strength>50)?((uint32_t)(r->strength-50)/4):0;
    if (offset>600) offset=600;
    uint32_t f = (base+offset)*(uint32_t)(cfg.tone+8u)/12u;
    if (f>4000) f=4000;
    uint16_t tf = (uint16_t)((f/10)*10);
    return (tf<100) ? 100 : tf;
}

/* ==================== START ==================== */
void start() {
    system_init(); tx_init(); lcd_backlight(1); lcd_contrast_apply(CONTRAST_DEFAULT);
    lcd_init(); adc_init(); audio_init();

    audio_beep(1000,100); wdt_delay_ms(100); audio_beep(1500,100);

    sampling_init(); detection_reset(); settings_load();
    lcd_contrast_apply(cfg.contrast);

    if (s_settings_reset) {
        lcd_clear(); lcd_msg2_P(PSTR("Settings reset"), PSTR("Recalibrate"));
        s_settings_reset=0; wdt_delay_ms(1500);
    }

    lcd_clear(); lcd_goto(0,3); lcd_puts16_P(PSTR("Hi Kambiz"));
    lcd_goto(1,0); lcd_puts16_P(PSTR(" FelezJoo Ready ")); wdt_delay_ms(1200);

    lcd_clear(); lcd_msg2_P(PSTR("Zeroing in 2s..."), PSTR(FW_VERSION_STR)); wdt_delay_ms(2000);

    lcd_clear(); lcd_puts16_P(PSTR("Zeroing...")); sampling_autozero();
    if (s_settings_dirty) settings_save();

    wdt_enable(WDTO_2S);
    detect_result_t result; memset(&result,0,sizeof(result));
    uint16_t frame=0, batt_cnt=0, vcc_mv=battery_read_mv();
    uint8_t ovl_cnt=0;

    lcd_clear();
    frame_sync_reset();
    while (1) {
        wdt_reset();
        frame_wait();
        uint8_t ok = sampling_run();
        detection_run(&result);

        if (!ok || result.overload) { if (ovl_cnt<255) ovl_cnt++; } else ovl_cnt=0;
        uint8_t overload = (ovl_cnt>=OVERLOAD_FRAMES);

        uint16_t lcd_div = cfg.frequency / LCD_REFRESH_HZ;
        if (++frame >= lcd_div) { frame=0; show_detection(&result, vcc_mv, overload); }
        else if (++batt_cnt >= BATT_PERIOD_FRAMES) { batt_cnt=0; vcc_mv=battery_read_mv(); }

        if (overload) audio_tone(((ticks_now() >> 14) & 1) ? 2500 : 1800);   // آژیر Overload
        else {
            uint16_t tf = target_tone(&result);
            if (tf) audio_tone(tf); else audio_stop();
        }

        keycode_t k = keys_get_press();
        if (k != KEY_NONE) {
            audio_beep(2000, 30);
            if (k == KEY_OK) {
                audio_stop(); keys_wait_release();
                menu_run(&result);
                keys_wait_release(); sampling_filter_reset(); detection_reset();
                ovl_cnt=0; frame=0;
            }
            frame_sync_reset();
        }
    }
}

} // پایان namespace FelezJoo

/* Watchdog را قبل از هر چیز خاموش کن (جلوگیری از ریست حلقه‌ای بعد از WDT reset) */
extern "C" void felezjoo_early_init(void) __attribute__((naked, used, section(".init3")));
extern "C" void felezjoo_early_init(void) {
    MCUSR = 0; wdt_disable();
#if TX_ACTIVE_LOW
    PORTB |= (1<<TX_PIN); DDRB |= (1<<TX_PIN);   // ماسفت قدرت فوراً خاموش
#endif
}

#ifdef ARDUINO
/* ==================== ARDUINO ENTRY POINTS ==================== */
void setup() { FelezJoo::start(); }
void loop()  { /* حلقه اصلی درون تابع start قرار دارد */ }
#else
int main(void) { FelezJoo::start(); return 0; }
#endif
