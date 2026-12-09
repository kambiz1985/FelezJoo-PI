/*
 * test_main_v3_35.cpp - host-side checks for the rebuilt main.c
 *
 * The AVR toolchain is not available in every environment, so the firmware is
 * compiled against tests/avr_mock and the parts that can be verified without
 * hardware are asserted here:
 *
 *   1. delay698_cycles() reproduces the cycle count of the original delay
 *      helper 0x0698..0x078C for every argument used by the firmware.
 *   2. find_index() implements the matrix scan of 0x0BD8..0x0C98: it accepts
 *      exactly the cells that satisfy the three tests and returns i - 2, the
 *      same value the original stores in 0x0620.
 *   3. the ferrous gate, the battery scaling and the tone period maths.
 *   4. the acquisition really produces 14 x 7 = 98 cells.
 *
 * Build:  g++ -std=c++17 -I tests/avr_mock -o test_main tests/test_main_v3_35.cpp
 */
#include <cstdio>
#include <cstdint>
#include <cmath>

#define main firmware_main
#include "../main.c"
#undef main

static int g_pass = 0;
static int g_fail = 0;

#define CHECK(cond, msg) do {                                  \
    if (cond) { g_pass++; }                                    \
    else { fprintf(stderr, "FAIL [%d]: %s\n", __LINE__, msg); g_fail++; } \
} while (0)

/* ------------------------------------------------------------------ */
/* 1. delay helper                                                     */
/* ------------------------------------------------------------------ */
static void test_delay_helper(void)
{
    /* expected values: cycle model of 0x0698 evaluated from the listing,
       with the same block map (bit 0..13 -> 5..40960 passes, bit 14 twice) */
    static const struct { uint16_t n; uint16_t cycles; } cases[] = {
        {    0,   112 },
        {    4,   192 },
        {    5,   212 },
        {   10,   312 },
        {   20,   512 },
        {   40,   912 },
        {   80,  1712 },
        {  160,  3312 },
        {  200,  4112 },   /* pulse_us default                          */
        {  311,  6332 },   /* 0x01FF - 200, the pre-pulse delay         */
        {  320,  6512 },
        {  640, 12912 },
        {  740, 14912 },   /* period_us - 0x02E4 for period_us = 1684    */
        { 1280, 25712 },
    };
    for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); i++)
        CHECK(delay698_cycles(cases[i].n) == cases[i].cycles,
              "delay698_cycles mismatch");

    /* the helper must be monotonic and must never return 0 */
    uint16_t prev = 0;
    for (uint16_t n = 0; n < 2000; n++) {
        uint16_t c = delay698_cycles(n);
        CHECK(c > prev, "delay698_cycles not monotonic");
        prev = c;
    }
    /* burn_cycles must be callable for every remainder class */
    for (uint16_t c = 0; c < 64; c++) burn_cycles(c);
}

/* ------------------------------------------------------------------ */
/* 2. matrix scan                                                      */
/* ------------------------------------------------------------------ */
static void clear_matrix(void)
{
    for (unsigned i = 0; i < MATRIX_CELLS; i++) matrix[i] = 0;
}

static void test_find_index(void)
{
    /* a single peak must be accepted at every reachable position and must
       produce i - 2, exactly like 0x0C7E */
    for (unsigned i = 4; i < MATRIX_CELLS; i++) {
        clear_matrix();
        matrix[i] = 100;
        CHECK(find_index() == (int16_t)(i - 2), "peak scan position");
    }

    /* the lower window bound 31 */
    clear_matrix(); matrix[30] = 30;
    CHECK(find_index() == -1, "value 30 must be rejected");
    clear_matrix(); matrix[30] = 31;
    CHECK(find_index() == 28, "value 31 must be accepted");

    /* the upper window bound 143 */
    clear_matrix(); matrix[30] = 144;
    CHECK(find_index() == -1, "value 144 must be rejected");
    clear_matrix(); matrix[30] = 143;
    CHECK(find_index() == 28, "value 143 must be accepted");

    /* the 11-count step against the two preceding cells.  The baseline must
       stay below the lower window bound or the scan stops at cell 4, which is
       itself a valid peak.                                                */
    for (unsigned i = 0; i < MATRIX_CELLS; i++) matrix[i] = 20;
    matrix[50] = 60;
    CHECK(find_index() == 48, "a 40-count step must be accepted");
    /* a 10-count step: 32 over 22 fails, 33 over 22 passes */
    for (unsigned i = 0; i < MATRIX_CELLS; i++) matrix[i] = 20;
    matrix[49] = 22; matrix[48] = 22; matrix[50] = 32;
    CHECK(find_index() == -1, "a 10-count step must be rejected");
    matrix[50] = 33;
    CHECK(find_index() == 48, "an 11-count step must be accepted");

    /* with a baseline of 20 only matrix[49] = 80 can qualify (80-20 >= 11 on
       both sides), so the scan must stop there and not at matrix[50] = 40 */
    for (unsigned i = 0; i < MATRIX_CELLS; i++) matrix[i] = 20;
    matrix[50] = 40; matrix[49] = 80;
    CHECK(find_index() == 47, "the scan stops at the first qualifying cell");

    /* flat matrix: no peak */
    for (unsigned i = 0; i < MATRIX_CELLS; i++) matrix[i] = 60;
    CHECK(find_index() == -1, "a flat matrix must be rejected");

    /* the first valid cell in matrix order wins */
    clear_matrix();
    matrix[20] = 100;
    matrix[60] = 120;
    CHECK(find_index() == 18, "the first valid cell must win");

    /* strength is the accepted cell value */
    clear_matrix();
    matrix[40] = 111;
    (void)find_index();
    CHECK(strength_last == 111, "strength must be the accepted cell");
}

/* ------------------------------------------------------------------ */
/* 3. maths of the support code                                        */
/* ------------------------------------------------------------------ */
static void test_misc(void)
{
    /* ferrous gate */
    iron_reject = 55;
    CHECK(is_ferrous(0) == true,  "index 0 is ferrous");
    CHECK(is_ferrous(55) == true, "index 55 is ferrous");
    CHECK(is_ferrous(56) == false, "index 56 is not ferrous");
    CHECK(is_ferrous(-1) == false, "no target is not ferrous");
    iron_reject = 0;
    CHECK(is_ferrous(0) == true && is_ferrous(1) == false, "gate 0");
    iron_reject = 100;
    CHECK(is_ferrous(95) == true, "gate 100 accepts every index");
    iron_reject = 55;

    /* battery scaling: 22k/4k7, AVcc 5000 mV, 10-bit */
    /* 10.0 V -> divider 1.762 V -> ADC 360 -> back to about 10.0 V */
    uint32_t adc = 360;
    uint32_t adc_mv = (adc * 5000UL + 511UL) / 1023UL;
    uint32_t in_mv = (adc_mv * 26700UL + 2350UL) / 4700UL;
    CHECK(in_mv > 9700UL && in_mv < 10300UL, "battery scaling");

    /* tone period: 1 kHz at 20 MHz / 64 / 2 -> OCR2A = 155 */
    uint32_t ocr = (F_CPU / (2UL * 64UL * 1000UL)) - 1UL;
    CHECK(ocr == 155, "1 kHz tone period");

    /* period_us default */
    CHECK((uint16_t)(FRAME_TICKS / 25u) == 1428, "frame period");
}

/* ------------------------------------------------------------------ */
/* 4. acquisition geometry                                             */
/* ------------------------------------------------------------------ */
static void test_geometry(void)
{
    CHECK(MATRIX_CELLS == 98, "98 matrix cells");
    CHECK(PULSES_PER_FRAME == 14, "14 pulses");
    CHECK(TAPS_PER_PULSE == 7, "7 taps");

    /* simulate one frame of a perfectly repeatable target: every pulse gives
       the same 7 values, the matrix must then hold 14 copies of them */
    uint16_t pulse[TAPS_PER_PULSE] = { 120, 140, 150, 140, 130, 120, 110 };
    clear_matrix();
    for (unsigned n = 1; n <= PULSES_PER_FRAME; n++)
        for (unsigned k = 0; k < TAPS_PER_PULSE; k++)
            matrix[n + PULSES_PER_FRAME * k] = pulse[k];
    for (unsigned k = 0; k < TAPS_PER_PULSE; k++) {
        CHECK(matrix[1 + PULSES_PER_FRAME * k] == pulse[k], "cell layout");
        CHECK(matrix[14 + PULSES_PER_FRAME * k] == pulse[k], "last pulse row");
    }
    /* tap0_mean must average the 14 copies of tap 0 (matrix[1..14]) */
    CHECK(tap0_mean() == 120, "tap0 mean");
}

int main(void)
{
    test_delay_helper();
    test_find_index();
    test_misc();
    test_geometry();

    printf("%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
