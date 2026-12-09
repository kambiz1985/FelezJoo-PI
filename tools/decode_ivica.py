#!/usr/bin/env python3
"""
decode_ivica.py - independent AVR decoder for ivica.asm (Owoshuma listing of
the FelezJoo PI v3.35 HEX).

The Owoshuma disassembler that produced ivica.asm numbers code words for the
wrong device: it prints I/O operands such as "USR", "?0x05?" and "ICR1L" for
addresses that on an ATmega328P are TCCR0B (I/O 0x25), PORTB (I/O 0x05) and
TCCR0A (I/O 0x24).  Its mnemonic column is therefore unusable for timing work.
This tool ignores it and re-decodes the raw opcode words that are stored in the
";<addr> <opcode words>" comment of every line.

ATmega328P data-space map used for annotation:
    0x20..0x5F  I/O registers (IN/OUT space 0x00..0x3F)
    0x60..0xFF  extended I/O
    0x100..0x8FF SRAM  (always accessed with LDS/STS)

Usage examples
--------------
    python3 tools/decode_ivica.py --list 0x04BA-0x060D --cycles
    python3 tools/decode_ivica.py --grep 'sts *0x0081'        # TCCR1B writes
    python3 tools/decode_ivica.py --xref 0x061B               # SRAM variable use
    python3 tools/decode_ivica.py --trace 0x04BA              # straight-line walk
    python3 tools/decode_ivica.py --cycles-from 0x04BA --to 0x060D
"""

import argparse
import re
import sys

# --------------------------------------------------------------------------
# register names (data-space addresses)
# --------------------------------------------------------------------------
IO = {
    0x20: "UCSR0A", 0x21: "UCSR0B", 0x22: "UCSR0C", 0x23: "UBRR0L", 0x24: "UBRR0H",
    0x25: "PORTB", 0x26: "DDRB", 0x27: "PINB",
    0x28: "PORTC", 0x29: "DDRC", 0x2A: "PINC",
    0x2B: "PORTD", 0x2C: "DDRD", 0x2D: "PIND",
    0x35: "TIFR0", 0x36: "TIFR1", 0x37: "TIFR2",
    0x3B: "PCIFR", 0x3C: "EIFR", 0x3D: "EIMSK", 0x3E: "GPIOR0",
    0x3F: "EECR", 0x40: "EEDR", 0x41: "EEARL", 0x42: "EEARH", 0x43: "GTCCR",
    0x44: "TCCR0A", 0x45: "TCCR0B", 0x46: "TCNT0", 0x47: "OCR0A", 0x48: "OCR0B",
    0x4A: "GPIOR1", 0x4B: "GPIOR2", 0x4C: "SPCR", 0x4D: "SPSR", 0x4E: "SPDR",
    0x50: "ACSR", 0x53: "SMCR", 0x54: "MCUSR", 0x55: "MCUCR", 0x57: "SPMCSR",
    0x5D: "SPL", 0x5E: "SPH", 0x5F: "SREG", 0x60: "WDTCSR", 0x61: "CLKPR",
    0x64: "PRR", 0x66: "OSCCAL", 0x68: "PCICR", 0x69: "EICRA",
    0x6B: "PCMSK0", 0x6C: "PCMSK1", 0x6D: "PCMSK2",
    0x6E: "TIMSK0", 0x6F: "TIMSK1", 0x70: "TIMSK2",
    0x78: "ADCL", 0x79: "ADCH", 0x7A: "ADCSRA", 0x7B: "ADCSRB", 0x7C: "ADMUX",
    0x7E: "DIDR0", 0x7F: "DIDR1",
    0x80: "TCCR1A", 0x81: "TCCR1B", 0x82: "TCCR1C", 0x84: "TCNT1L", 0x85: "TCNT1H",
    0x86: "ICR1L", 0x87: "ICR1H", 0x88: "OCR1AL", 0x89: "OCR1AH",
    0x8A: "OCR1BL", 0x8B: "OCR1BH", 0x90: "TWBR", 0x91: "TWSR", 0x92: "TWAR",
    0x93: "TWDR", 0x94: "TWCR", 0x95: "TWAMR",
    0xB0: "ASSR", 0xB1: "OCR2A", 0xB2: "OCR2B", 0xB3: "TCNT2", 0xB4: "TCCR2A",
    0xB5: "TCCR2B", 0xB6: "ASSR_",
}

# bit names for the registers that matter for this analysis
BITS = {
    "ADCSRA": {7: "ADEN", 6: "ADSC", 5: "ADATE", 4: "ADIF", 3: "ADIE",
               2: "ADPS2", 1: "ADPS1", 0: "ADPS0"},
    "ADMUX": {7: "REFS1", 6: "REFS0", 5: "ADLAR", 3: "MUX3", 2: "MUX2",
              1: "MUX1", 0: "MUX0"},
    "TCCR0A": {7: "COM0A1", 6: "COM0A0", 5: "COM0B1", 4: "COM0B0",
               1: "WGM01", 0: "WGM00"},
    "TCCR0B": {2: "CS02", 1: "CS01", 0: "CS00", 3: "WGM02", 6: "FOC0A", 7: "FOC0B"},
    "TCCR1A": {7: "COM1A1", 6: "COM1A0", 5: "COM1B1", 4: "COM1B0",
               1: "WGM11", 0: "WGM10"},
    "TCCR1B": {2: "CS12", 1: "CS11", 0: "CS10", 4: "WGM13", 3: "WGM12",
               7: "ICNC1", 6: "ICES1"},
    "TIFR1": {0: "TOV1", 1: "OCF1A", 2: "OCF1B", 5: "ICF1"},
    "PORTB": {0: "LCD_D7", 1: "OC1A", 2: "TX_PULSE", 3: "AUDIO", 4: "SS_RTC",
              5: "KEY_OK"},
    "PINC": {2: "KEY_DOWN", 3: "KEY_RIGHT", 4: "KEY_UP", 5: "KEY_LEFT"},
    "PORTD": {0: "LCD_RS", 1: "LCD_E", 2: "LCD_D4", 3: "LCD_D5", 4: "LCD_D6",
              5: "LCD_BACKLIGHT", 6: "BAT_SENSE", 7: "?"},
    "TIMSK1": {0: "TOIE1", 1: "OCIE1A", 2: "OCIE1B", 5: "ICIE1"},
}


def reg(a, bit=None):
    n = IO.get(a, "0x%02X" % a)
    if bit is None:
        return n
    return "%s.%s" % (n, BITS.get(n, {}).get(bit, "b%d" % bit))


class Ins(object):
    __slots__ = ("addr", "mn", "ops", "cyc", "tgt", "nwords", "src", "raw")

    def __init__(self, addr, mn, ops, cyc, tgt, nwords, src):
        self.addr, self.mn, self.ops = addr, mn, ops
        self.cyc, self.tgt, self.nwords = cyc, tgt, nwords
        self.src, self.raw = src, ""

    def __str__(self):
        s = "%04X: %-7s %-28s" % (self.addr, self.mn, self.ops)
        if self.cyc is not None:
            s += " ; %dcy" % self.cyc
        return s.rstrip()


# --------------------------------------------------------------------------
# decoder
# --------------------------------------------------------------------------
def dec(addr, w1, w2=None, src="ivica"):
    """Decode one AVR instruction word (w2 = second word for 32-bit ops)."""
    mn, ops, cyc, tgt, n = "?", "", None, None, 1
    d5 = (w1 >> 4) & 0x1F
    r5 = (w1 & 0xF) | ((w1 >> 5) & 0x10)
    k8 = ((w1 >> 4) & 0xF0) | (w1 & 0xF)
    io5 = ((w1 >> 3) & 0x1F)
    io6 = ((w1 >> 5) & 0x30) | (w1 & 0x0F)
    s4 = ((w1 >> 4) & 0xF)          # for SUBI etc.
    k12 = w1 & 0x0FFF
    off12 = k12 - 0x1000 if k12 & 0x800 else k12

    def I(a, bit=None):
        return reg(a, bit)

    if w1 == 0x0000:
        mn, ops = "nop", ""
    elif w1 == 0xFFFF:
        mn, ops = ".word", "0xFFFF"
    elif (w1 & 0xFF00) == 0x0100:
        mn, ops = "movw", "r%d, r%d" % (((w1 >> 4) & 0xF) * 2, (w1 & 0xF) * 2)
    elif (w1 & 0xFF00) == 0x0200:
        mn, ops = "muls", "r%d, r%d" % (16 + ((w1 >> 4) & 0xF), 16 + (w1 & 0xF))
    elif (w1 & 0xFF00) == 0x0300:
        mn, ops = "mulsu", "r%d, r%d" % (16 + ((w1 >> 4) & 0x7), 16 + (w1 & 0x7))
    elif (w1 & 0xFF88) == 0x0308:
        mn = "fmul" if not (w1 & 0x80) else "fmuls"
        ops = "r%d, r%d" % (16 + ((w1 >> 4) & 0x7), 16 + (w1 & 0x7))
    elif (w1 & 0xFC00) == 0x0400:
        mn, ops = "cpc", "r%d, r%d" % (d5, r5)
    elif (w1 & 0xFC00) == 0x0800:
        mn, ops = "sbc", "r%d, r%d" % (d5, r5)
    elif (w1 & 0xFC00) == 0x0C00:
        mn, ops = "add", "r%d, r%d" % (d5, r5)
    elif (w1 & 0xFC00) == 0x1000:
        mn, ops = "cpse", "r%d, r%d" % (d5, r5)
    elif (w1 & 0xFC00) == 0x1400:
        mn, ops = "cp", "r%d, r%d" % (d5, r5)
    elif (w1 & 0xFC00) == 0x1800:
        mn, ops = "sub", "r%d, r%d" % (d5, r5)
    elif (w1 & 0xFC00) == 0x1C00:
        mn, ops = "adc", "r%d, r%d" % (d5, r5)
    elif (w1 & 0xFC00) == 0x2000:
        mn, ops = "and", "r%d, r%d" % (d5, r5)
    elif (w1 & 0xFC00) == 0x2400:
        mn, ops = "eor", "r%d, r%d" % (d5, r5)
    elif (w1 & 0xFC00) == 0x2800:
        mn, ops = "or", "r%d, r%d" % (d5, r5)
    elif (w1 & 0xFC00) == 0x2C00:
        mn, ops = "mov", "r%d, r%d" % (d5, r5)
    elif (w1 & 0xF000) == 0x3000:
        r = 16 + ((w1 >> 4) & 0xF)
        op = (w1 >> 8) & 0xF
        mn = {0: "cpi", 1: "sbci", 2: "subi", 3: "ori", 4: "andi", 5: "cpi",
              6: "sbci", 7: "subi", 8: "ori", 9: "andi", 0xA: "ldi",
              0xB: "ldi", 0xC: "ldi", 0xD: "ldi", 0xE: "ldi", 0xF: "ldi"}[op]
        # disambiguate: 0x3_ = CPI, 0x7_ = SBCI, 0x5_/0xE_ = SUBI, 0x6_/0xF_ = ORI, 0x7_/0xA_ = ANDI
        hi4 = (w1 >> 12) & 0xF
        op2 = (w1 >> 8) & 0xF
        mn = {(0x3, 0x0): "cpi"}.get((hi4, op2), None)
        if hi4 == 0x3:
            mn = "cpi"
        elif hi4 == 0x4:
            mn = "sbci"
        elif hi4 == 0x5:
            mn = "subi"
        elif hi4 == 0x6:
            mn = "ori"
        elif hi4 == 0x7:
            mn = "andi"
        elif hi4 == 0x8:
            mn, ops, n = "ldi", "r%d, 0x%02X" % (r, k8), 1
            return Ins(addr, mn, ops, 1, None, 1, src)
        ops = "r%d, 0x%02X" % (r, k8)
    elif (w1 & 0xFF00) == 0x9600:
        mn, ops = "adiw", "r%d, %d" % (24 + ((w1 >> 3) & 0x6), w1 & 0xF | ((w1 >> 2) & 0x30))
    elif (w1 & 0xFF00) == 0x9700:
        mn, ops = "sbiw", "r%d, %d" % (24 + ((w1 >> 3) & 0x6), w1 & 0xF | ((w1 >> 2) & 0x30))
    elif (w1 & 0xFF00) == 0x9800:
        mn, ops = "cbi", "%s, %d" % (I(0x20 + io5), w1 & 7)
        cyc = 2
    elif (w1 & 0xFF00) == 0x9900:
        mn, ops = "sbic", "%s, %d" % (I(0x20 + io5), w1 & 7)
    elif (w1 & 0xFF00) == 0x9A00:
        mn, ops = "sbi", "%s, %d" % (I(0x20 + io5), w1 & 7)
        cyc = 2
    elif (w1 & 0xFF00) == 0x9B00:
        mn, ops = "sbis", "%s, %d" % (I(0x20 + io5), w1 & 7)
    elif (w1 & 0xFC00) == 0x9C00:
        mn, ops = "mul", "r%d, r%d" % (d5, r5)
    # ---- LD / ST / LPM / PUSH / POP --------------------------------
    elif (w1 & 0xFE0F) == 0x9000:
        mn, ops = "lds", "r%d, 0x%04X" % (d5, w2 or 0)
        n = 2
    elif (w1 & 0xFE0F) == 0x9200:
        mn, ops = "sts", "0x%04X, r%d" % (w2 or 0, d5)
        n = 2
    elif (w1 & 0xFE0F) == 0x900C:
        mn, ops = "ld", "r%d, X" % d5
    elif (w1 & 0xFE0F) == 0x900D:
        mn, ops = "ld", "r%d, X+" % d5
    elif (w1 & 0xFE0F) == 0x900E:
        mn, ops = "ld", "r%d, -X" % d5
    elif (w1 & 0xFE0F) == 0x920C:
        mn, ops = "st", "X, r%d" % d5
    elif (w1 & 0xFE0F) == 0x920D:
        mn, ops = "st", "X+, r%d" % d5
    elif (w1 & 0xFE0F) == 0x920E:
        mn, ops = "st", "-X, r%d" % d5
    elif (w1 & 0xFE0F) == 0x9009:
        mn, ops = "ld", "r%d, Y+" % d5
    elif (w1 & 0xFE0F) == 0x900A:
        mn, ops = "ld", "r%d, -Y" % d5
    elif (w1 & 0xFE0F) == 0x9209:
        mn, ops = "st", "Y+, r%d" % d5
    elif (w1 & 0xFE0F) == 0x920A:
        mn, ops = "st", "-Y, r%d" % d5
    elif (w1 & 0xFE0F) == 0x9001:
        mn, ops = "ld", "r%d, Z+" % d5
    elif (w1 & 0xFE0F) == 0x9002:
        mn, ops = "ld", "r%d, -Z" % d5
    elif (w1 & 0xFE0F) == 0x9201:
        mn, ops = "st", "Z+, r%d" % d5
    elif (w1 & 0xFE0F) == 0x9202:
        mn, ops = "st", "-Z, r%d" % d5
    elif (w1 & 0xFE0F) == 0x9004:
        mn, ops = "lpm", "r%d, Z" % d5
    elif (w1 & 0xFE0F) == 0x9005:
        mn, ops = "lpm", "r%d, Z+" % d5
    elif (w1 & 0xFE0F) == 0x900F:
        mn, ops = "pop", "r%d" % d5
        cyc = 2
    elif (w1 & 0xFE0F) == 0x920F:
        mn, ops = "push", "r%d" % d5
        cyc = 2
    elif (w1 & 0xD000) == 0x8000:
        q = (w1 & 0x7) | ((w1 >> 7) & 0x18) | ((w1 >> 8) & 0x20)
        base = "Y" if (w1 & 0x8) else "Z"
        if w1 & 0x0200:
            mn, ops = "std", "%s+%d, r%d" % (base, q, d5)
        else:
            mn, ops = "ldd", "r%d, %s+%d" % (d5, base, q)
        cyc = 2
    elif (w1 & 0xF800) == 0xB800:
        mn, ops = "out", "%s, r%d" % (I(0x20 + io6), d5)
    elif (w1 & 0xF800) == 0xB000:
        mn, ops = "in", "r%d, %s" % (d5, I(0x20 + io6))
    elif (w1 & 0xFE0E) == 0x9400:
        sub = w1 & 0xE
        t = {0x0: ("com", "r%d" % d5, 1), 0x2: ("neg", "r%d" % d5, 1),
             0x4: ("swap", "r%d" % d5, 1), 0x6: ("inc", "r%d" % d5, 1),
             0xA: ("asr", "r%d" % d5, 1), 0xC: ("lsr", "r%d" % d5, 1),
             0xE: ("ror", "r%d" % d5, 1)}
        if sub in t:
            mn, ops, cyc = t[sub]
        elif (w1 & 0xFF8F) == 0x9408:
            mn, ops = ("bset", "SREG_%d" % ((w1 >> 4) & 7)) if (w1 & 0x80) else \
                      ("bclr", "SREG_%d" % ((w1 >> 4) & 7))
        else:
            mn = "?"
    elif (w1 & 0xFE0E) == 0x9402:
        sub = w1 & 0xE
        tbl = {0x0: ("ijmp", "", 2), 0x2: ("eijmp", "", 2),
               0x4: ("ret", "", 4), 0x6: ("reti", "", 4),
               0x8: ("icall", "", 3), 0xA: ("eicall", "", 4),
               0xC: ("sleep", "", 1), 0xE: ("break", "", 1)}
        if sub in tbl:
            mn, ops, cyc = tbl[sub]
    elif (w1 & 0xFF9F) == 0x9409:      # IJMP / EIJMP
        mn, ops, cyc = "ijmp", "", 2
    elif (w1 & 0xFF9F) == 0x9419:
        mn, ops, cyc = "icall", "", 3
    elif (w1 & 0xFF9F) == 0x9519:
        mn, ops, cyc = "reti", "", 4
    elif (w1 & 0xFF9F) == 0x9509:
        mn, ops, cyc = "icall_?", "", 3
    elif w1 in (0x9508, 0x9518):
        mn, ops, cyc = ("ret" if w1 == 0x9508 else "reti"), "", 4
    elif w1 in (0x9588, 0x95A8, 0x95C8, 0x95E8, 0x9578, 0x9598, 0x95B8, 0x95D8):
        mn, ops = "sleep/wdr/etc", "0x%04X" % w1
    elif (w1 & 0xFF0F) == 0x940C:
        mn, ops = "jmp", "0x%04X" % (((w1 & 0x1F0) << 13) | ((w1 & 1) << 16) | (w2 or 0)) * 2
        mn, ops = "jmp", "0x%04X" % ((((w1 & 0x1F0) << 13) | ((w1 & 1) << 16) | (w2 or 0)) * 2)
        tgt = (((w1 & 0x1F0) << 13) | ((w1 & 1) << 16) | (w2 or 0)) * 2
        cyc, n = 3, 2
    elif (w1 & 0xFF0E) == 0x940E:
        mn, ops, cyc, n = "call", "0x%04X" % ((((w1 & 0x1F0) << 13) | ((w1 & 1) << 16) | (w2 or 0)) * 2), 4, 2
        tgt = (((w1 & 0x1F0) << 13) | ((w1 & 1) << 16) | (w2 or 0)) * 2
    elif (w1 & 0xFE0C) == 0x940C:
        mn, ops = "jmp", "?"
    elif (w1 & 0xF000) == 0xC000:
        t = (addr + 2 + 2 * off12) & 0xFFFF
        mn, ops, tgt, cyc = "rjmp", "0x%04X" % t, t, 2
    elif (w1 & 0xF000) == 0xD000:
        t = (addr + 2 + 2 * off12) & 0xFFFF
        mn, ops, tgt, cyc = "rcall", "0x%04X" % t, t, 3
    elif (w1 & 0xF000) == 0xE000:
        mn, ops = "ldi", "r%d, 0x%02X" % (16 + ((w1 >> 4) & 0xF), k8)
    elif (w1 & 0xF800) == 0xF000:
        lo = ["brcs", "breq", "brmi", "brvs", "brlt", "brhs", "brts", "brie"]
        hi = ["brcc", "brne", "brpl", "brvc", "brge", "brhc", "brtc", "brid"]
        b = (w1 >> 3) & 7
        mn = lo[b] if not (w1 & 0x400) else hi[b]
        k = (w1 >> 3) & 0x7F
        off = k - 0x80 if k & 0x40 else k
        tgt = (addr + 2 + 2 * off) & 0xFFFF
        ops = "0x%04X" % tgt
    elif (w1 & 0xF800) == 0xF800:
        mn, ops = "bld", "r%d, %d" % (d5, w1 & 7)
    elif (w1 & 0xF800) == 0xF900:
        mn, ops = "bst", "r%d, %d" % (d5, w1 & 7)
    elif (w1 & 0xFC00) == 0xFC00:
        mn, ops = "sbrc", "r%d, %d" % (d5, w1 & 7)
    elif (w1 & 0xFC00) == 0xFE00:
        mn, ops = "sbrs", "r%d, %d" % (d5, w1 & 7)
    return Ins(addr, mn, ops, cyc, tgt, n, src)


# --------------------------------------------------------------------------
# reader for the Owoshuma listing
# --------------------------------------------------------------------------
RX = re.compile(r"^(?:\s*(\w+):)?\s*(\S+)\s+([^;]*);\s*([0-9A-Fa-f]{4})\s+([0-9A-Fa-f ]+)\s*$")


def parse(path):
    prog = {}
    for line in open(path, encoding="utf-8", errors="replace"):
        m = RX.match(line.rstrip("\r\n"))
        if not m:
            continue
        addr = int(m.group(4), 16)
        hx = ""
        for tok in m.group(5).split():
            hx += tok
        hx = hx.replace(" ", "")
        b = [int(hx[i:i + 2], 16) for i in range(0, len(hx), 2)]
        w1 = (b[0] << 8) | b[1]
        w2 = ((b[2] << 8) | b[3]) if len(b) >= 4 else None
        ins = dec(addr, w1, w2)
        if ins.nwords == 2 and w2 is not None:
            # only store the first word; skip the second so listing stays aligned
            pass
        ins.raw = (m.group(2) + " " + m.group(3)).strip()
        prog[addr] = ins
    return prog


def run():
    ap = argparse.ArgumentParser()
    ap.add_argument("--asm", default="ivica.asm")
    ap.add_argument("--list")
    ap.add_argument("--grep")
    ap.add_argument("--xref")
    ap.add_argument("--cycles", action="store_true")
    ap.add_argument("--sum", action="store_true", help="sum cycles in --list range")
    a = ap.parse_args()
    prog = parse(a.asm)
    addrs = sorted(prog)
    if a.list:
        lo, hi = [int(x, 16) for x in a.list.split("-")]
        total = 0
        for ad in addrs:
            if lo <= ad <= hi:
                print(prog[ad])
                if prog[ad].cyc:
                    total += prog[ad].cyc
        if a.sum:
            print("-- straight-line cycle sum: %d (20 MHz: %.2f us)" %
                  (total, total / 20.0))
    if a.grep:
        rx = re.compile(a.grep)
        for ad in addrs:
            i = prog[ad]
            if rx.search(i.mn + " " + i.ops):
                print("%s     [listing: %s]" % (i, i.raw))
    if a.xref:
        t = int(a.xref, 0)
        pat = re.compile(r"\b0x%04X\b" % t)
        for ad in addrs:
            i = prog[ad]
            if pat.search(i.ops):
                print("%s     [listing: %s]" % (i, i.raw))


if __name__ == "__main__":
    run()
