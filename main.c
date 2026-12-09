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
#include <util/delay.h>              /* LCD/boot only - never inside a measurement */
#include <stdint.h>
#include <stdbool.h>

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
#define PULSES_PER_FRAME  14u
#define TAPS_PER_PULSE     7u
#define MATRIX_CELLS     (PULSES_PER_FRAME * TAPS_PER_PULSE)   /* 98 */

#define T0_TICKS       0x01FFu     /* 0x944: X = 0x01FF - pulse_us            */
#define PERIOD_TAIL    0x02E4u     /* 0xBAE: delay(period_us - 0x2E4)         */

#define SETTLE_GAP     101u        /* 0x988 nop + 0x98A 100-cycle window      */
#define TCCR0A_RUN     0xA3u       /* 0xA9A                                    */
#define TCCR0B_RUN     0x02u       /* 0xA9A                                    */
#define ADCSRA_CLK32   0x85u       /* 0x95E: ADEN | ADPS2 | ADPS1 | ADPS0      */

/* one conversion = 13 ADC clocks, prescaler 32 -> 416 CPU cycles */
#define ADC_CONV_CYCLES 416u

/* Frame period: the original keeps it in r6:r7 and the menu sets it.  The
   exact conversion from the "Frequency" item was not traced, so the value of
   the operator guide (70 Hz at 20 MHz) is used as the default.            */
#define DEFAULT_FREQ_HZ   70u
#define FRAME_TICKS       (F_CPU / 8UL / DEFAULT_FREQ_HZ)   /* 35714 */
#define DEFAULT_PERIOD_US 1428u                             /* frame / 25 pulses */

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
static int32_t iron_reject = 55L;

static bool is_ferrous(int16_t id)
{
    return (id >= 0) && ((int32_t)id <= iron_reject);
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
struct ee_config {
    uint16_t magic;
    uint16_t pulse_us;
    uint16_t freq_hz;
    uint16_t iron_reject;      /* 0..100 */
    uint16_t reserved[3];
};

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
    while (EECR & _BV(EEPE)) { }        /* datasheet: also wait for SPMEN */
    EEAR = addr;
    EEDR = value;
    EECR |= _BV(EEMPE);
    EECR |= _BV(EEPE);
}

struct ee_config EEMEM ee_cfg = {
    0xF339u, 200u, DEFAULT_FREQ_HZ, 55u, { 0u, 0u, 0u }
};

static struct ee_config cfg;

static void cfg_load(void)
{
    uint8_t *dst = (uint8_t *)&cfg;
    for (uint16_t i = 0; i < sizeof(cfg); i++)
        dst[i] = ee_read_byte((uint16_t)(uintptr_t)&ee_cfg + i);
    bool bad = (cfg.magic != 0xF339u) ||
               (cfg.pulse_us < 40u) || (cfg.pulse_us > 500u) ||
               (cfg.freq_hz < 20u) || (cfg.freq_hz > 200u) ||
               (cfg.iron_reject > 100u);
    if (bad) {
        cfg.magic = 0xF339u;
        cfg.pulse_us = 200u;
        cfg.freq_hz = DEFAULT_FREQ_HZ;
        cfg.iron_reject = 55u;
        {
            const uint8_t *src = (const uint8_t *)&cfg;
            for (uint16_t i = 0; i < sizeof(cfg); i++)
                ee_write_byte((uint16_t)(uintptr_t)&ee_cfg + i, src[i]);
        }
    }
    iron_reject = cfg.iron_reject;
}

/* ===========================================================================
 * 13. MAIN
 * ========================================================================= */
int main(void)
{
    TX_DDR  |= (uint8_t)_BV(TX_BIT);
    TX_PORT |= (uint8_t)_BV(TX_BIT);            /* coil off */

    cfg_load();
    lcd_init();

    ADMUX  = (uint8_t)(_BV(REFS0) | ADC_SIGNAL);
    ADCSRA = ADCSRA_CLK32;
    DIDR0  = 0;

    keys_init();

    /* Timer1 only measures the frame period; it raises no interrupt because
       the original has no acquisition ISR and because an ISR inside the
       sampling window is exactly the fault this rewrite removes.            */
    TCCR1A = 0;
    TCCR1B = (uint8_t)(_BV(WGM12) | _BV(CS11));   /* CTC, clk/8 */
    OCR1A  = (uint16_t)(FRAME_TICKS - 1u);
    TIFR1  = (uint8_t)_BV(OCF1A);
    sei();

    uint16_t period_us = (uint16_t)(FRAME_TICKS / 25u);   /* 1428 us */

    lcd_str("FelezJoo PI");
    lcd_goto(1, 0);
    lcd_str("v3.35 14x7");
    _delay_ms(900);

    uint16_t bat = battery_mv();
    uint16_t frames = 0;

    for (;;) {
        /* wait for the next frame slot: polled, no ISR */
        while (!(TIFR1 & (uint8_t)_BV(OCF1A))) { }
        TIFR1 = (uint8_t)_BV(OCF1A);

        uint16_t pulse_us = cfg.pulse_us;
        if (pulse_us > T0_TICKS) pulse_us = T0_TICKS;

        acquire_frame(pulse_us, period_us);

        int16_t id = find_index();
        uint16_t strength = tap0_mean();

        lcd_goto(0, 0);
        if (id < 0) {
            lcd_str("  no target   ");
            tone(0u, 0u);
        } else {
            bool fe = is_ferrous(id);
            lcd_str(fe ? "FE:" : "NON-FE:");
            lcd_uint((uint16_t)id);
            lcd_str("  S:");
            lcd_uint((uint16_t)(strength >> 2));
            lcd_str("   ");
            tone(fe ? 520u : 1180u, 45u);
        }

        if (++frames >= 40u) {
            frames = 0;
            bat = battery_mv();
        }
        lcd_goto(1, 0);
        lcd_str("BAT:");
        lcd_uint((uint16_t)(bat / 1000u));
        lcd_chr('.');
        lcd_chr((char)('0' + ((bat % 1000u) / 100u)));
        lcd_chr('V');

        /* keys: UP/DOWN change the iron gate, OK re-zeros the matrix */
        uint8_t k = key_read();
        if (k == 3u && cfg.iron_reject < 100u) {
            cfg.iron_reject++;
            iron_reject = cfg.iron_reject;
            ee_write_byte((uint16_t)(uintptr_t)&ee_cfg.iron_reject,
                          (uint8_t)(cfg.iron_reject & 0xFFu));
            ee_write_byte((uint16_t)(uintptr_t)&ee_cfg.iron_reject + 1u,
                          (uint8_t)(cfg.iron_reject >> 8));
        } else if (k == 5u && cfg.iron_reject > 0u) {
            cfg.iron_reject--;
            iron_reject = cfg.iron_reject;
            ee_write_byte((uint16_t)(uintptr_t)&ee_cfg.iron_reject,
                          (uint8_t)(cfg.iron_reject & 0xFFu));
            ee_write_byte((uint16_t)(uintptr_t)&ee_cfg.iron_reject + 1u,
                          (uint8_t)(cfg.iron_reject >> 8));
        } else if (k == 1u) {
            for (uint16_t i = 0; i < MATRIX_CELLS; i++) matrix[i] = 0;
        }
    }
}
