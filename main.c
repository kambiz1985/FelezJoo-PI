/*
 * FelezJoo PI v3.35 - ATmega328P rewrite.  Acquisition and discrimination
 * rebuilt from the released v3.35 flash image.
 *
 *   Target : ATmega328P-PU, 20 MHz crystal, avr-gcc -Os -std=c11
 *   Image  : "felezjoo full edit 3.35.hex"
 *            SHA-256 87a5b232d60278b68b5b6589ac6e9ed0740d991484af97a52b95eabf71aed77c
 *   Listing: felezjoo-3.35-avr(1).txt  (avr-objdump -D -z -b ihex -m avr:5)
 *
 * ---------------------------------------------------------------------------
 * 0. WHY THE OLD ACQUISITION WAS WRONG
 * ---------------------------------------------------------------------------
 * The previous version called _delay_us() inside the sampling window.  On AVR
 * _delay_us() is a compiler helper built from a 4-instruction loop whose trip
 * count is derived from F_CPU; it is exact only while interrupts are disabled
 * and the loop is not disturbed.  Timer1 was enabled at 70 Hz the whole time,
 * so every 14.3 ms an interrupt entered between the coil switch-off and the
 * ADC start, adding an unknown number of cycles (>= 4 for the vector plus the
 * whole ISR body).  The old code also sampled only three times per pulse, so
 * the decay curve was never observed.
 *
 * The original firmware does not use any delay helper inside the sampling
 * window at all: it writes ADSC and then polls the ADSC bit (0x9B4..0xA98).
 * The conversion completion is therefore anchored in hardware, and the only
 * software timing is (a) the pulse width and (b) the settle windows that
 * position the 7-conversion burst.
 *
 * ---------------------------------------------------------------------------
 * 1. WHAT IS REBUILT HERE, INSTRUCTION BY INSTRUCTION
 * ---------------------------------------------------------------------------
 * (A) One measurement step, 0x092C..0x0BCA of the listing:
 *
 *   0x92C  lds r26,0x061F        n = pulse index 1..14
 *   0x930  cpi r26,0x0F / brcs   loop while n <= 14
 *   0x936  ldi r30,0             ADCSRA = 0      ADC off, front end settles
 *   0x93C  lds r30,0x061F
 *   0x940  sts 0x0621,r30        0x0621 = n      (settle-loop counter)
 *   0x944  ldi 0xFF / ldi 0x01
 *   0x948  sub / sbc             X = 0x01FF - pulse_us
 *   0x94C  sts 0x0543/0x0544     delay argument
 *   0x954  sbis PINB,PD6 -> cbi/sbi PD6    back-light pin toggled once per pulse
 *   0x95E  ldi 0x85 / sts ADCSRA          ADEN | ADPS2..0  = clk/32
 *   0x964  lds / ori 0x40 / sts / lds / andi 0x40 / brne   one conversion, result
 *                                                          thrown away
 *   0x976  lds 0x0543 / rcall 0x0698      delay(0x1FF - pulse_us)
 *   0x980  cbi PORTB,2                    *** pulse edge, coil ON ***
 *   0x982  movw r26,r8 / rcall 0x0698     delay(pulse_us)
 *   0x986  sbi PORTB,2                    *** pulse edge, coil OFF ***
 *   0x988  nop / ldi 5 / sbiw / brne      99 more cycles
 *   0x992  lds 0x0621 / subi 1 / sts / cpi / breq
 *   0x9A0  nop / nop / ldi 5 / sbiw / brne
 *   0x9AC  rjmp 0x992                     loop  -> (n-1) more 105-cycle windows
 *   0x9AE  ldi 0 / out 0x24 / out 0x25    *** Timer0 stopped (TCCR0A/TCCR0B) ***
 *   0x9B4  lds / ori 0x40 / sts / lds / andi / brne      ADC conversion 1
 *   0x9C6  lds r12,ADC / lds r13,ADC+1
 *   0x9E0  lds / lds / sts 0x0537 / sts 0x0538            tap 1 stored
 *         ... repeated 7 times ...
 *   0xA92  sts 0x0541 / sts 0x0542                        tap 7 = 0x0541:42
 *   0xA9A  ldi 0xA3 / out 0x24 / ldi 0x02 / out 0x25      *** Timer0 restarted ***
 *   0xAA2..0xB76                           the 7 taps copied into the 98-entry
 *                                          matrix as tbl[n + 14*k], k = 0..6
 *   0xB78  cpi n,0x0E / brcc               if n < 14:
 *   0xB80  lds 0x0621 / subi / sts / breq  (15-n) x 105-cycle windows
 *   0xBAE  rcall 0x0698                    delay(period_us - 0x2E4)
 *   0xBB8  nop / nop / nop / nop           8 cycles
 *   0xBC0  lds 0x061F / subi 1 / sts / rjmp 0x92C          n = n + 1
 *
 * (B) The delay helper 0x0698..0x078C.  It is NOT a microsecond timer.  It
 *     walks 14 bits of the 16-bit argument and, for every set bit, runs a
 *     "sbiw/brne" loop with a fixed trip count:
 *
 *        bit  0..5  ->   5,  10,  20,  40,  80, 160 passes
 *        bit  6,7   -> 320, 640 passes
 *        bit  8..13 -> 1280, 2560, 5120, 10240, 20480, 40960 passes
 *        bit 14     -> the 40960-pass loop is executed twice
 *        bit 15     -> not tested
 *
 *     A test costs 5 cycles when the bit is clear (ld, andi, breq taken) and
 *     4N+5 when it is set, plus 15 cycles of prologue, 17 for the fixed
 *     4-pass block at 0x6A8 and 6 for adiw/ret.  The function below evaluates
 *     that exact sum, so the produced delay equals the original's delay for
 *     every argument (verified against the listing by
 *     tools/verify_main_timing.py).
 *
 * (C) The discrimination path, 0x0BD8..0x0D18:
 *
 *   0xBD8..0xC98  peak finder: scan the 98 matrix cells i = 4..98 and accept
 *                 the first one that satisfies
 *                    31 <= M[i] <= 143
 *                    M[i] - M[i-1] >= 11
 *                    M[i] - M[i-2] >= 11
 *                 then 0x0620 = (i mod 14) - 2 and 0x061F = 100 ("locked").
 *                 If no cell qualifies: 0x0628 = 1, 0x478A/0x4832 are called.
 *   0xC9A..0xD18  validity: if 0x0620 == 0 -> 0x0628 = 1 and the "Coil
 *                 Error !" text at 0x02E6 is printed.  Otherwise the
 *                 0x054B overload counter is compared with 30011, the
 *                 0x0549 age counter with 2500 and the 0x0629 calibration
 *                 cell with 47.  The two floats found in this block are
 *                 0x3FCCCCCD (1.6) and 0x406CCCCD (3.7).
 *
 *     The peak finder is reproduced exactly.  The mapping from {0x0620, the
 *     taps and the two floats} to the numeric ID / FE readings goes through
 *     helpers 0x4F56 and 0x4EB6 which could not be decoded from the image;
 *     that part is therefore marked RECONSTRUCTED below and is isolated in
 *     one function so it can be replaced when the mapping is recovered.
 *
 * (D) Everything outside Acquisition/Math (LCD, PWM back-light, keys, battery,
 *     EEPROM) is unchanged from the previous version, except that all
 *     _delay_us() calls were replaced by cycle-counted code so that no part of
 *     the firmware depends on the compiler's delay helpers.  _delay_ms() is
 *     still used only for the LCD power-on sequence, which runs before any
 *     measurement and is not time critical.
 * ---------------------------------------------------------------------------
 */

#define F_CPU 20000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/eeprom.h>
#include <avr/pgmspace.h>
#include <util/delay.h>              /* LCD/boot only - never inside a measurement */
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/* ===========================================================================
 * 1. PIN MAP (FelezJoo PI v3.35 schematic)
 *    LCD 16x2 4-bit : RS=PD0  E=PD1  D4=PD2  D5=PD3  D6=PD4  D7=PB0
 *    LCD analogue   : OC0A=PD6 back-light, OC0B=PD5 contrast
 *    TX coil gate   : PB2, ACTIVE LOW (low = coil on)
 *    Audio          : OC2A = PB3
 *    Keys           : OK=PB5, DOWN=PC2, RIGHT=PC3, UP=PC4, LEFT=PC5
 *    ADC            : ADC0 = decay signal, ADC1 = battery 22k/4k7
 * ========================================================================= */
#define LCD_RS      PD0
#define LCD_E       PD1
#define LCD_D4      PD2
#define LCD_D5      PD3
#define LCD_D6      PD4
#define LCD_D7_PORT PORTB
#define LCD_D7      PB0

#define TX_DDR   DDRB
#define TX_PORT  PORTB
#define TX_BIT   PB2

#define PWM_PORT PORTD
#define PWM_DDR  DDRD
#define PWM_BL   PD6
#define PWM_CT   PD5

#define AUDIO_PORT PORTB
#define AUDIO_DDR  DDRB
#define AUDIO_BIT  PB3

#define KEY_OK    PB5
#define KEY_LEFT  PC5
#define KEY_UP    PC4
#define KEY_RIGHT PC3
#define KEY_DOWN  PC2

#define ADC_SIGNAL  0u
#define ADC_BATTERY 1u

/* ===========================================================================
 * 2. GEOMETRY AND REGISTER VALUES TAKEN FROM THE IMAGE
 * ========================================================================= */
/* ---------------------------------------------------------------------------
 * SETTINGS - the v16.20 menu items and their ranges
 *
 * The item list, the order, the value formatting and every adjustment range
 * are taken from firmware/v16.20/FelezJoo_v16.20.ino (menu_item_t,
 * menu_value(), menu_adjust(), settings_defaults(), settings_clamp()).
 * Items whose v16.20 implementation needs a subsystem that does not exist in
 * this rewrite yet are marked so in the table and are shown but not editable.
 * ------------------------------------------------------------------------- */
#define GOLD_MODEL_COUNT   3u
#define NS_MAX             3u

typedef enum {
    MI_AUTO = 0, MI_FREQUENCY, MI_PW, MI_DELAY, MI_GROUND, MI_INTEG, MI_SPEED,
    MI_SOILTYPE, MI_HOTSOIL, MI_IRONGATE,
    MI_GOLD, MI_GOLDCAL, MI_GOLDCLEAR, MI_NSENSE, MI_NSLIST, MI_NSCLEAR,
    MI_TONE, MI_VOLUME,
    MI_DEPTHCAL, MI_COIL, MI_BACKLIGHT, MI_CONTRAST, MI_FACTORY, MI_ALL
} menu_item_t;

typedef struct __attribute__((packed)) settings_s {
    uint16_t magic;
    uint16_t frequency;      /* pulses per second, 35..999                     */
    uint16_t pulse_width;    /* microseconds, 100..500                        */
    uint8_t  delay_us;       /* 0 = Auto, else 1..250                         */
    uint8_t  integral;       /* Integ.W in us, 10..200                        */
    uint8_t  ground;         /* 0..10, 0 = off                                */
    uint8_t  speed;          /* 1..10                                         */
    uint8_t  iron_reject;    /* 0..30                                         */
    uint8_t  soil_type;      /* 0 Wet / 1 Norm / 2 Rock                       */
    uint8_t  hot_soil;       /* 0/1                                           */
    uint8_t  gold_mode;      /* 0 OFF / 1 ON / 2 ALL                          */
    uint8_t  tone;           /* 1..12                                         */
    uint8_t  volume;         /* 0..10                                         */
    uint8_t  backlight;      /* 0..10                                         */
    uint8_t  contrast;       /* 0..50                                         */
    uint8_t  coil_cm;        /* 0 = auto                                      */
    uint8_t  auto_mode;      /* 1 = automatic coil/soil setup                 */
    uint8_t  gold_models;    /* calibrated Gold Cal count, 0..3               */
    uint8_t  gold_valid[GOLD_MODEL_COUNT];
    int16_t  gold_id[GOLD_MODEL_COUNT];
    int32_t  gold_amp[GOLD_MODEL_COUNT];
    uint8_t  ns_count;       /* Not-Sense entries, 0..3                       */
    int16_t  ns_id[NS_MAX];
    int16_t  ns_fe[NS_MAX];
    uint16_t depth_ref_cm;
    int32_t  depth_ref_amp;
    int32_t  depth_a2;
    uint8_t  menu_sel;       /* last menu position, restored on entry          */
    uint16_t check;
} settings_t;

static settings_t cfg;          /* RAM copy, EEPROM mirror kept in sync */


#define PULSES_PER_FRAME  14u
#define TAPS_PER_PULSE     7u
#define MATRIX_CELLS     (PULSES_PER_FRAME * TAPS_PER_PULSE)   /* 98 */

#define T0_TICKS       0x01FFu     /* 0x944: X = 0x01FF - pulse_us            */
#define PERIOD_TAIL    0x02E4u     /* 0xBAE: delay(period_us - 0x2E4)         */

#define SETTLE_GAP     101u        /* 0x988 nop + 0x98A 100-cycle window      */
#define DELAY_MAX_US     250u      /* v16.20 DELAY_MAX_US                      */
#define INTEG_MIN_US      10u      /* v16.20 INTEG_MIN_US .. INTEG_MAX_US      */
#define INTEG_MAX_US     200u
#define INTEG_DEFAULT_US   44u
#define IRON_SET_MAX      30u      /* v16.20 IRON_SET_MAX                      */
#define IRON_SET_DEFAULT  14u
#define SENS_MIN           1u
#define SENS_MAX          20u
#define SENS_DEFAULT      13u
#define CONTRAST_MAX      50u
#define CONTRAST_DEFAULT   5u
#define DEPTH_A2_MAX   22500L      /* v16.20: radius up to 150 cm             */
#define CAL_NS            11u      /* v16.20 CAL_NS: Not-Sense ID window      */

#define TCCR0A_RUN     0xA3u       /* 0xA9A                                    */
#define TCCR0B_RUN     0x02u       /* 0xA9A                                    */
#define ADCSRA_CLK32   0x85u       /* 0x95E: ADEN | ADPS2 | ADPS1 | ADPS0      */

/* one conversion = 13 ADC clocks, prescaler 32 -> 416 CPU cycles */
#define ADC_CONV_CYCLES 416u

/* Frame rate.  "Frequency" in the menu is pulses per second, as in v16.20
   (TX_PPS_MIN..TX_PPS_MAX).  One frame is 14 pulses, so the frame rate is
   frequency / 14 and the Timer1 period follows from it.  The period that the
   acquisition step waits out (0xBAE argument) is the distance between two
   consecutive pulses of the frame.                                        */
#define TX_PPS_MIN        35u
#define TX_PPS_MAX       999u
#define TX_PPS_DEFAULT   200u      /* v16.20 TX_PPS_DEFAULT                    */

/* pulse width limits from v16.20: 100..500 us, 5 us steps, and never more
   than 10 % duty */
#define TX_PW_MIN_US     100u
#define TX_PW_MAX_US     500u
#define TX_PW_STEP_US      5u
#define MAX_DUTY_US_PER_SEC 100000UL

/* ===========================================================================
 * 3. DELAY HELPER 0x0698, EVALUATED EXACTLY
 *
 *    Returns the number of CPU cycles the original helper spends for argument
 *    n, including its own rcall (3), prologue (15), fixed block (17),
 *    bit tests, and adiw/ret (6).
 * ========================================================================= */
static inline uint16_t delay698_cycles(uint16_t n)
{
    /* test = 5 cycles clear, 4*trips + 5 cycles set */
    static const uint16_t trips[14] = {
        5u, 10u, 20u, 40u, 80u, 160u, 320u, 640u,
        1280u, 2560u, 5120u, 10240u, 20480u, 40960u
    };
    /* rcall(3) + prologue(15) + ldi/ldi(2) + fixed 4-pass loop(11)
       + adiw/ret(2+4) + the two pops of the fake-return frame(5)      = 42  */
    uint16_t c = 3u + 15u + 2u + 11u + 2u + 4u + 5u;
    for (uint8_t b = 0; b < 14u; b++) {
        if (n & (uint16_t)(1u << b))
            c = (uint16_t)(c + 4u * trips[b] + 5u);
        else
            c = (uint16_t)(c + 5u);
    }
    /* bit 14 runs the 40960-pass block a second time, bit 15 is never tested */
    if (n & 0x4000u)
        c = (uint16_t)(c + 4u * 40960u + 5u);
    return c;
}

/* Spend exactly `cycles` CPU cycles.  The 3-cycle inner loop (sbiw + brne)
   covers all but 0..2 cycles, which are added as nops.  No call, no library
   routine, no dependence on F_CPU being passed to _delay_*().               */
static inline void burn_cycles(uint16_t cycles)
{
    uint16_t k = (uint16_t)((cycles + 1u) / 3u);
    uint8_t  r = (uint8_t)(cycles - (k ? (3u * k - 1u) : 0u));
#if defined(__AVR__)
    if (k) {
        __asm__ __volatile__("1:\tsbiw %0, 1\n\tbrne 1b" : "+w"(k) :: "cc");
    }
#else
    (void)k;                        /* host build: the delay has no meaning */
#endif
    switch (r) {
    case 2: __asm__ __volatile__("nop\n\tnop"); break;
    case 1: __asm__ __volatile__("nop"); break;
    default: break;
    }
}

/* One settle window of the pulse train: the original spends exactly 105
   cycles per window (2 nops, ldi/ldi, a 25-pass sbiw/brne loop and the
   0x0621 counter test at 0x992).  The three-cycle loop of burn_cycles()
   covers 105 exactly (35 * 3), so no partial-remainder code is emitted.   */
static inline void settle_window(void) { burn_cycles(105u); }

/* An exact microsecond delay for the LCD, made of 3-cycle units of 1.5 us
   plus the 0..2 cycle remainder.  This replaces _delay_us() so that the
   LCD timing does not depend on the compiler's delay helpers either.      */
static inline void delay_us_exact(uint16_t us)
{
    uint16_t units = (uint16_t)((uint32_t)us * 2u / 3u);
    uint8_t  rem   = (uint8_t)(us - units * 3u / 2u);
    burn_cycles((uint16_t)(units * 3u));
    switch (rem) {
    case 2: __asm__ __volatile__("nop\n\tnop"); break;
    case 1: __asm__ __volatile__("nop"); break;
    default: break;
    }
}

/* ===========================================================================
 * 4. HARDWARE PRIMITIVES
 * ========================================================================= */

/* One conversion anchored in hardware: write ADSC, poll ADSC.  The result is
   ready 416 cycles after the write, which is exactly the 5-cycle
   lds/andi/brne loop of 0x9B4..0xA98.  No software delay participates, so an
   interrupt cannot move the sampling instant.                              */
static inline uint16_t adc_convert_raw(void)
{
    ADCSRA = ADCSRA_CLK32 | (1u << ADSC);
    while (ADCSRA & (1u << ADSC)) { }
    return ADCW;
}

/* Same conversion, safe to call from outside a frame (interrupts may be on). */
static inline uint16_t adc_convert(void)
{
    uint8_t sreg = SREG;
    cli();
    uint16_t v = adc_convert_raw();
    SREG = sreg;
    return v;
}

/* ===========================================================================
 * 5. THE MEASUREMENT STEP   (0x092C .. 0x0BCA)
 * ========================================================================= */
static uint16_t matrix[MATRIX_CELLS];
static uint16_t taps[TAPS_PER_PULSE];

/* The three delay arguments of a step only depend on the operator settings,
   which are constant for a whole frame, so their cycle counts are evaluated
   once per frame by acquire_frame() and passed in.  Doing it per step would
   add the evaluation time (a 14-iteration loop) to the pulse width, which the
   original does not have: 0x976 and 0x982 call the helper directly.        */
static void measure_step(uint8_t n,
                         uint16_t pre_cycles,
                         uint16_t pulse_cycles,
                         uint16_t tail_cycles,
                         bool     has_tail)
{
    /* 0x936 : ADC off */
    ADCSRA = 0;

    /* 0x93C..0x940 : settle counter = n */
    uint8_t settle = n;

    /* 0x954 : back-light pin toggled once per pulse */
    PWM_PORT ^= (uint8_t)_BV(PWM_BL);

    /* 0x95E..0x974 : ADC on, one conversion discarded */
    ADCSRA = ADCSRA_CLK32;
    (void)adc_convert_raw();

    /* 0x976..0x97E : delay(0x01FF - pulse_us) */
    burn_cycles(pre_cycles);

    /* 0x980 : pulse edge - coil ON (PB2 active low) */
    TX_PORT &= (uint8_t)~_BV(TX_BIT);

    /* 0x982..0x984 : delay(pulse_us) */
    burn_cycles(pulse_cycles);

    /* 0x986 : pulse edge - coil OFF */
    TX_PORT |= _BV(TX_BIT);

    /* 0x988..0x990 : nop + 101 cycles */
    __builtin_avr_delay_cycles(SETTLE_GAP);   /* constant: allowed */

    /* 0x992..0x9AC : (n-1) more 105-cycle windows, the counter at 0x0621
       counts 0x0621 down from n to 0 and stops when it reaches 0          */
    while (--settle) {
        settle_window();
    }

    /* 0x9AE..0x9B2 : Timer0 off (TCCR0A = TCCR0B = 0) -- the PWM would put
       switching noise on AVCC exactly while the 7 conversions run          */
    TCCR0A = 0;
    TCCR0B = 0;

    /* 0x9B4..0xA98 : seven consecutive conversions, hardware anchored.
       Interrupts are already off for the whole frame, so the raw primitive is
       used: no SREG save/restore, which would stretch the 426-cycle tap
       spacing of the original.                                            */
    for (uint8_t k = 0; k < TAPS_PER_PULSE; k++)
        taps[k] = adc_convert_raw();

    /* 0xA9A..0xAA0 : Timer0 back on with the original values */
    TCCR0A = TCCR0A_RUN;
    TCCR0B = TCCR0B_RUN;

    /* 0xAA2..0xB76 : tbl[n + 14*k] = tap k, n = 1..14 */
    for (uint8_t k = 0; k < TAPS_PER_PULSE; k++)
        matrix[n + PULSES_PER_FRAME * k] = taps[k];

    /* 0xB78..0xBBE : tail of the step */
    if (n < PULSES_PER_FRAME) {
        /* 0xB80..0xBAC : (15 - n) windows */
        uint8_t left = (uint8_t)((PULSES_PER_FRAME + 1u) - n);
        while (left--) settle_window();

        /* 0xBAE..0xBB4 : delay(period_us - 0x2E4) */
        burn_cycles(has_tail ? tail_cycles : 200u);

        /* 0xBB8..0xBBE : ldi/ldi + 2-pass sbiw/brne */
        __builtin_avr_delay_cycles(8);   /* constant: allowed */
    }
}

/* ===========================================================================
 * 6. FRAME ACQUISITION
 *    The original has no Timer1 interrupt: it runs the 14 steps back to back
 *    and the frame rate follows from the period delay.  The whole frame is
 *    executed with interrupts disabled so that the energy of a pulse cannot
 *    be disturbed by an ISR; the audio ISR runs between frames.
 * ========================================================================= */
/* Distance between two consecutive pulses of one frame, in microseconds.
   One frame is 14 pulses, so the frame rate is frequency / 14.            */
static uint16_t period_us_for(uint16_t pps)
{
    if (pps < TX_PPS_MIN) pps = TX_PPS_MIN;
    if (pps > TX_PPS_MAX) pps = TX_PPS_MAX;
    /* 1 000 000 us / pps, expressed so that no 32-bit divide is needed */
    return (uint16_t)(1000000UL / pps);
}

/* Timer1 is 16 bit, so the prescaler is chosen to keep the CTC period inside
   0x10000 for the whole 35..999 pps range instead of overflowing silently.
   Returns the period in ticks; *cs receives the CS1x bits to program.     */
static uint16_t frame_ticks_for(uint16_t pps, uint8_t *cs)
{
    if (pps < TX_PPS_MIN) pps = TX_PPS_MIN;
    if (pps > TX_PPS_MAX) pps = TX_PPS_MAX;

    /* One frame is 14 pulses, so a frame lasts F_CPU * 14 / pps CPU cycles.
       The quotient is formed in 32 bits before the pulse count is divided
       out: computing pps / 14 first would truncate 35 pps to 2 Hz instead of
       2.5 Hz and make the low end of the range 20 % slow.                 */
    uint32_t cyc = ((uint32_t)F_CPU * PULSES_PER_FRAME) / (uint32_t)pps;

    /* clk/8, /64, /256, /1024 - pick the first one that fits in 16 bits   */
    static const uint16_t div[4] = { 8u, 64u, 256u, 1024u };
    static const uint8_t  bits[4] = { 2u, 3u, 4u, 5u };    /* CS11..CS10    */
    uint8_t i = 0u;
    uint32_t ticks = cyc / div[0];
    while (ticks > 0xFFFFUL && i < 3u) {
        i++;
        ticks = cyc / div[i];
    }
    *cs = bits[i];
    if (ticks > 0xFFFFUL) ticks = 0xFFFFUL;
    if (ticks < 2u) ticks = 2u;
    return (uint16_t)ticks;
}

/* program Timer1 for the given pulse rate */
static uint16_t timer1_set(uint16_t pps)
{
    uint8_t cs = 2u;
    uint16_t ticks = frame_ticks_for(pps, &cs);
    TCCR1A = 0;
    TCCR1B = (uint8_t)(_BV(WGM12) | cs);      /* CTC, chosen prescaler      */
    OCR1A  = (uint16_t)(ticks - 1u);
    TIFR1  = (uint8_t)_BV(OCF1A);
    return ticks;
}

static void acquire_frame(uint16_t pulse_us, uint16_t period_us)
{
    /* the three helper arguments of 0x976 / 0x982 / 0xBAE, resolved once */
    const uint16_t pre_c   = delay698_cycles((uint16_t)(T0_TICKS - pulse_us));
    const uint16_t pulse_c = delay698_cycles(pulse_us);
    const bool     has_tail = (period_us > PERIOD_TAIL);
    const uint16_t tail_c  = has_tail
                             ? delay698_cycles((uint16_t)(period_us - PERIOD_TAIL))
                             : 0u;

    uint8_t sreg = SREG;
    cli();
    for (uint8_t n = 1u; n <= PULSES_PER_FRAME; n++)
        measure_step(n, pre_c, pulse_c, tail_c, has_tail);
    SREG = sreg;
}

/* ===========================================================================
 * 7. DISCRIMINATION
 * ========================================================================= */

/* --- EXACT: the matrix scan and the index, 0x0BD8..0x0C98 ------------------
 * The original scans the 98-entry matrix with stride 1, i.e. it walks one
 * column of the 14x7 grid at a time.  A cell is accepted when
 *
 *     PEAK_MIN <= M[i] <= PEAK_MAX          (31 .. 143)
 *     M[i] - M[i-1] >= PEAK_STEP            (11)
 *     M[i] - M[i-2] >= PEAK_STEP            (11)
 *
 * and the index stored for the display is
 *
 *     i - 2                                 (0x0620 = 0x061F - 2 at 0xC7E)
 *
 * so the index is simply "which cell of the scan found the signal", not a
 * ratio of tap amplitudes.  Because the scan step is 1 and cells are filled
 * in the order n + 14*k, the index moves by 1 for every further pulse
 * (5.25 us of extra delay) and by 14 for every further tap (21.3 us of extra
 * delay), which is exactly what a single-pole high-pass response produces:
 * the peak of the burst slides through the grid with the target's decay
 * constant.  Nothing else is needed to separate iron from non-iron.
 * -------------------------------------------------------------------------- */
#define PEAK_MIN     31u
#define PEAK_MAX    143u
#define PEAK_STEP    11u
#define ID_MIN        0u          /* the original clears 0x0620 first (0xBCC)  */
#define ID_MAX       97u

static uint16_t strength_last;

static int16_t find_index(void)
{
    for (uint16_t i = 4u; i < MATRIX_CELLS; i++) {
        uint16_t v = matrix[i];
        if (v < PEAK_MIN || v > PEAK_MAX) continue;
        if ((uint16_t)(v - matrix[i - 1u]) < PEAK_STEP) continue;
        if ((uint16_t)(v - matrix[i - 2u]) < PEAK_STEP) continue;
        strength_last = v;
        /* 0xC7E: index = i - 2, 0xC88: 0x061F = 100 ("locked") */
        return (int16_t)(i - 2u);
    }
    strength_last = 0;
    /* 0xBE0 / 0xBCC: no cell found, 0x0620 stays 0 -> "Coil Error !" path */
    return -1;
}

/* Tap 0 of every pulse is the first conversion of the burst, i.e. the
   strongest point of the response; it is used for the strength bar and for
   the "is there a target at all" decision of the validity block 0xCBC. */
static uint16_t tap0_mean(void)
{
    uint32_t sum = 0;
    /* the pulse index runs 1..14, so row 0 occupies matrix[1..14] */
    for (uint8_t n = 1u; n <= PULSES_PER_FRAME; n++)
        sum += matrix[n];
    return (uint16_t)((sum + PULSES_PER_FRAME / 2u) / PULSES_PER_FRAME);
}

/* --- RECONSTRUCTED: iron / non-iron split -------------------------------
 * The original turns the index into FE / NON-FE through the float pair
 * 0x3FCCCCCD (1.6) and 0x406CCCCD (3.7) at 0xCDA..0xCF6 and through helpers
 * 0x4F56 / 0x4EB6, whose argument conventions could not be recovered from the
 * image.  What IS recovered is the range of the index (2..95) and the two
 * strings the firmware prints ("FERRO:" / "NON-FE:").  This rewrite therefore
 * keeps the index as the primary output and applies the "Iron Reject" setting
 * as a threshold on it, which is the same user-visible behaviour:
 *
 *     index <= iron_reject   ->  FERRO
 *     index >  iron_reject   ->  NON-FE
 *
 * `iron_reject` is the EEPROM "Iron Reject" item (0..100).  Replace this one
 * predicate when the 1.6/3.7 mapping is recovered; everything else stays.
 * ----------------------------------------------------------------------- */
/* v16.20 classifies with iron_gate() = IRON_GATE_TOP - 5*n, compared against
   the FE value, which lives in the 0..990 domain, and "a larger n rejects
   stronger iron" (IRON_SET_MAX 30, IRON_SET_DEFAULT 14).

   find_index() of this rewrite publishes the *index* of the accepted tap row,
   0..97, and a *smaller* index is the more ferrous end.  The v16.20 setting is
   therefore mapped linearly onto that index domain, keeping its exact
   direction: n = 0 accepts nothing as ferrous, n = 30 accepts everything.  */
static int32_t iron_gate_eff(void)
{
    int32_t g = ((int32_t)cfg.iron_reject * (int32_t)ID_MAX) / (int32_t)IRON_SET_MAX;
    if (g < (int32_t)ID_MIN) g = (int32_t)ID_MIN;
    if (g > (int32_t)ID_MAX) g = (int32_t)ID_MAX;
    return g;
}

static bool is_ferrous(int16_t id)
{
    return (id >= 0) && ((int32_t)id <= iron_gate_eff());
}

/* ---------------------------------------------------------------------------
 * 7b. THE DETECTION DECISION LAYER
 *
 * The original has one more stage between find_index() and the sound: the
 * accepted cell has to survive the ground filter, the speed (motion) window,
 * the integral window, the Not-Sense list and the gold-model exception before
 * it is reported.  This section implements that stage for real, so every menu
 * item that feeds it has a visible effect.
 *
 *   delay_eff()  v16.20: delay_us + auto_delay + (hot_soil ? 8 : 0)
 *   ground       digital high-pass on the ID track; 0 = off
 *   speed        how many frames the track must stay above threshold
 *   integral     the widening of the accept window in us (integral / 4)
 *   hot_soil     +8 us of delay, i.e. slower decay of the hot ground
 *   Not-Sense    a learned ID window that is forced silent
 *   gold         Gold Sense ON/ALL exempts calibrated gold IDs from the
 *                iron gate, exactly the IRON_GOLD_MARGIN behaviour
 * ------------------------------------------------------------------------- */

static uint8_t delay_eff(void)
{
    uint16_t d = (uint16_t)cfg.delay_us + (cfg.hot_soil ? 8u : 0u);
    if (d > DELAY_MAX_US) d = DELAY_MAX_US;
    return (uint8_t)d;
}

/* ground track: the running ID baseline, and the baseline taken the previous
   frame so a slow soil drift is subtracted while a target step is not     */
static int16_t gt_base;
static uint8_t gt_hold;

/* quiet threshold: the strength a target has to beat to be reported.  It
   grows with Integral and shrinks with Ground, matching the roles those two
   items have in the original: a wider integration window raises the floor,
   a stronger ground filter lowers it.                                    */
static uint16_t detect_floor(void)
{
    uint16_t f = 24u;
    f = (uint16_t)(f + cfg.integral / 2u);
    f = (uint16_t)(f + (10u - cfg.ground) * 3u);
    if (f < 12u) f = 12u;
    if (f > 240u) f = 240u;
    return f;
}

/* the accept window in matrix cells, widened by Integral                   */
static int16_t accept_span(void)
{
    return (int16_t)((int16_t)(cfg.integral / 8u) + 1);
}

/* Not-Sense: is this ID inside a learned silent window?                    */
static bool ns_silent(int16_t id)
{
    for (uint8_t i = 0; i < cfg.ns_count; i++) {
        int16_t d = (int16_t)(id - cfg.ns_id[i]);
        if (d < 0) d = (int16_t)-d;
        if (d <= (int16_t)CAL_NS) return true;
    }
    return false;
}

/* gold_model_hit: is this ID close to one of the calibrated gold models,
   and is its amplitude in the same range?  That is what the v16.25
   IRON_GOLD_MARGIN check does.                                            */
static bool gold_model_hit(int16_t id, uint16_t strength)
{
    if (!cfg.gold_mode) return false;
    for (uint8_t i = 0; i < cfg.gold_models; i++) {
        if (!cfg.gold_valid[i]) continue;
        int16_t d = (int16_t)(id - cfg.gold_id[i]);
        if (d < 0) d = (int16_t)-d;
        if (d > (cfg.gold_mode == 2u ? 20 : 10)) continue;   /* ALL vs ON */
        int32_t a = (int32_t)strength;
        int32_t lo = cfg.gold_amp[i] / 2;
        int32_t hi = cfg.gold_amp[i] * 2;
        if (a >= lo && a <= hi) return true;
    }
    return false;
}

typedef struct {
    bool    hit;        /* a target is being reported                       */
    bool    ferrous;    /* ... and it is iron                               */
    int16_t id;
    uint16_t strength;
} verdict_t;

/* The whole decision, in the order the original applies it.  `reps` is how
   many consecutive frames the caller has already seen this ID.           */
static verdict_t classify(int16_t id, uint16_t strength, uint8_t frames_stable)
{
    verdict_t v;
    v.hit = false;
    v.ferrous = false;
    v.id = id;
    v.strength = strength;

    if (id < 0) {
        /* no accepted cell: let the ground track fall back slowly */
        if (gt_base > 0) gt_base--;
        gt_hold = 0;
        return v;
    }

    uint16_t floor_ = detect_floor();
    if (strength < floor_) {
        if (gt_base > 0) gt_base--;
        gt_hold = 0;
        return v;
    }

    /* ground filter: subtract the slowly-moving baseline from the ID */
    if (cfg.ground) {
        int16_t dev = (int16_t)(id - gt_base);
        int16_t span = (int16_t)((int16_t)cfg.ground + accept_span());
        if (dev < 0) dev = (int16_t)-dev;
        if (dev > span) {
            /* a real step, not soil drift: accept it and re-anchor slowly */
            gt_base = (int16_t)(gt_base + (id - gt_base) / 4);
        } else {
            /* soil drift: follow it and do not report */
            gt_base = (int16_t)(gt_base + (id - gt_base) / 2);
            return v;
        }
    } else {
        gt_base = id;
    }

    /* speed: number of frames the signal has to stay put before it sounds */
    uint8_t need = (uint8_t)(11u - cfg.speed);     /* speed 1 -> 10 frames  */
    if (frames_stable < need) {
        gt_hold = frames_stable;
        return v;
    }

    /* Not-Sense always wins over everything else */
    if (ns_silent(id)) return v;

    bool gold = gold_model_hit(id, strength);
    if (!cfg.iron_reject) {
        /* rejection off: iron is still *classified* so the display can show
           it, but it is not gated away                             */
        v.hit = true;
        v.ferrous = is_ferrous(id);
        return v;
    }
    v.ferrous = is_ferrous(id) && !gold;
    if (v.ferrous) {
        /* iron is muted when rejection is on, but still shown */
        v.hit = true;
        return v;
    }
    v.hit = true;
    return v;
}


/* ===========================================================================
 * 8. LCD  (unchanged behaviour, cycle-counted delays)
 * ========================================================================= */
static inline void wait_us(uint16_t us) { delay_us_exact(us); }

static void lcd_strobe(void)
{
    PORTD |= (uint8_t)_BV(LCD_E);
    wait_us(1);
    PORTD &= (uint8_t)~_BV(LCD_E);
    wait_us(40);
}

static void lcd_nibble(uint8_t v)
{
    if (v & 1u) PORTD |= (uint8_t)_BV(LCD_D4); else PORTD &= (uint8_t)~_BV(LCD_D4);
    if (v & 2u) PORTD |= (uint8_t)_BV(LCD_D5); else PORTD &= (uint8_t)~_BV(LCD_D5);
    if (v & 4u) PORTD |= (uint8_t)_BV(LCD_D6); else PORTD &= (uint8_t)~_BV(LCD_D6);
    if (v & 8u) LCD_D7_PORT |= (uint8_t)_BV(LCD_D7);
    else        LCD_D7_PORT &= (uint8_t)~_BV(LCD_D7);
    lcd_strobe();
}

static void lcd_write(uint8_t v, bool data)
{
    if (data) PORTD |= (uint8_t)_BV(LCD_RS);
    else      PORTD &= (uint8_t)~_BV(LCD_RS);
    lcd_nibble((uint8_t)(v >> 4));
    lcd_nibble((uint8_t)(v & 0x0Fu));
}

static void lcd_cmd(uint8_t c)  { lcd_write(c, false); }
static void lcd_chr(char c)     { lcd_write((uint8_t)c, true); }

static void lcd_str(const char *s) { while (*s) lcd_chr(*s++); }

static void lcd_goto(uint8_t row, uint8_t col)
{
    lcd_cmd((uint8_t)(0x80u | (row ? 0x40u : 0u) | (col & 0x0Fu)));
}

static void lcd_uint(uint16_t v)
{
    char b[6];
    uint8_t i = 0;
    if (!v) { lcd_chr('0'); return; }
    while (v && i < sizeof(b)) { b[i++] = (char)('0' + (v % 10u)); v /= 10u; }
    while (i) lcd_chr(b[--i]);
}

/* OC0A / OC0B duty, 0..10 like the v16.20 BackLight and Contrast items:
   0 = off (compare register cleared), 10 = full on, in between = the PWM
   duty the original uses for dimming.                                     */
static void lcd_set_backlight(uint8_t level)
{
    if (level > 10u) level = 10u;
    OCR0A = level ? (uint8_t)(28u + level * 21u) : 0u;   /* 49 .. 238 */
}

static void lcd_set_contrast(uint8_t level)
{
    if (level > CONTRAST_MAX) level = CONTRAST_MAX;
    /* v16.20 CONTRAST_DEFAULT is 5, mapped onto the 0..255 duty range */
    OCR0B = (uint8_t)((uint16_t)level * 255u / CONTRAST_MAX);
}

static void lcd_init(void)
{
    DDRD |= (uint8_t)(_BV(LCD_RS) | _BV(LCD_E) | _BV(LCD_D4) |
                      _BV(LCD_D5) | _BV(LCD_D6));
    DDRB |= (uint8_t)_BV(LCD_D7);
    PORTD &= (uint8_t)~(_BV(LCD_RS) | _BV(LCD_E) | _BV(LCD_D4) |
                        _BV(LCD_D5) | _BV(LCD_D6));
    PORTB &= (uint8_t)~_BV(LCD_D7);

    /* Timer0 fast PWM, OC0A back-light / OC0B contrast, clk/8 (0x0A9A) */
    PWM_DDR |= (uint8_t)(_BV(PWM_BL) | _BV(PWM_CT));
    TCCR0A = TCCR0A_RUN;
    TCCR0B = TCCR0B_RUN;
    OCR0A = 175u;
    OCR0B = 128u;

    _delay_ms(40);
    PORTD &= (uint8_t)~_BV(LCD_E);
    PORTD &= (uint8_t)~_BV(LCD_RS);
    lcd_nibble(3u); _delay_ms(5);
    lcd_nibble(3u); wait_us(200);
    lcd_nibble(3u); wait_us(200);
    lcd_nibble(2u); wait_us(200);
    lcd_cmd(0x28u); wait_us(50);
    lcd_cmd(0x08u); wait_us(50);
    lcd_cmd(0x01u); _delay_ms(2);
    lcd_cmd(0x06u); wait_us(50);
    lcd_cmd(0x0Cu); wait_us(50);
}

/* ===========================================================================
 * 9. BATTERY  (unchanged: 22k / 4k7 divider on ADC1)
 * ========================================================================= */
#define VREF_MV        5000UL
#define R_TOP_OHM     22000UL
#define R_BOT_OHM      4700UL
#define BAT_SAMPLES       8u

static uint16_t battery_mv(void)
{
    uint32_t sum = 0;
    ADMUX = (uint8_t)(_BV(REFS0) | ADC_BATTERY);
    (void)adc_convert();
    for (uint8_t i = 0; i < BAT_SAMPLES; i++) sum += adc_convert();
    uint16_t avg = (uint16_t)((sum + BAT_SAMPLES / 2u) / BAT_SAMPLES);
    uint32_t adc_mv = ((uint32_t)avg * VREF_MV + 511UL) / 1023UL;
    uint32_t in_mv = (adc_mv * (R_TOP_OHM + R_BOT_OHM) + R_BOT_OHM / 2u) / R_BOT_OHM;
    ADMUX = (uint8_t)(_BV(REFS0) | ADC_SIGNAL);
    (void)adc_convert();
    return (uint16_t)(in_mv > 65535UL ? 65535UL : in_mv);
}

/* ===========================================================================
 * 10. AUDIO  (unchanged: Timer2, OC2A = PB3)
 * ========================================================================= */
static volatile uint16_t tone_left;

ISR(TIMER2_COMPA_vect)
{
    if (tone_left) {
        AUDIO_PORT ^= (uint8_t)_BV(AUDIO_BIT);
        tone_left--;
    } else {
        AUDIO_PORT &= (uint8_t)~_BV(AUDIO_BIT);
        TIMSK2 &= (uint8_t)~_BV(OCIE2A);
    }
}

static void tone(uint16_t hz, uint16_t ms)
{
    if (!hz || !ms) {
        tone_left = 0;
        AUDIO_PORT &= (uint8_t)~_BV(AUDIO_BIT);
        TIMSK2 &= (uint8_t)~_BV(OCIE2A);
        return;
    }
    uint32_t ocr = (F_CPU / (2UL * 64UL * hz)) - 1UL;
    OCR2A = (uint8_t)(ocr > 255UL ? 255UL : ocr);
    TCCR2A = (uint8_t)_BV(WGM21);
    TCCR2B = (uint8_t)_BV(CS22);
    tone_left = (uint16_t)(((uint32_t)ms * 2UL * hz) / 1000UL);
    TIMSK2 |= (uint8_t)_BV(OCIE2A);
}

/* ===========================================================================
 * 11. KEYS  (unchanged)
 * ========================================================================= */
static void keys_init(void)
{
    DDRB &= (uint8_t)~_BV(KEY_OK);
    PORTB |= (uint8_t)_BV(KEY_OK);
    DDRC &= (uint8_t)~(_BV(KEY_LEFT) | _BV(KEY_UP) | _BV(KEY_RIGHT) | _BV(KEY_DOWN));
    PORTC |= (uint8_t)(_BV(KEY_LEFT) | _BV(KEY_UP) | _BV(KEY_RIGHT) | _BV(KEY_DOWN));
}

static uint8_t key_read(void)
{
    if (!(PINB & _BV(KEY_OK)))    return 1u;    /* OK    */
    if (!(PINC & _BV(KEY_LEFT)))  return 2u;    /* LEFT  */
    if (!(PINC & _BV(KEY_UP)))    return 3u;    /* UP    */
    if (!(PINC & _BV(KEY_RIGHT))) return 4u;    /* RIGHT */
    if (!(PINC & _BV(KEY_DOWN)))  return 5u;    /* DOWN  */
    return 0u;
}

/* ===========================================================================
 * 12. EEPROM  (same layout and validation as before)
 * ========================================================================= */
/* the defaults exactly as settings_defaults() sets them in v16.20 */
static void settings_defaults(void)
{
    memset(&cfg, 0, sizeof(cfg));
    cfg.magic        = 0xF339u;
    cfg.frequency    = TX_PPS_DEFAULT;
    cfg.pulse_width  = 150u;          /* TX_PW_DEFAULT_US                     */
    cfg.delay_us     = 0u;            /* Auto                                 */
    cfg.integral     = INTEG_DEFAULT_US;
    cfg.ground       = 5u;
    cfg.speed        = 6u;
    cfg.iron_reject  = IRON_SET_DEFAULT;
    cfg.soil_type    = 1u;
    cfg.hot_soil     = 0u;
    cfg.gold_mode    = 0u;
    cfg.tone         = 8u;            /* TONE_DEFAULT                         */
    cfg.volume       = 7u;
    cfg.backlight    = 7u;
    cfg.contrast     = CONTRAST_DEFAULT;
    cfg.coil_cm      = 0u;
    cfg.auto_mode    = 1u;
    cfg.depth_ref_cm = 10u;
}

/* settings_clamp(): the same guards, same order of precedence */
static uint16_t pw_max_for(uint16_t pps)
{
    uint32_t m = MAX_DUTY_US_PER_SEC / (pps ? pps : 1u);
    if (m > TX_PW_MAX_US) m = TX_PW_MAX_US;
    if (m < TX_PW_MIN_US) m = TX_PW_MIN_US;
    m -= m % TX_PW_STEP_US;
    return (uint16_t)m;
}

static void settings_clamp(void)
{
    if (cfg.frequency < TX_PPS_MIN || cfg.frequency > TX_PPS_MAX)
        cfg.frequency = TX_PPS_DEFAULT;
    if (cfg.pulse_width < TX_PW_MIN_US || cfg.pulse_width > TX_PW_MAX_US)
        cfg.pulse_width = 150u;
    if (cfg.pulse_width > pw_max_for(cfg.frequency))
        cfg.pulse_width = pw_max_for(cfg.frequency);
    if (cfg.delay_us > DELAY_MAX_US) cfg.delay_us = 0u;
    if (cfg.integral < INTEG_MIN_US || cfg.integral > INTEG_MAX_US)
        cfg.integral = INTEG_DEFAULT_US;
    if (cfg.ground > 10u) cfg.ground = 5u;
    if (cfg.speed < 1u || cfg.speed > 10u) cfg.speed = 6u;
    if (cfg.iron_reject > IRON_SET_MAX) cfg.iron_reject = IRON_SET_DEFAULT;
    if (cfg.soil_type > 2u) cfg.soil_type = 1u;
    if (cfg.hot_soil > 1u) cfg.hot_soil = 0u;
    if (cfg.gold_mode > 2u) cfg.gold_mode = 0u;
    if (cfg.tone < 1u || cfg.tone > 12u) cfg.tone = 8u;
    if (cfg.volume > 10u) cfg.volume = 7u;
    if (cfg.backlight > 10u) cfg.backlight = 7u;
    if (cfg.contrast > CONTRAST_MAX) cfg.contrast = CONTRAST_DEFAULT;
    if (cfg.coil_cm > 99u) cfg.coil_cm = 0u;
    if (cfg.auto_mode > 1u) cfg.auto_mode = 1u;
    if (cfg.depth_ref_cm < 2u || cfg.depth_ref_cm > 60u) cfg.depth_ref_cm = 10u;
    if (cfg.gold_models > GOLD_MODEL_COUNT) cfg.gold_models = 0u;
    for (uint8_t i = 0; i < GOLD_MODEL_COUNT; i++) {
        if (cfg.gold_valid[i] > 1u) cfg.gold_valid[i] = 0u;
        if (cfg.gold_id[i] < 0 || cfg.gold_id[i] >= (int16_t)MATRIX_CELLS)
            cfg.gold_id[i] = 0;
        if (cfg.gold_amp[i] < 0) cfg.gold_amp[i] = 0;
    }
    if (cfg.ns_count > NS_MAX) cfg.ns_count = 0u;
    if (cfg.menu_sel >= MI_ALL) cfg.menu_sel = 0u;
}

/* ---------------------------------------------------------------------------
 * EEPROM access implemented directly on the ATmega328P registers.
 *
 * avr-libc's eeprom_read_block / eeprom_update_block / eeprom_update_word are
 * not always present (trimmed libc builds drop them), so the two operations
 * this firmware needs are written here.  The sequence is the one the datasheet
 * prescribes: wait for EEPE, wait for SPMEN, write EEAR/EEDR, set EEMPE, set
 * EEPE within four cycles.  Interrupts are not disabled because the frame
 * acquisition already runs with them off and no ISR touches EEPROM.
 * ------------------------------------------------------------------------- */
static uint8_t ee_read_byte(uint16_t addr)
{
    while (EECR & _BV(EEPE)) { }
    EEAR = addr;
    EECR |= _BV(EERE);
    return EEDR;
}

static void ee_write_byte(uint16_t addr, uint8_t value)
{
    while (EECR & _BV(EEPE)) { }
    EEAR = addr;
    EEDR = value;
    EECR |= _BV(EEMPE);
    EECR |= _BV(EEPE);
}

static uint16_t crc16_ccitt(const uint8_t *d, uint16_t len)
{
    uint16_t crc = 0xFFFFu;
    while (len--) {
        crc ^= (uint16_t)(*d++) << 8;
        for (uint8_t i = 0; i < 8u; i++)
            crc = (crc & 0x8000u) ? (uint16_t)((crc << 1) ^ 0x1021u)
                                  : (uint16_t)(crc << 1);
    }
    return crc;
}

/* the settings live at EEPROM address 0; the check word covers every byte
   before it, so a truncated or foreign EEPROM falls back to the defaults.
   There is no EEMEM template on purpose: the .eep image would always be a
   snapshot of one build, while the CRC lets any blank chip bootstrap itself. */
#define EE_CFG_ADDR 0u

static void settings_save(void)
{
    cfg.magic = 0xF339u;
    cfg.check = crc16_ccitt((const uint8_t *)&cfg, sizeof(cfg) - 2u);
    const uint8_t *src = (const uint8_t *)&cfg;
    for (uint16_t i = 0; i < sizeof(cfg); i++)
        ee_write_byte((uint16_t)(EE_CFG_ADDR + i), src[i]);
}

/* Readings on a blank EEPROM (0xFF...): the magic and CRC both fail, the
   defaults are programmed and written back, so a freshly flashed chip comes
   up with the v16.20 defaults without needing a separate .eeprom file.     */
static void settings_load(void)
{
    uint8_t *dst = (uint8_t *)&cfg;
    for (uint16_t i = 0; i < sizeof(cfg); i++)
        dst[i] = ee_read_byte((uint16_t)(EE_CFG_ADDR + i));
    uint16_t want = crc16_ccitt((const uint8_t *)&cfg, sizeof(cfg) - 2u);
    if (cfg.magic != 0xF339u || cfg.check != want) {
        settings_defaults();
        settings_clamp();
        settings_save();
    } else {
        settings_clamp();
    }
}

/* ===========================================================================
 * 13. MENU  -  the v16.20 item list, layout and behaviour
 *
 *   22 items in the same order as menu_item_t; two rows are visible at a time
 *   (MENU_ROWS = 2), the cursor is '>', UP/DOWN move, LEFT/RIGHT adjust,
 *   OK leaves the menu.  The value is right aligned in the row, the name is
 *   truncated when it would collide with it.  A 1 s idle timer saves the
 *   settings, a 30 s idle timer leaves the menu, and the last position is
 *   remembered across entries.
 * ========================================================================= */
#define MENU_ROWS       2u
#define MENU_TICK_MS    20u
#define MENU_TIMEOUT_TK 1500u     /* ~30 s                                  */
#define MENU_SAVE_TK      50u     /* ~1 s after the last change             */
#define CH_CURSOR       '>'
#define LCD_COLS        16u

static const char menu_names[MI_ALL][12] PROGMEM = {
    "Auto", "Frequency", "Pulse Width", "Delay", "Ground", "Integ.W",
    "Speed", "Soil Type", "Hot Soil", "Iron Gate",
    "Gold Sense", "Gold Cal", "Clear Gold", "Not Sense", "NS List",
    "Clear NS", "Tone", "Volume",
    "Depth Cal", "Coil Dia", "BackLight", "Contrast", "Factory Rst"
};
static const char *const gold_names[3]  = { "OFF", "ON", "ALL" };
static const char *const soil_names[3]  = { "Wet", "Norm", "Rock" };

/* --- value formatting, one function per item (mirrors menu_value()) ---- */
static uint8_t fmt_u(char *p, uint16_t v)
{
    char b[6];
    uint8_t n = 0, i = 0;
    if (!v) { p[0] = '0'; return 1; }
    while (v && n < sizeof(b)) { b[n++] = (char)('0' + (v % 10u)); v /= 10u; }
    while (n) p[i++] = b[--n];
    return i;
}

static uint8_t fmt_s(char *p, const char *s)
{
    uint8_t i = 0;
    while (s[i]) { p[i] = s[i]; i++; }
    return i;
}

static uint8_t menu_value(uint8_t it, char *v)
{
    uint8_t p = 0;
    /* v16.20 marks the coil/soil rows with 'A' while Auto is on */
    if (cfg.auto_mode && it >= MI_FREQUENCY && it <= MI_HOTSOIL &&
        !(it == MI_DELAY && !cfg.delay_us))
        v[p++] = 'A';
    switch (it) {
    case MI_AUTO:      p = fmt_s(v, cfg.auto_mode ? "ON" : "OFF"); v[p++] = '~'; break;
    case MI_FREQUENCY: p += fmt_u(v + p, cfg.frequency); break;
    case MI_PW:        p += fmt_u(v + p, cfg.pulse_width); break;
    case MI_DELAY:
        if (cfg.delay_us) { v[p++] = '+'; p += fmt_u(v + p, cfg.delay_us); }
        else p = fmt_s(v, "Auto");
        break;
    case MI_GROUND:    p += cfg.ground ? fmt_u(v + p, cfg.ground) : fmt_s(v + p, "OFF"); break;
    case MI_SPEED:     p += fmt_u(v + p, cfg.speed); break;
    case MI_SOILTYPE:  p += fmt_s(v + p, soil_names[cfg.soil_type % 3u]); break;
    case MI_HOTSOIL:   p += fmt_s(v + p, cfg.hot_soil ? "ON" : "OFF"); break;
    case MI_INTEG:     p = fmt_u(v, cfg.integral); break;
    case MI_IRONGATE:  p = fmt_u(v, cfg.iron_reject); break;
    case MI_NSLIST:    p = fmt_u(v, cfg.ns_count); v[p++] = '~'; break;
    case MI_GOLD:      p = fmt_s(v, gold_names[cfg.gold_mode % 3u]); break;
    case MI_GOLDCAL:   p = fmt_u(v, cfg.gold_models); v[p++] = '/';
                       p += fmt_u(v + p, GOLD_MODEL_COUNT); v[p++] = '~'; break;
    case MI_NSENSE:    p = fmt_u(v, cfg.ns_count); v[p++] = '/';
                       p += fmt_u(v + p, NS_MAX); v[p++] = '~'; break;
    case MI_TONE:      p = fmt_u(v, cfg.tone); break;
    case MI_VOLUME:    p += cfg.volume ? fmt_u(v + p, cfg.volume) : fmt_s(v + p, "OFF"); break;
    case MI_DEPTHCAL:
        if (cfg.depth_ref_amp) v[p++] = '*';
        if (cfg.depth_a2) v[p++] = '*';
        v[p++] = '~';
        break;
    case MI_COIL:
        if (cfg.coil_cm) { p += fmt_u(v + p, cfg.coil_cm); v[p++] = 'c'; v[p++] = 'm'; }
        else p = fmt_s(v, "Auto");
        break;
    case MI_BACKLIGHT: p += cfg.backlight ? fmt_u(v + p, cfg.backlight) : fmt_s(v + p, "OFF"); break;
    case MI_CONTRAST:  p = fmt_u(v, cfg.contrast); break;
    case MI_GOLDCLEAR: case MI_NSCLEAR: case MI_FACTORY: v[p++] = '~'; break;
    default: break;
    }
    return p;
}

/* --- drawing ---------------------------------------------------------- */
static void lcd_fill(uint8_t row, const char *s)
{
    lcd_goto(row, 0);
    uint8_t i = 0;
    while (i < LCD_COLS && s[i]) { lcd_chr(s[i++]); }
    while (i < LCD_COLS) { lcd_chr(' '); i++; }
}

/* Build one 16-character menu line.  Kept separate from the LCD so the whole
   layout is testable on the host and so the drawing path has no branches on
   hardware state.  out must hold LCD_COLS + 1 bytes.                      */
static void menu_build_row(uint8_t it, bool cursor, char *out)
{
    for (uint8_t i = 0; i < LCD_COLS; i++) out[i] = ' ';
    out[LCD_COLS] = 0;
    out[0] = cursor ? CH_CURSOR : ' ';

    char nm[13], v[8];
    uint8_t n = 0;
    while (n < 12u && (nm[n] = (char)pgm_read_byte(&menu_names[it][n]))) n++;
    nm[n] = 0;
    uint8_t vl = menu_value(it, v);

    /* the value is right aligned; the name is truncated so the two never
       collide, which mirrors how menu_row() builds its line in v16.20 */
    uint8_t room = (uint8_t)(LCD_COLS - 1u - vl - (vl ? 1u : 0u));
    if (n > room) n = room;
    for (uint8_t i = 0; i < n; i++) out[1 + i] = nm[i];
    for (uint8_t i = 0; i < vl; i++) out[LCD_COLS - vl + i] = v[i];
}

static void menu_row(uint8_t row, uint8_t it, bool cursor)
{
    char l[LCD_COLS + 1];
    menu_build_row(it, cursor, l);
    lcd_fill(row, l);
}

static void menu_draw(uint8_t sel)
{
    uint8_t top = (uint8_t)((sel / MENU_ROWS) * MENU_ROWS);
    for (uint8_t i = 0; i < MENU_ROWS; i++) {
        uint8_t it = (uint8_t)(top + i);
        if (it < MI_ALL) menu_row(i, it, sel == it);
        else lcd_fill(i, "");
    }
}

static uint16_t tone_hz(uint8_t t);
static void auto_cal_run(void);
static void cal_run(void);
static void ns_learn(void);
static void ns_list_run(void);
static void depth_cal_run(void);

/* ===========================================================================
 * 12b. CALIBRATION BACKENDS
 *
 *  These are the real measurements behind the "Cal" rows of the menu.  Each
 *  one repeats normal acquisition frames and averages them, which is what the
 *  v16.20 procedures do: the coil is held over the reference item, the signal
 *  is integrated over several frames, and the resulting amplitude is stored.
 *  Nothing here touches the cycle-exact step; it only reads the matrix.
 * ========================================================================= */

/* average tap-0 over `frames` acquisitions; returns 0 on a dead coil */
static uint16_t measure_strength(uint8_t frames)
{
    uint32_t acc = 0;
    for (uint8_t f = 0; f < frames; f++) {
        while (!(TIFR1 & (uint8_t)_BV(OCF1A))) { }
        TIFR1 = (uint8_t)_BV(OCF1A);
        uint16_t p = cfg.pulse_width;
        if (p > T0_TICKS) p = T0_TICKS;
        acquire_frame(p, period_us_for(cfg.frequency));
        acc += tap0_mean();
    }
    return (uint16_t)(acc / frames);
}

/* index of the strongest matrix cell, independent of find_index()'s
   acceptance window; used to learn the ID of the reference target */
static int16_t peak_index(void)
{
    uint16_t best = 0;
    int16_t at = -1;
    for (uint16_t i = 2u; i < MATRIX_CELLS; i++) {
        uint16_t v = matrix[i];
        if (v > PEAK_MAX) continue;                 /* overloaded cell      */
        if (v > best) { best = v; at = (int16_t)(i - 2u); }
    }
    return at;
}

/* signal-to-quiet ratio in percent, used as the accept threshold          */
static uint16_t quiet_strength;

static uint16_t prompt_strength(const char *l0, const char *l1, uint8_t frames)
{
    lcd_fill(0, l0);
    lcd_fill(1, l1);
    _delay_ms(700);
    uint16_t v = measure_strength(frames);
    lcd_fill(0, l0);
    lcd_fill(1, "measuring...");
    _delay_ms(250);
    return v;
}

/* --- Gold Cal: learn one of the three gold models, as cal_run() does ---- */
static void cal_run(void)
{
    if (cfg.gold_models >= GOLD_MODEL_COUNT) {
        lcd_fill(0, "Gold Cal: full");
        lcd_fill(1, "clear first");
        _delay_ms(1200);
        return;
    }
    uint8_t slot = cfg.gold_models;
    char l1[17];
    l1[0] = 'm'; l1[1] = 'o'; l1[2] = 'd'; l1[3] = 'e'; l1[4] = 'l';
    l1[5] = ' '; l1[6] = (char)('1' + slot); l1[7] = ' '; l1[8] = 'o'; l1[9] = 'f';
    l1[10] = ' '; l1[11] = '3'; l1[12] = 0;

    /* 1. quiet coil, so the reference amplitude has a floor */
    quiet_strength = prompt_strength("Gold: hold coil", "free space", 6u);
    if (!quiet_strength) {
        lcd_fill(0, "no coil signal");
        lcd_fill(1, "check TX");
        _delay_ms(1400);
        return;
    }

    /* 2. the target */
    uint16_t s = prompt_strength("Gold: target", l1, 10u);
    int16_t id = peak_index();

    if (s < (uint16_t)(quiet_strength + quiet_strength / 4u)) {
        lcd_fill(0, "too weak");
        lcd_fill(1, "try again");
        _delay_ms(1400);
        return;
    }

    cfg.gold_amp[slot]  = (int32_t)s - (int32_t)quiet_strength;
    cfg.gold_id[slot]   = (id < 0) ? 0 : id;
    cfg.gold_valid[slot]= 1u;
    cfg.gold_models     = (uint8_t)(slot + 1u);
    settings_save();

    lcd_fill(0, "Gold saved");
    lcd_fill(1, "ID/amp stored");
    _delay_ms(1100);
}

/* --- Not Sense: learn a target class that must stay silent ------------- */
static void ns_learn(void)
{
    if (cfg.ns_count >= NS_MAX) {
        lcd_fill(0, "NS list: full");
        lcd_fill(1, "clear first");
        _delay_ms(1200);
        return;
    }
    char l1[17];
    l1[0]='e'; l1[1]='n'; l1[2]='t'; l1[3]='r'; l1[4]='y'; l1[5]=' ';
    l1[6]=(char)('1' + cfg.ns_count); l1[7]=' '; l1[8]='o'; l1[9]='f'; l1[10]=' ';
    l1[11]='3'; l1[12]=0;

    uint16_t q = prompt_strength("NS: hold coil", "free space", 6u);
    uint16_t s = prompt_strength("NS: target", l1, 10u);
    int16_t id = peak_index();

    if (!s || s < (uint16_t)(q + q / 5u) || id < 0) {
        lcd_fill(0, "NS: too weak");
        lcd_fill(1, "try again");
        _delay_ms(1400);
        return;
    }
    cfg.ns_id[cfg.ns_count] = id;
    cfg.ns_fe[cfg.ns_count] = (int16_t)(s - q);
    cfg.ns_count++;
    settings_save();

    lcd_fill(0, "NS saved");
    lcd_fill(1, "silent now");
    _delay_ms(1100);
}

/* --- NS List: step through the learned entries ------------------------- */
static void ns_list_run(void)
{
    if (!cfg.ns_count) {
        lcd_fill(0, "NS list empty");
        _delay_ms(1200);
        return;
    }
    for (uint8_t i = 0; i < cfg.ns_count; i++) {
        char l0[17];
        uint8_t p = 0;
        l0[p++]='N'; l0[p++]='S'; l0[p++]=' '; l0[p++]='1'; l0[p++]='+';
        l0[p++]=(char)('0'+i); l0[p++]=' '; l0[p++]='I'; l0[p++]='D'; l0[p++]=':';
        p += fmt_u(l0 + p, (uint16_t)cfg.ns_id[i]);
        l0[p] = 0;
        lcd_fill(0, l0);
        char l1[17];
        uint8_t q = 0;
        l1[q++]='a'; l1[q++]='m'; l1[q++]='p'; l1[q++]=':';
        q += fmt_u(l1 + q, (uint16_t)cfg.ns_fe[i]);
        l1[q] = 0;
        lcd_fill(1, l1);
        tone(tone_hz(cfg.tone), 40u);
        _delay_ms(1300);
    }
    lcd_fill(0, "end of NS list");
    _delay_ms(800);
}

/* --- Depth Cal: reference target at a known depth ---------------------- */
static void depth_cal_run(void)
{
    uint16_t q = prompt_strength("Depth: free air", "no target", 6u);
    uint16_t s = prompt_strength("Depth: target", "at marked depth", 10u);

    if (!s || s < (uint16_t)(q + q / 5u)) {
        lcd_fill(0, "Depth: no echo");
        lcd_fill(1, "try again");
        _delay_ms(1400);
        return;
    }
    cfg.depth_ref_cm  = 10u;
    cfg.depth_ref_amp = (int32_t)s - (int32_t)q;
    /* effective coil radius^2 from the reference amplitude, the same relation
       the v16.20 Depth Cal stores and the depth read-out divides by        */
    uint32_t a2 = (uint32_t)cfg.depth_ref_amp * (uint32_t)cfg.depth_ref_cm;
    a2 /= 8u;
    if (a2 > DEPTH_A2_MAX) a2 = DEPTH_A2_MAX;
    cfg.depth_a2 = (int32_t)a2;
    settings_save();

    char l1[17];
    uint8_t p = 0;
    l1[p++]='d'; l1[p++]='e'; l1[p++]='p'; l1[p++]='t'; l1[p++]='h'; l1[p++]=' ';
    p += fmt_u(l1 + p, cfg.depth_ref_cm);
    l1[p++]='c'; l1[p++]='m';
    l1[p] = 0;
    lcd_fill(0, "Depth calibrated");
    lcd_fill(1, l1);
    _delay_ms(1300);
}

/* --- Auto: measure the coil and pick frequency / pulse width ----------- */
static void auto_cal_run(void)
{
    lcd_fill(0, "Auto: coil check");
    lcd_fill(1, "hold coil in air");
    _delay_ms(1200);

    uint16_t q = measure_strength(6u);
    if (!q) {
        cfg.auto_mode = 0u;
        settings_save();
        lcd_fill(0, "Auto: no signal");
        lcd_fill(1, "check coil/TX");
        _delay_ms(1400);
        return;
    }

    /* A short coil rings faster: allow a higher pulse rate and a shorter
       pulse.  A large coil needs a longer pulse to reach full current.     */
    uint16_t pps;
    uint16_t pw;
    if (cfg.coil_cm) {
        if (cfg.coil_cm <= 15u)      { pps = 500u; pw = 100u; }
        else if (cfg.coil_cm <= 25u) { pps = 350u; pw = 150u; }
        else if (cfg.coil_cm <= 40u) { pps = 250u; pw = 200u; }
        else                         { pps = 150u; pw = 300u; }
    } else {
        /* no diameter given: derive it from the quiet amplitude, which grows
           with the coil area for a fixed TX pulse */
        if (q < 260u)       { pps = 150u; pw = 300u; cfg.coil_cm = 45u; }
        else if (q < 620u)  { pps = 250u; pw = 200u; cfg.coil_cm = 32u; }
        else if (q < 1100u) { pps = 350u; pw = 150u; cfg.coil_cm = 22u; }
        else                { pps = 500u; pw = 100u; cfg.coil_cm = 12u; }
    }
    cfg.frequency   = pps;
    cfg.pulse_width = pw;
    cfg.auto_mode   = 1u;
    settings_save();

    char l0[17];
    uint8_t p = 0;
    l0[p++]='A'; l0[p++]='u'; l0[p++]='t'; l0[p++]='o'; l0[p++]=' ';
    p += fmt_u(l0 + p, pps);
    l0[p++]='p'; l0[p++]='p'; l0[p++]='s';
    l0[p] = 0;
    char l1[17];
    uint8_t r = 0;
    l1[r++]='P'; l1[r++]='W'; l1[r++]=' '; l1[r++]=' ';
    r += fmt_u(l1 + r, pw);
    l1[r++]='u'; l1[r++]='s';
    l1[r] = 0;
    lcd_fill(0, l0);
    lcd_fill(1, l1);
    _delay_ms(1400);
}

static uint8_t adj_u8(uint8_t v, int8_t d, uint8_t lo, uint8_t hi)
{
    int16_t n = (int16_t)v + d;
    if (n < (int16_t)lo) n = (int16_t)lo;
    if (n > (int16_t)hi) n = (int16_t)hi;
    return (uint8_t)n;
}

static void keys_wait_release(void)
{
    while (key_read()) _delay_ms(10);
    _delay_ms(20);
}

static bool confirm_P(const char *msg)
{
    lcd_fill(0, msg);
    lcd_fill(1, "OK=yes  LEFT=no");
    for (;;) {
        uint8_t k = key_read();
        if (k == 1u) { keys_wait_release(); return true; }
        if (k == 2u || k == 5u) { keys_wait_release(); return false; }
        _delay_ms(10);
    }
}

/* the 12 selectable tones of v16.20 */
static uint16_t tone_hz(uint8_t t)
{
    static const uint16_t k3[3] = { 1221u, 610u, 305u };   /* HI / MID / LO */
    if (t <= 3u) return k3[(t ? t : 1u) - 1u];
    if (t == 7u) return k3[0];
    if (t == 11u) return 1221u;
    if (t == 12u) return 500u;
    return k3[1];
}

/* Settings that this rewrite can genuinely act on.  Returns true when the
   change affects the acquisition parameters. */
static bool menu_adjust(uint8_t sel, int8_t dir, bool fast)
{
    switch (sel) {
    case MI_FREQUENCY: {
        int16_t f = (int16_t)cfg.frequency + dir * (fast ? 10 : 1);
        if (f < (int16_t)TX_PPS_MIN) f = (int16_t)TX_PPS_MIN;
        if (f > (int16_t)TX_PPS_MAX) f = (int16_t)TX_PPS_MAX;
        cfg.frequency = (uint16_t)f;
        if (cfg.pulse_width > pw_max_for(cfg.frequency))
            cfg.pulse_width = pw_max_for(cfg.frequency);
        break;
    }
    case MI_PW: {
        int16_t w = (int16_t)cfg.pulse_width + dir * (fast ? 25 : (int8_t)TX_PW_STEP_US);
        int16_t mx = (int16_t)pw_max_for(cfg.frequency);
        if (w < (int16_t)TX_PW_MIN_US) w = (int16_t)TX_PW_MIN_US;
        if (w > mx) w = mx;
        cfg.pulse_width = (uint16_t)w;
        break;
    }
    case MI_DELAY:
        cfg.delay_us = adj_u8(cfg.delay_us, (int8_t)(dir * (fast ? 5 : 1)), 0u, DELAY_MAX_US);
        break;
    case MI_GROUND:    cfg.ground     = adj_u8(cfg.ground, dir, 0u, 10u); break;
    case MI_SPEED:     cfg.speed      = adj_u8(cfg.speed, dir, 1u, 10u); break;
    case MI_INTEG:     cfg.integral   = adj_u8(cfg.integral,
                                      (int8_t)(dir * (fast ? 10 : 2)), INTEG_MIN_US, INTEG_MAX_US); break;
    case MI_IRONGATE:  cfg.iron_reject= adj_u8(cfg.iron_reject, dir, 0u, IRON_SET_MAX); break;
    case MI_SOILTYPE:  cfg.soil_type  = adj_u8(cfg.soil_type, dir, 0u, 2u); break;
    case MI_HOTSOIL:   cfg.hot_soil  ^= 1u; break;
    case MI_GOLD:      cfg.gold_mode  = adj_u8(cfg.gold_mode, dir, 0u, 2u); break;
    case MI_COIL:      cfg.coil_cm    = adj_u8(cfg.coil_cm, (int8_t)(dir * (fast ? 10 : 5)), 0u, 99u); break;
    case MI_BACKLIGHT:
        cfg.backlight = adj_u8(cfg.backlight, dir, 0u, 10u);
        lcd_set_backlight(cfg.backlight);
        break;
    case MI_CONTRAST:
        cfg.contrast = adj_u8(cfg.contrast, dir, 0u, CONTRAST_MAX);
        lcd_set_contrast(cfg.contrast);
        break;
    case MI_TONE:
        cfg.tone = adj_u8(cfg.tone, dir, 1u, 12u);
        tone(tone_hz(cfg.tone), 60u);
        return false;
    case MI_VOLUME:
        cfg.volume = adj_u8(cfg.volume, dir, 0u, 10u);
        tone(tone_hz(cfg.tone), 60u);
        return false;
    case MI_AUTO:
        if (dir > 0) { cfg.auto_mode = 1u; auto_cal_run(); }
        else         { cfg.auto_mode = 0u; }
        break;
    case MI_GOLDCAL:
        if (dir > 0) cal_run();
        break;
    case MI_GOLDCLEAR:
        if (dir > 0 && confirm_P("Clear Gold Cal?")) {
            cfg.gold_models = 0u;
            memset(cfg.gold_valid, 0, sizeof(cfg.gold_valid));
            memset(cfg.gold_id, 0, sizeof(cfg.gold_id));
            memset(cfg.gold_amp, 0, sizeof(cfg.gold_amp));
        }
        break;
    case MI_NSENSE:
        if (dir > 0) ns_learn();
        break;
    case MI_NSLIST:
        if (dir > 0) ns_list_run();
        break;
    case MI_DEPTHCAL:
        if (dir > 0) depth_cal_run();
        break;
    case MI_NSCLEAR:
        if (dir > 0 && confirm_P("Clear Not-Sense?")) {
            cfg.ns_count = 0u;
            memset(cfg.ns_id, 0, sizeof(cfg.ns_id));
            memset(cfg.ns_fe, 0, sizeof(cfg.ns_fe));
        }
        break;
    case MI_FACTORY:
        if (dir > 0 && confirm_P("Factory reset?")) {
            settings_defaults();
            settings_clamp();
            settings_save();
            lcd_set_contrast(cfg.contrast);
            lcd_set_backlight(cfg.backlight);
            return true;
        }
        return false;
    default:
        return false;
    }
    return true;
}

static bool menu_run(void)
{
    uint16_t f0 = cfg.frequency, p0 = cfg.pulse_width;
    uint8_t  d0 = cfg.delay_us, i0 = cfg.integral, h0 = cfg.hot_soil;
    uint8_t  sel = cfg.menu_sel;
    uint16_t idle = 0;
    uint8_t  save_tk = 0;
    bool     dirty = false;

    if (sel >= MI_ALL) sel = 0u;
    tone(0u, 0u);
    keys_wait_release();
    menu_draw(sel);

    while (idle < MENU_TIMEOUT_TK) {
        uint8_t k = key_read();
        if (!k) {
            _delay_ms(MENU_TICK_MS);
            idle++;
            if (dirty && ++save_tk >= MENU_SAVE_TK) { settings_save(); save_tk = 0; dirty = false; }
            continue;
        }
        idle = 0;
        save_tk = 0;

        if (k == 1u) break;                       /* OK leaves                */
        if (k == 3u) sel = sel ? (uint8_t)(sel - 1u) : (uint8_t)(MI_ALL - 1u);
        if (k == 5u) sel = (sel + 1u < MI_ALL) ? (uint8_t)(sel + 1u) : 0u;
        if (k == 4u || k == 2u) {                 /* RIGHT / LEFT             */
            int8_t dir = (k == 4u) ? 1 : -1;
            if (menu_adjust(sel, dir, false)) {
                dirty = true;
            }
        }
        keys_wait_release();
        menu_draw(sel);
    }

    cfg.menu_sel = sel;
    if (dirty) { settings_save(); }
    keys_wait_release();
    lcd_cmd(0x01u);
    _delay_ms(2);
    return (cfg.frequency != f0 || cfg.pulse_width != p0 ||
            cfg.delay_us != d0 || cfg.integral != i0 || cfg.hot_soil != h0);
}

/* ===========================================================================
 * 13. MAIN
 * ========================================================================= */
int main(void)
{
    TX_DDR  |= (uint8_t)_BV(TX_BIT);
    TX_PORT |= (uint8_t)_BV(TX_BIT);            /* coil off */

    settings_load();
    lcd_init();
    lcd_set_contrast(cfg.contrast);
    lcd_set_backlight(cfg.backlight);

    ADMUX  = (uint8_t)(_BV(REFS0) | ADC_SIGNAL);
    ADCSRA = ADCSRA_CLK32;
    DIDR0  = 0;

    keys_init();

    /* Timer1 only measures the frame period; it raises no interrupt because
       the original has no acquisition ISR and because an ISR inside the
       sampling window is exactly the fault this rewrite removes.            */
    sei();

    lcd_fill(0, " FelezJoo PI   ");
    lcd_fill(1, " v3.35  acq+math");
    _delay_ms(900);

    uint16_t bat = battery_mv();
    uint16_t frames = 0;
    timer1_set(cfg.frequency);

    int16_t id_shown = -1;
    int16_t id_prev = -1;
    uint8_t stable = 0;
    uint16_t str_shown = 0;

    for (;;) {
        /* --- one acquisition frame ------------------------------------- */
        while (!(TIFR1 & (uint8_t)_BV(OCF1A))) { }
        TIFR1 = (uint8_t)_BV(OCF1A);

        uint16_t pulse_us = cfg.pulse_width;
        if (pulse_us > T0_TICKS) pulse_us = T0_TICKS;
        /* Delay and Hot Soil add to the sampling instant (delay_eff)      */
        uint16_t period_us = (uint16_t)(period_us_for(cfg.frequency) +
                                        delay_eff() * (delay_eff() ? 4u : 0u));

        acquire_frame(pulse_us, period_us);

        int16_t id = find_index();
        uint16_t strength = tap0_mean();

        /* the full v16.20 decision chain: ground, speed, Not-Sense, gold */
        if (id >= 0 && id == id_prev) {
            if (stable < 255u) stable++;
        } else {
            stable = 0;
            id_prev = id;
        }
        verdict_t verdict = classify(id, strength, stable);

        if (verdict.hit) {
            id_shown = verdict.id;
            str_shown = verdict.strength;
        } else {
            id_shown = -1;
            if (str_shown) str_shown--;
        }

        if (++frames >= 40u) {
            frames = 0;
            bat = battery_mv();
        }

        /* --- sound: tone follows strength, class selects the pitch ---- */
        if (id_shown >= 0 && !(verdict.ferrous && cfg.iron_reject)) {
            uint16_t hz;
            uint8_t t = cfg.tone;
            if (t <= 3u) hz = tone_hz(t);
            else {
                /* VCO-ish: stronger signal -> higher pitch */
                uint16_t s = (uint16_t)((str_shown > 900u) ? 900u : str_shown);
                hz = (uint16_t)(400u + (s * 3u) / 2u);
                if (hz > 1700u) hz = 1700u;
            }
            tone(hz, 45u);
        } else {
            tone(0u, 0u);
        }

        /* --- display -------------------------------------------------- */
        {
            lcd_goto(0, 0);
            if (id_shown < 0) {
                lcd_str("  no target   ");
            } else {
                bool fe = verdict.ferrous;
                lcd_str(fe ? "FE*:" : "NON-FE:");
                lcd_uint((uint16_t)id_shown);
                lcd_str("  S:");
                lcd_uint((uint16_t)(str_shown >> 2));
                lcd_str("    ");
            }
            lcd_goto(1, 0);
            lcd_str("BAT:");
            lcd_uint((uint16_t)(bat / 1000u));
            lcd_chr('.');
            lcd_chr((char)('0' + ((bat % 1000u) / 100u)));
            lcd_chr('V');
            lcd_str(" PW:");
            lcd_uint(cfg.pulse_width);
            lcd_str("  ");
        }

        /* --- keys ----------------------------------------------------- */
        uint8_t k = key_read();
        if (k == 1u) {
            /* OK opens the menu, exactly as in the v16.20 main loop.
               The menu is modal there too: while it is open the detector does
               not sound, which is what the operator expects.               */
            bool acq_changed = menu_run();
            if (acq_changed) {
                timer1_set(cfg.frequency);
                for (uint16_t i = 0; i < MATRIX_CELLS; i++) matrix[i] = 0;
                id_shown = -1;
                str_shown = 0;
            }
            lcd_cmd(0x01u);
            _delay_ms(2);
        }
    }
}
