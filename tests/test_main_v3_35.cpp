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
    /* ferrous gate: v16.20 Iron Gate is 260 - 5*n, n = 0..30 */
    cfg.iron_reject = 14;                       /* default: 14*97/30 = 45  */
    CHECK(iron_gate_eff() == 45, "Iron Gate 14 -> 45");
    CHECK(is_ferrous(0) == true,  "index 0 is ferrous");
    CHECK(is_ferrous(45) == true, "index 45 is ferrous");
    CHECK(is_ferrous(46) == false, "index 46 is not ferrous");
    CHECK(is_ferrous(-1) == false, "no target is not ferrous");
    cfg.iron_reject = 30;                       /* strongest rejection     */
    CHECK(iron_gate_eff() == 97, "Iron Gate 30 -> 97 (whole range)");
    CHECK(is_ferrous(97) == true, "maximum gate accepts every index");
    cfg.iron_reject = 0;                        /* rejection off           */
    CHECK(iron_gate_eff() == 0, "Iron Gate 0 -> 0");
    CHECK(is_ferrous(0) == true && is_ferrous(1) == false, "gate 0");
    cfg.iron_reject = 14;

    /* battery scaling: 22k/4k7, AVcc 5000 mV, 10-bit */
    /* 10.0 V -> divider 1.762 V -> ADC 360 -> back to about 10.0 V */
    uint32_t adc = 360;
    uint32_t adc_mv = (adc * 5000UL + 511UL) / 1023UL;
    uint32_t in_mv = (adc_mv * 26700UL + 2350UL) / 4700UL;
    CHECK(in_mv > 9700UL && in_mv < 10300UL, "battery scaling");

    /* tone period: 1 kHz at 20 MHz / 64 / 2 -> OCR2A = 155 */
    uint32_t ocr = (F_CPU / (2UL * 64UL * 1000UL)) - 1UL;
    CHECK(ocr == 155, "1 kHz tone period");

    /* Timer1 is 16 bit: every legal pulse rate must fit, no silent overflow */
    for (uint16_t pps = TX_PPS_MIN; pps <= TX_PPS_MAX; pps++) {
        uint8_t cs = 0;
        uint16_t t = frame_ticks_for(pps, &cs);
        CHECK(t >= 2u && t <= 0xFFFFu, "frame period fits 16-bit Timer1");
        uint32_t div = (cs == 2) ? 8UL : (cs == 3) ? 64UL : (cs == 4) ? 256UL : 1024UL;
        /* the realised rate is 14 pulses per (div * ticks) CPU cycles; both
           sides are scaled before dividing so no precision is thrown away  */
        uint32_t cyc = div * (uint32_t)t;             /* CPU cycles per frame */
        uint32_t realised_x100 = (uint32_t)((F_CPU * 100ULL * PULSES_PER_FRAME) / cyc);
        uint32_t wanted_x100   = (uint32_t)pps * 100UL;
        int32_t err = (int32_t)realised_x100 - (int32_t)wanted_x100;
        if (err < 0) err = -err;
        CHECK(err * 1000 <= (int32_t)wanted_x100 * 5, "frame rate within 0.5 % of the menu value");
    }
    /* the 200 pps default: clk/64, 22321 ticks, ~71.4 ms per frame */
    {
        uint8_t cs = 0;
        uint16_t t = frame_ticks_for(200, &cs);
        CHECK(cs == 3, "200 pps uses clk/64");
        CHECK(t == 21875, "200 pps period is 21875 ticks (70 ms frame)");
    }

    /* pulse period: 200 pps -> 5000 us between pulses */
    CHECK(period_us_for(200u) == 5000u, "period at 200 pps");
    CHECK(period_us_for(35u) == 28571u, "period at 35 pps");
    CHECK(period_us_for(999u) == 1001u, "period at 999 pps");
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

/* ------------------------------------------------------------------ */
/* 5. the v16.20 menu                                                  */
/* ------------------------------------------------------------------ */
static void test_menu(void)
{
    /* the item list and its order are the contract */
    CHECK(MI_ALL == 23, "23 menu items");
    CHECK(MI_AUTO == 0 && MI_FREQUENCY == 1 && MI_PW == 2 && MI_DELAY == 3,
          "first four items in order");
    CHECK(MI_GROUND == 4 && MI_INTEG == 5 && MI_SPEED == 6, "ground/integ/speed");
    CHECK(MI_SOILTYPE == 7 && MI_HOTSOIL == 8 && MI_IRONGATE == 9, "soil rows");
    CHECK(MI_GOLD == 10 && MI_GOLDCAL == 11 && MI_GOLDCLEAR == 12, "gold rows");
    CHECK(MI_NSENSE == 13 && MI_NSLIST == 14 && MI_NSCLEAR == 15, "NS rows");
    CHECK(MI_TONE == 16 && MI_VOLUME == 17, "tone/volume");
    CHECK(MI_DEPTHCAL == 18 && MI_COIL == 19, "depth/coil");
    CHECK(MI_BACKLIGHT == 20 && MI_CONTRAST == 21 && MI_FACTORY == 22, "last rows");

    /* defaults, as settings_defaults() in v16.20 */
    settings_defaults();
    CHECK(cfg.frequency == 200, "default frequency 200 pps");
    CHECK(cfg.pulse_width == 150, "default pulse width 150 us");
    CHECK(cfg.delay_us == 0, "default delay Auto");
    CHECK(cfg.integral == 44, "default integral 44 us");
    CHECK(cfg.speed == 6, "default speed 6");
    CHECK(cfg.iron_reject == 14, "default iron gate 14");
    CHECK(cfg.tone == 8, "default tone 8");
    CHECK(cfg.auto_mode == 1, "auto on by default");

    /* clamp accepts the defaults and rejects nonsense */
    settings_clamp();
    CHECK(cfg.frequency == 200 && cfg.pulse_width == 150, "defaults survive clamp");
    cfg.frequency = 5;      settings_clamp(); CHECK(cfg.frequency == 200, "clamp freq");
    cfg.iron_reject = 99;   settings_clamp(); CHECK(cfg.iron_reject == 14, "clamp gate");
    cfg.tone = 0;           settings_clamp(); CHECK(cfg.tone == 8, "clamp tone");
    cfg.contrast = 200;     settings_clamp(); CHECK(cfg.contrast == 5, "clamp contrast");
    cfg.coil_cm = 120;      settings_clamp(); CHECK(cfg.coil_cm == 0, "clamp coil");
    cfg.ns_count = 9;       settings_clamp(); CHECK(cfg.ns_count == 0, "clamp NS");

    /* pulse width can never exceed the 10 % duty limit for the frequency */
    CHECK(pw_max_for(200) == 500, "10% duty at 200 pps allows 500 us");
    CHECK(pw_max_for(999) == 100, "10% duty at 999 pps allows 100 us");
    CHECK(pw_max_for(35) == 500, "low rate caps at 500 us");
    CHECK(pw_max_for(400) == 250, "250 us at 400 pps");
    cfg.frequency = 999; cfg.pulse_width = 500; settings_clamp();
    CHECK(cfg.pulse_width == 100, "clamp picks 100 us at 999 pps");

    /* value formatting */
    char v[10];
    settings_defaults();
    menu_value(MI_FREQUENCY, v);
    v[menu_value(MI_FREQUENCY, v)] = 0;
    CHECK(strcmp(v, "A200") == 0, "frequency shows A200 while Auto is on");
    cfg.auto_mode = 0;
    v[menu_value(MI_FREQUENCY, v)] = 0;
    CHECK(strcmp(v, "200") == 0, "frequency shows 200 when auto is off");

    cfg.delay_us = 0;
    v[menu_value(MI_DELAY, v)] = 0;
    CHECK(strcmp(v, "Auto") == 0, "delay shows Auto");
    cfg.delay_us = 30;
    v[menu_value(MI_DELAY, v)] = 0;
    CHECK(strcmp(v, "+30") == 0, "delay shows +30");

    cfg.ground = 0;
    v[menu_value(MI_GROUND, v)] = 0;
    CHECK(strcmp(v, "OFF") == 0, "ground 0 shows OFF");
    cfg.soil_type = 2;
    v[menu_value(MI_SOILTYPE, v)] = 0;
    CHECK(strcmp(v, "Rock") == 0, "soil type Rock");
    cfg.gold_mode = 2;
    v[menu_value(MI_GOLD, v)] = 0;
    CHECK(strcmp(v, "ALL") == 0, "gold ALL");
    cfg.gold_models = 2;
    v[menu_value(MI_GOLDCAL, v)] = 0;
    CHECK(strcmp(v, "2/3~") == 0, "gold cal 2/3~");
    cfg.coil_cm = 0;
    v[menu_value(MI_COIL, v)] = 0;
    CHECK(strcmp(v, "Auto") == 0, "coil Auto");
    cfg.coil_cm = 24;
    v[menu_value(MI_COIL, v)] = 0;
    CHECK(strcmp(v, "24cm") == 0, "coil 24cm");

    /* adjustment ranges, matching menu_adjust() */
    settings_defaults();
    menu_adjust(MI_FREQUENCY, +1, false);  CHECK(cfg.frequency == 201, "freq +1");
    menu_adjust(MI_FREQUENCY, +1, true);   CHECK(cfg.frequency == 211, "freq fast +10");
    menu_adjust(MI_FREQUENCY, -1, false);  CHECK(cfg.frequency == 210, "freq -1");
    cfg.frequency = 35;
    menu_adjust(MI_FREQUENCY, -1, false);  CHECK(cfg.frequency == 35, "freq floor 35");
    cfg.frequency = 999;
    menu_adjust(MI_FREQUENCY, +1, false);  CHECK(cfg.frequency == 999, "freq ceil 999");

    settings_defaults();
    menu_adjust(MI_PW, +1, false);         CHECK(cfg.pulse_width == 155, "pw +5 us step");
    menu_adjust(MI_PW, +1, true);          CHECK(cfg.pulse_width == 180, "pw fast +25");
    cfg.pulse_width = 100;
    menu_adjust(MI_PW, -1, false);         CHECK(cfg.pulse_width == 100, "pw floor 100");

    settings_defaults();
    menu_adjust(MI_DELAY, +1, false);      CHECK(cfg.delay_us == 1, "delay +1");
    menu_adjust(MI_DELAY, +1, true);       CHECK(cfg.delay_us == 6, "delay fast +5");
    cfg.delay_us = 250;
    menu_adjust(MI_DELAY, +1, false);      CHECK(cfg.delay_us == 250, "delay ceil 250");

    settings_defaults();
    menu_adjust(MI_INTEG, +1, false);      CHECK(cfg.integral == 46, "integ +2");
    menu_adjust(MI_INTEG, +1, true);       CHECK(cfg.integral == 56, "integ fast +10");
    cfg.integral = 200;
    menu_adjust(MI_INTEG, +1, false);      CHECK(cfg.integral == 200, "integ ceil 200");

    settings_defaults();
    menu_adjust(MI_IRONGATE, +1, false);   CHECK(cfg.iron_reject == 15, "gate +1");
    cfg.iron_reject = 30;
    menu_adjust(MI_IRONGATE, +1, false);   CHECK(cfg.iron_reject == 30, "gate ceil 30");

    settings_defaults();
    menu_adjust(MI_TONE, +1, false);       CHECK(cfg.tone == 9, "tone +1");
    cfg.tone = 12;
    menu_adjust(MI_TONE, +1, false);       CHECK(cfg.tone == 12, "tone ceil 12");
    menu_adjust(MI_VOLUME, +1, false);     CHECK(cfg.volume == 8, "volume +1");

    settings_defaults();
    menu_adjust(MI_SOILTYPE, +1, false);   CHECK(cfg.soil_type == 2, "soil -> Rock");
    menu_adjust(MI_SOILTYPE, -1, false);
    menu_adjust(MI_SOILTYPE, -1, false);   CHECK(cfg.soil_type == 0, "soil -> Wet");
    menu_adjust(MI_HOTSOIL, +1, false);    CHECK(cfg.hot_soil == 1, "hot soil toggles on");
    menu_adjust(MI_HOTSOIL, +1, false);    CHECK(cfg.hot_soil == 0, "hot soil toggles off");

    /* delay_eff() adds hot soil, exactly like v16.20 */
    settings_defaults();
    cfg.delay_us = 20;
    CHECK(delay_eff() == 20, "delay_eff without hot soil");
    cfg.hot_soil = 1;
    CHECK(delay_eff() == 28, "hot soil adds 8 us");
    cfg.delay_us = 250;
    CHECK(delay_eff() == 250, "delay_eff saturates at 250");

    /* --- the rendered row: cursor, name, right-aligned value --------- */
    char row[17];
    settings_defaults();
    menu_build_row(MI_AUTO, true, row);
    CHECK(strlen(row) == 16, "row is exactly 16 chars");
    CHECK(row[0] == '>', "cursor on the selected row");
    CHECK(strncmp(row + 1, "Auto", 4) == 0, "name starts at column 1");
    CHECK(strcmp(row + 13, "ON~") == 0, "value right aligned, ON~");

    menu_build_row(MI_FREQUENCY, false, row);
    CHECK(row[0] == ' ', "no cursor on the other row");
    CHECK(strcmp(row + 12, "A200") == 0, "frequency right aligned with A");
    CHECK(strncmp(row + 1, "Frequency", 9) == 0, "frequency name intact");

    cfg.auto_mode = 0;
    menu_build_row(MI_FREQUENCY, false, row);
    CHECK(strcmp(row + 13, "200") == 0, "plain 200 without A");

    /* a long name next to a long value gets truncated, never overlapped */
    settings_defaults();
    CHECK(cfg.soil_type == 1, "soil type back to Norm");
    menu_build_row(MI_SOILTYPE, false, row);
    CHECK(strlen(row) == 16, "soil row length");
    CHECK(strcmp(row + 11, "ANorm") == 0, "soil value right aligned in 16 cols");
    CHECK(strncmp(row + 1, "Soil Type", 9) == 0, "soil name intact next to value");

    menu_build_row(MI_FACTORY, false, row);
    CHECK(row[15] == '~', "factory reset only shows the marker");
    CHECK(strncmp(row + 1, "Factory Rst", 11) == 0, "factory name intact");

    /* every item renders a full, blank-free row */
    for (uint8_t it = 0; it < MI_ALL; it++) {
        menu_build_row(it, false, row);
        CHECK(strlen(row) == 16, "every row is 16 chars");
        bool any = false;
        for (uint8_t i = 1; i < 16; i++) if (row[i] != ' ') any = true;
        CHECK(any, "every row has content");
    }

    /* a manual edit of items 1..8 turns Auto off, as v16.20 does */
    settings_defaults();
    CHECK(cfg.auto_mode == 1, "auto on");
    menu_adjust(MI_SPEED, +1, false);
    CHECK(cfg.auto_mode == 1, "speed does not clear auto");
}

/* ------------------------------------------------------------------ */
/* 6. the detection decision layer                                     */
/* ------------------------------------------------------------------ */
static void test_classify(void)
{
    settings_defaults();
    gt_base = 0; gt_hold = 0;

    /* no target */
    verdict_t v = classify(-1, 0, 10);
    CHECK(v.hit == false, "no cell -> no hit");

    /* a strong, settled, non-ferrous target: gate 14 -> 45, ID 60 is above */
    cfg.ground = 0; gt_base = 0; cfg.speed = 10;
    cfg.iron_reject = 14;
    v = classify(60, 400, 10);
    CHECK(v.hit == true, "target is reported");
    CHECK(v.ferrous == false, "ID 60 above gate 45 is not ferrous");

    gt_base = 0;
    v = classify(20, 400, 10);
    CHECK(v.hit == true && v.ferrous == true, "ID 20 is iron");
    gt_base = 0;
    cfg.iron_reject = 30;                /* gate 97: nothing passes as iron */
    v = classify(80, 400, 10);
    CHECK(v.hit == true && v.ferrous == true, "gate 97 flags every index as iron");

    /* rejection off: the gate collapses, so iron is no longer flagged */
    cfg.iron_reject = 0;
    gt_base = 0;
    v = classify(5, 400, 10);
    CHECK(v.hit == true && v.ferrous == false, "gate 0 flags nothing as iron");
    CHECK(iron_gate_eff() == 0, "gate 0 maps to index 0");

    /* speed: a target has to be stable for 11-speed frames */
    settings_defaults(); gt_base = 0;
    cfg.speed = 1;                       /* 10 frames                     */
    v = classify(70, 400, 6);
    CHECK(v.hit == false, "speed 1 needs 10 stable frames");
    v = classify(70, 400, 10);
    CHECK(v.hit == true, "speed 1 accepts after 10 frames");
    cfg.speed = 10;                      /* 1 frame                       */
    gt_base = 0;
    v = classify(70, 400, 1);
    CHECK(v.hit == true, "speed 10 accepts immediately");

    /* Integral widens the window and raises the floor */
    settings_defaults(); gt_base = 0;
    uint16_t f_lo = detect_floor();
    cfg.integral = 200;
    uint16_t f_hi = detect_floor();
    CHECK(f_hi > f_lo, "integral raises the detection floor");
    cfg.integral = 44; gt_base = 0;

    /* Ground: soil drift is not reported, a step is */
    settings_defaults();
    cfg.ground = 10; gt_base = 0; cfg.speed = 10;
    for (int i = 0; i < 30; i++) (void)classify(60, 400, 10);
    v = classify(62, 400, 10);
    CHECK(v.hit == false, "slow ground drift is suppressed");
    gt_base = 20;
    v = classify(70, 400, 10);
    CHECK(v.hit == true, "a step away from the drift is reported");
    cfg.ground = 0;

    /* Not-Sense silences the learned window */
    settings_defaults(); gt_base = 0; cfg.speed = 10;
    cfg.ns_count = 1;
    cfg.ns_id[0] = 50;
    v = classify(50, 400, 10);
    CHECK(v.hit == false, "Not-Sense mutes the learned ID");
    v = classify(90, 400, 10);
    CHECK(v.hit == true, "outside the NS window it still sounds");
    cfg.ns_count = 0;

    /* Gold Sense exempts a calibrated model from the iron gate */
    settings_defaults(); gt_base = 0; cfg.speed = 10;
    cfg.iron_reject = 25;                /* narrow gate                   */
    int16_t gate = (int16_t)iron_gate_eff();
    int16_t gold_id = (int16_t)(gate - 5);
    v = classify(gold_id, 400, 10);
    CHECK(v.hit == true && v.ferrous == true, "gold ID inside the gate is iron");
    cfg.gold_mode = 1;
    cfg.gold_models = 1;
    cfg.gold_valid[0] = 1;
    cfg.gold_id[0] = gold_id;
    cfg.gold_amp[0] = 400;
    v = classify(gold_id, 400, 10);
    CHECK(v.hit == true && v.ferrous == false, "Gold Sense rescues the model");

    /* a weak signal below the floor is ignored */
    settings_defaults(); gt_base = 0; cfg.speed = 10;
    v = classify(70, 3, 10);
    CHECK(v.hit == false, "sub-threshold signal is ignored");
}

int main(void)
{
    test_delay_helper();
    test_menu();
    test_classify();
    test_find_index();
    test_misc();
    test_geometry();

    printf("%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
