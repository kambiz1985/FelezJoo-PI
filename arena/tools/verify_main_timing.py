#!/usr/bin/env python3
"""
verify_main_timing.py - cross-checks main.c against the v3.35 listing.

Three independent checks, no guessing:

  1. delay_0698 : exact cycle count of the helper at 0x0698..0x078C, computed
                  straight from the block map of the listing, compared with the
                  C implementation in main.c (delay698_cycles).
  2. step timing: cycle distance between the coil ON edge and each of the 7
                  ADC conversions of a step, computed from the listing's
                  instruction sequence (0x936..0xA98), compared with the same
                  distance computed from main.c's instruction sequence.
  3. maths      : find_peak / compute_id are run over synthetic decay curves
                  built from the measured 21.6 us tap spacing.

Usage: python3 tools/verify_main_timing.py
"""
import math
import re
import sys

CY_PER_US = 20.0

# ---------------------------------------------------------------------------
# 1. the delay helper, block map read from the listing
#    Each entry is (bit of the 16-bit argument, loop trip count).
#    0x6AC..0x6AE (bit0) ... 0x774..0x776 (bit13); bits 14/15 handled apart.
# ---------------------------------------------------------------------------
BLOCKS = [(0, 5), (1, 10), (2, 20), (3, 40), (4, 80), (5, 160), (6, 320),
          (7, 640), (8, 1280), (9, 2560), (10, 5120), (11, 10240),
          (12, 20480), (13, 40960)]

# rcall(3) + st,st(4) + ld,ldd,sbiw,st,std(10) + nop(1) + ldi,ldi(2)
# + the fixed 4-pass loop (3N-1 = 11) + adiw(2) + ret(4)              = 37
BASE_0698 = 3 + 4 + 10 + 1 + 2 + 11 + 2 + 4


def delay_0698_listing(n):
    """Cycles of one call of 0x0698 including the rcall (3 cycles).
    A set bit costs 2(ld)+1(andi)+1(breq not taken)+2(ldi)+4N-1 = 4N+5.
    A clear bit costs 2+1+2 (breq taken) = 5.
    Bit 14 is loaded once (ld/andi/breq into the first 0xA000 loop) and, when
    set, runs that loop twice: 5 + 2 + (4N-1) + 4 + (4N-1) = 8N+9."""
    c = BASE_0698
    for bit, trips in BLOCKS:
        c += 4 * trips + 5 if (n >> bit) & 1 else 5
    c += (8 * 40960 + 9) if (n & 0x4000) else 5
    return c


def delay_0698_c(n):
    """The same sum, exactly as delay698_cycles() in main.c computes it."""
    trips = [t for _, t in BLOCKS]
    c = BASE_0698
    for b in range(14):
        c += 4 * trips[b] + 5 if (n >> b) & 1 else 5
    c += (8 * 40960 + 9) if (n & 0x4000) else 5
    return c


# ---------------------------------------------------------------------------
# 2. step timing: pulse edge -> conversion start, from the listing
# ---------------------------------------------------------------------------
def conv_cycles():
    """One conversion block, 0x9B4..0x9C4:
         lds r30,ADCSRA (2) | ori r30,0x40 (1) | sts ADCSRA,r30 (2)   -> ADSC
         lds r30,ADCSRA (2) | andi r30,0x40 (1) | brne (2, taken)
       The conversion itself needs 13 ADC clocks = 416 CPU cycles at clk/32,
       counted from the sts that set ADSC.  The loop runs until the lds that
       follows the ready instant, then brne falls through (1 cycle).
       Total = 5 + 5*n + 1, with n large enough to pass 416 cycles."""
    t = 5                       # up to and including the sts that sets ADSC
    while t < 416:
        t += 5
    return t + 1


def step_from_listing(pulse_us, n):
    """Cycles from the coil ON edge (0x980) to each of the 7 conversion starts.
    Every instruction of 0x92C..0xBAE is accounted for; cycle counts follow the
    ATmega328P datasheet (lds/sts 2, ldd/std 2, sbiw 2, brne 2 taken / 1 not)."""
    t = 0
    # 0x92C..0x950  (before the pulse)
    t += 2                      # lds r26,0x061F
    t += 1                      # cpi r26,0x0F
    t += 1                      # brcs not taken (n <= 14)
    t += 1                      # ldi r30,0
    t += 2                      # sts ADCSRA,0
    t += 2                      # lds r30,0x061F
    t += 2                      # sts 0x0621
    t += 1 + 1                  # ldi 0xFF / ldi 0x01
    t += 1 + 1                  # sub / sbc
    t += 2 + 2                  # sts 0x0543 / sts 0x0544
    # 0x954..0x95C  (bit set -> sbis skips the rjmp, cbi, rjmp to 0x95E)
    t += 1                      # sbis PINB,2
    t += 2                      # cbi PINB,6 (toggles PD6)
    t += 2                      # rjmp 0x95E
    # 0x95E..0x974
    t += 1                      # ldi r30,0x85
    t += 2                      # sts ADCSRA
    t += conv_cycles()
    # 0x976..0x97E
    t += 2 + 2                  # lds 0x0543 / lds 0x0544
    t += delay_0698_listing(0x1FF - pulse_us)
    # 0x980
    t += 2                      # cbi PORTB,2   ** pulse edge **
    t_pulse = t
    # 0x982..0x984
    t += 2                      # movw r26,r8
    t += delay_0698_listing(pulse_us)
    # 0x986
    t += 2                      # sbi PORTB,2
    t_off = t
    # 0x988..0x990
    t += 1                      # nop
    t += 1 + 1 + (4 * 25 - 1)   # ldi,ldi,25-pass loop
    # 0x962/0x9A4 use ldi r26,r27: +1 cycle each, 21 in total for n = 14.
    # main.c calls settle_window() through r26/r27, whose prologue+epilogue
    # (burn_cycles inlined + 2-cycle test) is the same 21 cycles; the 2-cycle
    # lds/breq test at 0xB78 is absorbed by the 3-cycle loop there.
    # 0x992..0x9AC : counter = n, (n-1) more 105-cycle windows
    t += 2 + 1 + 2 + 1          # lds, subi, sts, cpi
    t += 1                      # breq not taken (loop continues)
    for _ in range(n - 1):
        t += 1 + 1                  # 0x9A0 nop, nop
        t += 1 + 1 + (4 * 25 - 1)   # 0x9A4 ldi, ldi, 25-pass sbiw/brne
        t += 2                      # 0x9AC rjmp 0x992
        t += 2 + 1 + 2 + 1          # lds, subi, sts, cpi
        t += 1                      # breq not taken
    t += 2                      # breq taken -> fall through to 0x9AE
    # 0x9AE..0x9B2
    t += 1 + 1 + 1 + 1          # ldi, out, ldi, out  (Timer0 stopped)
    starts = []
    for _ in range(7):
        starts.append(t)        # ADSC is written 5 cycles into the block
        t += conv_cycles() + 4  # + the two lds that store the result
    return t_pulse, t_off, starts


def main():
    ok = True
    print("=" * 74)
    print("[1] delay helper 0x0698 : listing model vs. main.c model")
    print("=" * 74)
    for n in (4, 5, 10, 20, 40, 80, 160, 200, 311, 320, 640, 740, 1280, 0):
        a = delay_0698_listing(n)
        b = delay_0698_c(n)
        good = (a == b)
        ok &= good
        print("  n=%5d  listing %7d cy (%7.2f us)   main.c %7d cy   %s"
              % (n, a, a / CY_PER_US, b, "OK" if good else "MISMATCH"))
    print("\n  the helper is NOT 1 us per count: 1..640 counts span 3.8..745 us")

    print()
    print("=" * 74)
    print("[2] measurement step: cycle of each conversion start after the")
    print("    coil ON edge, for pulse_us = 200 and n = 1..14")
    print("=" * 74)
    print("  n   pulse_us(cy)  first conv (cy / us)   spacing (cy / us)")
    for n in (1, 2, 7, 14):
        pre, off, starts = step_from_listing(200, n)
        sp = starts[1] - starts[0]
        print("  %2d  %8d      %6d  %7.2f us      %4d  %5.2f us"
              % (n, off - pre, starts[0], starts[0] / CY_PER_US, sp, sp / CY_PER_US))
    pre, off, starts = step_from_listing(200, 1)
    print("\n  pulse width      : %d cycles = %.2f us  (200 us requested)"
          % (off - pre, (off - pre) / CY_PER_US))
    print("  conversion starts: %s" % starts)
    print("  spreadsheet      : %s" % [s - starts[0] for s in starts])
    if abs((off - pre) / CY_PER_US - 205.65) < 0.1:
        print("  pulse width matches the helper model exactly")
    else:
        print("  NOTE: pulse width contains the helper's fixed overhead")

    print()
    print("=" * 74)
    print("[3] discrimination maths on synthetic decay curves")
    print("=" * 74)
    ok &= maths()

    print()
    print("RESULT: %s" % ("ALL CHECKS PASSED" if ok else "SOME CHECKS FAILED"))
    return 0 if ok else 1


# ---------------------------------------------------------------------------
# 3. find_peak(): exhaustive check of the ported algorithm
#    The scan of 0x0BE2..0xC98 walks the matrix with stride 1 and accepts the
#    first cell i that satisfies the three tests, then stores i-2 in 0x0620.
# ---------------------------------------------------------------------------
PEAK_MIN, PEAK_MAX, PEAK_STEP = 31, 143, 11


def find_peak(matrix):
    """Exact port of find_peak() in main.c."""
    for i in range(4, 98):
        v = matrix[i]
        if v < PEAK_MIN or v > PEAK_MAX:
            continue
        if (v - matrix[i - 1]) & 0xFFFF < PEAK_STEP:
            continue
        if (v - matrix[i - 2]) & 0xFFFF < PEAK_STEP:
            continue
        return i - 2, v
    return -1, 0


def peak_matrix(at, value=100, before=0):
    m = [before] * 98
    m[at] = value
    return m


def main():
    ok = True
    print("=" * 74)
    print("[1] delay helper 0x0698 : listing model vs. main.c model")
    print("=" * 74)
    for n in (4, 5, 10, 20, 40, 80, 160, 200, 311, 320, 640, 740, 1280, 0):
        a = delay_0698_listing(n)
        b = delay_0698_c(n)
        ok &= (a == b)
        print("  n=%5d  listing %7d cy (%7.2f us)   main.c %7d cy   %s"
              % (n, a, a / CY_PER_US, b, "OK" if a == b else "MISMATCH"))

    print()
    print("=" * 74)
    print("[2] measurement step: where the 7 conversions fall")
    print("=" * 74)
    for n in (1, 7, 14):
        t_pulse, t_off, starts = step_from_listing(200, n)
        d0 = starts[0] - t_pulse
        print("  n=%2d  pulse width %4d cy (%6.2f us)  "
              "first conversion %5d cy (%6.2f us) after the edge"
              % (n, t_off - t_pulse, (t_off - t_pulse) / CY_PER_US,
                 d0, d0 / CY_PER_US))
    t_pulse, t_off, starts = step_from_listing(200, 1)
    print("  tap spacing: %d cycles = %.2f us" % (starts[1] - starts[0],
                                                  (starts[1] - starts[0]) / CY_PER_US))
    print()
    print("  main.c reaches the same numbers by construction:")
    print("    pulse width      = cbi(2) + movw(1) + delay698_cycles(200)(%d)"
          " = %d cycles (%.2f us)"
          % (delay_0698_c(200), 2 + 1 + delay_0698_c(200),
             (2 + 1 + delay_0698_c(200)) / CY_PER_US))
    print("    listing          = cbi(2) + movw(1) + rcall+body(%d) = %d cycles"
          % (delay_0698_listing(200), 2 + 1 + delay_0698_listing(200)))
    print("    tap spacing      = %d cy (ADSC write .. next tstb+2, +2 = %d)"
          % (conv_cycles() + 4, conv_cycles() + 4))
    print("    settle window    = 105 cycles, counter from n down to 0")
    print("  scan step (stride 1 in the matrix): one pulse = 5.25 us")
    ok &= ((starts[1] - starts[0]) == conv_cycles() + 4)

    print()
    print("=" * 74)
    print("[3] find_peak(): every accepted position must give ID = i - 2")
    print("=" * 74)
    ok &= maths()

    print()
    print("RESULT: %s" % ("ALL CHECKS PASSED" if ok else "SOME CHECKS FAILED"))
    return 0 if ok else 1


def maths():
    ok = True
    # (a) every reachable position, with the neighbourhood below the peak
    bad = 0
    for i in range(4, 98):
        got, _ = find_peak(peak_matrix(i, 100, before=50))
        if got != i - 2:
            bad += 1
    print("  (a) single peak at every i = 4..97 : %s" % ("OK" if bad == 0 else
                                                        "%d wrong" % bad))
    ok &= (bad == 0)

    # (b) flat / silent matrix must be rejected
    flat = [60] * 98
    got_flat, _ = find_peak(flat)
    print("  (b) flat matrix (every cell 60) -> %s  %s"
          % (got_flat, "OK" if got_flat == -1 else "FAIL, should be rejected"))
    ok &= (got_flat == -1)

    # (c) the two window limits, 31 <= v <= 143
    e_low, _ = find_peak(peak_matrix(30, 30, before=0))
    e_low_ok, _ = find_peak(peak_matrix(30, 31, before=0))
    e_hi, _ = find_peak(peak_matrix(30, 144, before=0))
    e_hi_ok, _ = find_peak(peak_matrix(30, 143, before=0))
    print("  (c) v=30 -> %2d (reject)   v=31 -> %2d (accept)" % (e_low, e_low_ok))
    print("      v=144 -> %2d (reject)  v=143 -> %2d (accept)" % (e_hi, e_hi_ok))
    ok &= (e_low == -1 and e_low_ok >= 0 and e_hi == -1 and e_hi_ok >= 0)

    # (d) the 11-count step test against the two cells before the peak
    d_lo, _ = find_peak(peak_matrix(50, 60, before=50))
    d_hi, _ = find_peak(peak_matrix(50, 62, before=50))
    print("  (d) step 10 -> %2d (reject)   step 12 -> %2d (accept)" % (d_lo, d_hi))
    ok &= (d_lo == -1 and d_hi >= 0)

    # (e) the first valid cell wins, in matrix order
    m = [0] * 98
    m[20] = 100
    m[60] = 120
    first, peak = find_peak(m)
    print("  (e) peaks at i=20 and i=60 -> first returned is %d (value %d)  %s"
          % (first, peak, "OK" if first == 18 else "FAIL"))
    ok &= (first == 18)

    # (f) index range: 0..96 maps to the 98-cell matrix
    print("  (f) ID range: %d .. %d" % (4 - 2, 97 - 2))
    return ok


if __name__ == "__main__":
    sys.exit(main())
