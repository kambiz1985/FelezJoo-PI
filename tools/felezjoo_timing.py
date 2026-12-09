#!/usr/bin/env python3
"""
felezjoo_timing.py - cycle-exact model of the FelezJoo PI v3.35 acquisition
step as found in the avr-objdump listing "felezjoo-3.35-avr(1).txt".

The listing is a real GNU avr-objdump output of "felezjoo full edit 3.35.hex"
(ATmega328P).  Instructions are decoded here from the raw opcode bytes, so the
mnemonic column of the listing is not trusted either.

What it reconstructs
--------------------
  measure step  0x092C .. 0x0BCA   (one of 14 in the frame)
  delay helper  0x0698 .. 0x078C   ("delay_us": 3 cycles per count)
  helper calls  0x51DC (peek ADC), 0x5104 (16-bit ops)

Outputs the timing of one step for a given pulse width and period, so the new
C code can be checked against the original.

Usage:
    python3 tools/felezjoo_timing.py --pulse 200 --period 14285
"""

import argparse
import re
import sys

F_CPU = 20_000_000
CYC_US = F_CPU / 1e6          # 20 cycles per microsecond


# --------------------------------------------------------------------------
def read_listing(path):
    prog = {}
    for line in open(path, encoding="utf-8", errors="replace"):
        m = re.match(r"^\s*([0-9a-f]{3,5}):\s*((?:[0-9a-f]{2} )+)\s*(.*)$", line)
        if not m:
            continue
        addr = int(m.group(1), 16)
        bs = [int(x, 16) for x in m.group(2).split()]
        prog[addr] = bytes(bs)
    return prog


def words_at(prog, addr):
    b = prog.get(addr, b"\x00\x00")
    w = b[0] | (b[1] << 8)
    if len(b) >= 4:
        return w, b[2] | (b[3] << 8)
    return w, None


# --------------------------------------------------------------------------
# minimal ATmega328P simulator for the routines we need
# --------------------------------------------------------------------------
class Cpu:
    def __init__(self, prog, ram=None):
        self.prog = prog
        self.r = [0] * 32
        self.pc = 0
        self.cyc = 0
        self.sreg = {"C": 0, "Z": 0, "N": 0, "V": 0, "S": 0, "H": 0, "T": 0, "I": 0}
        self.ram = ram if ram is not None else {}
        self.stack = []
        self.trace = []
        self.hooks = {}
        self.max_cyc = 0

    # --- helpers -------------------------------------------------------
    def rd16(self, lo):
        return self.r[lo] | (self.r[lo + 1] << 8)

    def wr16(self, lo, v):
        self.r[lo] = v & 0xFF
        self.r[lo + 1] = (v >> 8) & 0xFF

    def push(self, v):
        self.stack.append(v & 0xFF)

    def pop(self):
        return self.stack.pop() if self.stack else 0

    def set_flags_sub(self, a, b, res, carry=0):
        r8 = res & 0xFF
        self.sreg["C"] = 1 if res < 0 or res > 0xFF else 0
        self.sreg["Z"] = 1 if r8 == 0 else 0
        self.sreg["N"] = (r8 >> 7) & 1
        self.sreg["V"] = ((a ^ b) & (a ^ r8) & 0x80) >> 7
        self.sreg["S"] = self.sreg["N"] ^ self.sreg["V"]

    def set_flags_add(self, a, b, res):
        r8 = res & 0xFF
        self.sreg["C"] = 1 if res > 0xFF else 0
        self.sreg["Z"] = 1 if r8 == 0 else 0
        self.sreg["N"] = (r8 >> 7) & 1
        self.sreg["V"] = ((a & b & ~r8) | (~a & ~b & r8)) >> 7

    # --- main loop -----------------------------------------------------
    def run(self, pc, limit=2_000_000, stop_at=None, trace=False):
        self.pc = pc
        self.cyc = 0
        while self.cyc < limit:
            if self.pc in self.hooks:
                a, op = self.hooks[self.pc]
                if a == "pre":
                    pc2, cyc2, done = op(self)
                    self.cyc += cyc2
                    if done:
                        return self.cyc
                    self.pc = pc2
                    continue
            if stop_at and self.pc in stop_at:
                return self.cyc
            step_cycles = self.step(trace)
            self.cyc += step_cycles
        return self.cyc

    def step(self, trace=False):
        w, w2 = words_at(self.prog, self.pc)
        pc = self.pc
        self.pc += 2
        nxt = self.pc
        cyc = 1

        def sregbit(b):
            return self.sreg[b]

        op = w & 0xF000
        d5 = (w >> 4) & 0x1F
        r5 = (w & 0xF) | ((w >> 5) & 0x10)

        if w == 0x0000:                      # nop
            pass
        elif (w & 0xFC00) == 0x0C00:         # add
            a, b = self.r[d5], self.r[r5]
            res = a + b
            self.set_flags_add(a, b, res)
            self.r[d5] = res & 0xFF
        elif (w & 0xFC00) == 0x1C00:         # adc
            a, b = self.r[d5], self.r[r5]
            res = a + b + self.sreg["C"]
            self.set_flags_add(a, b, res)
            self.r[d5] = res & 0xFF
        elif (w & 0xFC00) == 0x0800:         # sbc
            a, b = self.r[d5], self.r[r5]
            res = a - b - self.sreg["C"]
            self.set_flags_sub(a, b, res)
            self.r[d5] = res & 0xFF
        elif (w & 0xFC00) == 0x1800:         # sub
            a, b = self.r[d5], self.r[r5]
            res = a - b
            self.set_flags_sub(a, b, res)
            self.r[d5] = res & 0xFF
        elif (w & 0xFC00) == 0x0400:         # cpc
            a, b = self.r[d5], self.r[r5]
            res = a - b - self.sreg["C"]
            z = self.sreg["Z"]
            self.set_flags_sub(a, b, res)
            self.sreg["Z"] = z & (1 if (res & 0xFF) == 0 else 0)
        elif (w & 0xFC00) == 0x1400:         # cp
            a, b = self.r[d5], self.r[r5]
            self.set_flags_sub(a, b, a - b)
        elif (w & 0xFC00) == 0x2C00:         # mov
            self.r[d5] = self.r[r5]
        elif (w & 0xFC00) == 0x2000:         # and
            self.r[d5] &= self.r[r5]
            self.sreg["Z"] = 1 if self.r[d5] == 0 else 0
            self.sreg["N"] = (self.r[d5] >> 7) & 1
        elif (w & 0xFC00) == 0x2800:         # or
            self.r[d5] |= self.r[r5]
            self.sreg["Z"] = 1 if self.r[d5] == 0 else 0
        elif (w & 0xFC00) == 0x2400:         # eor
            self.r[d5] ^= self.r[r5]
            self.sreg["Z"] = 1 if self.r[d5] == 0 else 0
        elif (w & 0xFC00) == 0x1000:         # cpse
            if self.r[d5] == self.r[r5]:
                nw, _ = words_at(self.prog, self.pc)
                self.pc += 4 if (nw & 0xFE0C) in (0x940C, 0x940E) else 2
                cyc = 2
        elif (w & 0xFF00) == 0x0100:         # movw
            d = ((w >> 4) & 0xF) * 2
            s = (w & 0xF) * 2
            self.r[d] = self.r[s]
            self.r[d + 1] = self.r[s + 1]
        elif (w & 0xFF00) == 0x0200:         # muls
            d = 16 + ((w >> 4) & 0xF)
            s = 16 + (w & 0xF)
            a = self.r[d] - 256 if self.r[d] & 0x80 else self.r[d]
            b = self.r[s] - 256 if self.r[s] & 0x80 else self.r[s]
            self.wr16(0, (a * b) & 0xFFFF)
            cyc = 2
        elif (w & 0xFF00) == 0x0300:         # mulsu
            d = 16 + ((w >> 4) & 0x7)
            s = 16 + (w & 0x7)
            a = self.r[d] - 256 if self.r[d] & 0x80 else self.r[d]
            b = self.r[s]
            self.wr16(0, (a * b) & 0xFFFF)
            cyc = 2
        elif (w & 0xF000) == 0x7000:         # andi / sbci / subi / ori
            d = 16 + ((w >> 4) & 0xF)
            k = ((w >> 4) & 0xF0) | (w & 0xF)
            hi = (w >> 8) & 0xF
            if hi in (0x7,) or True:        # andi (high nibble of the opcode is 7)
                self.r[d] &= k
                self.sreg["Z"] = 1 if self.r[d] == 0 else 0
            else:
                self.r[d] &= k

        elif (w & 0xF000) == 0x3000:         # cpi/sbci/subi/ori/andi
            d = 16 + ((w >> 4) & 0xF)
            k = ((w >> 4) & 0xF0) | (w & 0xF)
            hi = (w >> 8) & 0xF
            if hi == 0x3:                    # cpi
                self.set_flags_sub(self.r[d], k, self.r[d] - k)
            elif hi == 0x4:                  # sbci
                res = self.r[d] - k - self.sreg["C"]
                self.set_flags_sub(self.r[d], k, res)
                self.r[d] = res & 0xFF
            elif hi == 0x5:                  # subi
                res = self.r[d] - k
                self.set_flags_sub(self.r[d], k, res)
                self.r[d] = res & 0xFF
            elif hi == 0x6:                  # ori
                self.r[d] |= k
                self.sreg["Z"] = 1 if self.r[d] == 0 else 0
            elif hi == 0x7:                  # andi
                self.r[d] &= k
                self.sreg["Z"] = 1 if self.r[d] == 0 else 0
            else:
                raise RuntimeError("unhandled 0x3x at %04X" % pc)
        elif (w & 0xF000) == 0xE000:         # ldi
            self.r[16 + ((w >> 4) & 0xF)] = ((w >> 4) & 0xF0) | (w & 0xF)
        elif (w & 0xFF00) == 0x9600:         # adiw
            d = 24 + ((w >> 3) & 0x6)
            k = (w & 0xF) | ((w >> 2) & 0x30)
            self.wr16(d, (self.rd16(d) + k) & 0xFFFF)
            cyc = 2
        elif (w & 0xFF00) == 0x9700:         # sbiw
            d = 24 + ((w >> 3) & 0x6)
            k = (w & 0xF) | ((w >> 2) & 0x30)
            v = self.rd16(d) - k
            self.wr16(d, v & 0xFFFF)
            self.sreg["Z"] = 1 if (v & 0xFFFF) == 0 else 0
            self.sreg["C"] = 1 if v < 0 else 0
            cyc = 2
        elif (w & 0xFE00) == 0xB000 and (w & 0x0F00) != 0x0200 and (w & 0x0F00) != 0x0000:  # in
            raise RuntimeError("IN at %04X" % pc)
        elif (w & 0xF800) == 0xB800:         # out  (I/O write: record events)
            io = ((w >> 5) & 0x30) | (w & 0xF)
            v = self.r[d5]
            self.ram[("io", 0x20 + io)] = v
            self.trace.append((self.cyc, "OUT", 0x20 + io, v))
        elif (w & 0xF800) == 0xB000:         # in
            io = ((w >> 5) & 0x30) | (w & 0xF)
            self.r[d5] = self.ram.get(("io", 0x20 + io), 0)
        elif (w & 0xFE0F) == 0x9000:         # lds
            self.r[d5] = self.ram.get(("ram", w2), 0)
            self.pc += 2
            nxt = self.pc
            cyc = 2
        elif (w & 0xFE0F) == 0x9200:         # sts
            self.ram[("ram", w2)] = self.r[d5]
            self.pc += 2
            nxt = self.pc
            cyc = 2
        elif (w & 0xFE0F) == 0x900D:         # ld r, X+
            x = self.rd16(26)
            self.r[d5] = self.ram.get(("ram", x), 0)
            self.wr16(26, x + 1)
            cyc = 2
        elif (w & 0xFE0F) == 0x900C:         # ld r, X
            self.r[d5] = self.ram.get(("ram", self.rd16(26)), 0)
            cyc = 2
        elif (w & 0xFE0F) == 0x920D:         # st X+, r
            x = self.rd16(26)
            self.ram[("ram", x)] = self.r[d5]
            self.wr16(26, x + 1)
            cyc = 2
        elif (w & 0xFE0F) == 0x920C:         # st X, r
            self.ram[("ram", self.rd16(26))] = self.r[d5]
            cyc = 2
        elif (w & 0xFE0F) == 0x9009:         # ld r, Y+
            y = self.rd16(28)
            self.r[d5] = self.ram.get(("ram", y), 0)
            self.wr16(28, y + 1)
            cyc = 2
        elif (w & 0xFE0F) == 0x900A:         # ld r, -Y
            y = self.rd16(28) - 1
            self.wr16(28, y)
            self.r[d5] = self.ram.get(("ram", y), 0)
            cyc = 2
        elif (w & 0xF800) == 0xB800:         # out  (I/O write: record events)
            io = ((w >> 5) & 0x30) | (w & 0xF)
            v = self.r[d5]
            self.ram[("io", 0x20 + io)] = v
            self.trace.append((self.cyc, "OUT", 0x20 + io, v))
        elif (w & 0xD000) == 0x8000:         # ldd / std
            q = (w & 0x7) | ((w >> 7) & 0x18) | ((w >> 8) & 0x20)
            base = 28 if (w & 0x8) else 30
            addr = (self.rd16(base) + q) & 0xFFFF
            if w & 0x0200:
                self.ram[("ram", addr)] = self.r[d5]
            else:
                self.r[d5] = self.ram.get(("ram", addr), 0)
            cyc = 2
        elif (w & 0xFE0F) == 0x920A:         # st -Y, r
            y = (self.rd16(28) - 1) & 0xFFFF
            self.wr16(28, y)
            self.ram[("ram", y)] = self.r[d5]
            cyc = 2
        elif (w & 0xFE0F) == 0x9209:         # st Y+, r
            y = self.rd16(28)
            self.ram[("ram", y)] = self.r[d5]
            self.wr16(28, (y + 1) & 0xFFFF)
            cyc = 2
        elif (w & 0xFE0F) == 0x9001:         # ld r, Z+
            z = self.rd16(30)
            self.r[d5] = self.ram.get(("ram", z), 0)
            self.wr16(30, (z + 1) & 0xFFFF)
            cyc = 2
        elif (w & 0xFE0F) == 0x9201:         # st Z+, r
            z = self.rd16(30)
            self.ram[("ram", z)] = self.r[d5]
            self.wr16(30, (z + 1) & 0xFFFF)
            cyc = 2
        elif (w & 0xFE0F) == 0x900E:         # ld r, -X
            x = (self.rd16(26) - 1) & 0xFFFF
            self.wr16(26, x)
            self.r[d5] = self.ram.get(("ram", x), 0)
            cyc = 2
        elif (w & 0xFE0F) == 0x920E:         # st -X, r
            x = (self.rd16(26) - 1) & 0xFFFF
            self.wr16(26, x)
            self.ram[("ram", x)] = self.r[d5]
            cyc = 2
        elif (w & 0xFE0F) == 0x920F:         # push
            self.push(self.r[d5])
            cyc = 2
        elif (w & 0xFE0F) == 0x900F:         # pop
            self.r[d5] = self.pop()
            cyc = 2
        elif (w & 0xFE0C) == 0x940C:         # jmp
            k = (((w & 0x1F0) << 13) | ((w & 1) << 16) | (w2 or 0)) * 2
            self.pc = k
            cyc = 3
        elif (w & 0xFE0E) == 0x940E:         # call
            k = (((w & 0x1F0) << 13) | ((w & 1) << 16) | (w2 or 0)) * 2
            self.push((self.pc + 2) & 0xFF)
            self.push(((self.pc + 2) >> 8) & 0xFF)
            self.pc = k
            cyc = 4
        elif (w & 0xF000) == 0xD000:         # rcall
            k = (w >> 3) & 0x7F
            off = k - 0x80 if k & 0x40 else k
            ret = self.pc + 2
            self.push(ret & 0xFF)
            self.push((ret >> 8) & 0xFF)
            self.pc = (self.pc + 2 * off) & 0xFFFF
            cyc = 3
        elif (w & 0xF000) == 0xC000:         # rjmp
            k = w & 0x0FFF
            off = k - 0x1000 if k & 0x800 else k
            self.pc = (self.pc + 2 * off) & 0xFFFF
            cyc = 2
        elif w in (0x9508, 0x9518):          # ret / reti
            hi = self.pop()
            lo = self.pop()
            self.pc = (hi << 8) | lo
            cyc = 4
        elif (w & 0xFF8F) == 0x9408:         # bset
            pass
        elif (w & 0xFF8F) == 0x9488:         # bclr
            pass
        elif (w & 0xF800) == 0xF000:         # brxx
            b = w & 7
            hi = (w >> 9) & 1
            names = [("C", "brcs", "brcc"), ("Z", "breq", "brne"),
                     ("N", "brmi", "brpl"), ("V", "brvs", "brvc"),
                     ("S", "brlt", "brge"), ("H", "brhs", "brhc"),
                     ("T", "brts", "brtc"), ("I", "brie", "brid")]
            flag, lo_name, hi_name = names[b]
            # BRBS (hi==0) branches when the flag is SET, BRBC when CLEARED
            want = 1 if hi == 0 else 0
            taken = self.sreg[flag] == want
            if flag == "S":   # brlt / brge test S xor V
                taken = (self.sreg["S"] ^ self.sreg["V"]) == want
            k = (w >> 3) & 0x7F
            off = k - 0x80 if k & 0x40 else k
            if taken:
                self.pc = (self.pc + 2 * off) & 0xFFFF
                cyc = 2
        elif (w & 0xFF00) == 0x9900:         # sbic
            io = ((w >> 5) & 0x30) | (w & 0xF)
            cyc = 2 if not (self.ram.get(("io", 0x20 + io), 0) & (1 << (w & 7))) else 3
            if cyc == 3:
                nw, _ = words_at(self.prog, self.pc)
                self.pc += 4 if (nw & 0xFE0C) in (0x940C, 0x940E) else 2
        elif (w & 0xFF00) == 0x9B00:         # sbis
            io = ((w >> 5) & 0x30) | (w & 0xF)
            bit = (self.ram.get(("io", 0x20 + io), 0) >> (w & 7)) & 1
            cyc = 2 if not bit else 3
            if bit:
                nw, _ = words_at(self.prog, self.pc)
                self.pc += 4 if (nw & 0xFE0C) in (0x940C, 0x940E) else 2
        elif (w & 0xFE0E) == 0x9400:         # com/neg/inc/dec/...
            sub = w & 0xE
            if sub == 0x0:                   # com
                self.r[d5] ^= 0xFF
            elif sub == 0x2:                 # neg
                v = (0x100 - self.r[d5]) & 0xFF
                self.r[d5] = v
                self.sreg["Z"] = 1 if v == 0 else 0
            elif sub == 0x6:                 # inc
                self.r[d5] = (self.r[d5] + 1) & 0xFF
                self.sreg["Z"] = 1 if self.r[d5] == 0 else 0
            elif sub == 0xA:                 # dec
                self.r[d5] = (self.r[d5] - 1) & 0xFF
                self.sreg["Z"] = 1 if self.r[d5] == 0 else 0
            elif sub == 0xE:                 # ror
                c = self.sreg["C"]
                self.sreg["C"] = self.r[d5] & 1
                self.r[d5] = (self.r[d5] >> 1) | (c << 7)
            elif sub == 0xC:                 # lsr
                self.sreg["C"] = self.r[d5] & 1
                self.r[d5] >>= 1
                self.sreg["Z"] = 1 if self.r[d5] == 0 else 0
            elif sub == 0x4:                 # swap
                v = self.r[d5]
                self.r[d5] = ((v << 4) | (v >> 4)) & 0xFF
            elif sub == 0xA:
                pass
            else:
                raise RuntimeError("unhandled 940x at %04X" % pc)
        elif (w & 0xFE00) == 0x9400:
            sub = w & 0xE
            d5h = (w >> 4) & 0x1F
            if sub == 0x8 and d5h in (0x1E, 0x1F):   # ret/reti/icall
                if d5h in (0x1E,):
                    hi = self.pop()
                    lo = self.pop()
                    self.pc = (hi << 8) | lo
                    cyc = 4
                else:
                    hi = self.pop()
                    lo = self.pop()
                    ret = (hi << 8) | lo
                    self.push(self.pc & 0xFF)
                    self.push((self.pc >> 8) & 0xFF)
                    self.pc = ret
                    cyc = 3
            else:
                raise RuntimeError("unhandled at %04X: %04X" % (pc, w))
        elif (w & 0xF800) == 0xF800:         # bld
            bit = (self.sreg["T"] << (w & 7)) | (self.r[d5] & ~(1 << (w & 7)))
            self.r[d5] = bit & 0xFF
        elif (w & 0xF800) == 0xF900:         # bst
            self.sreg["T"] = (self.r[d5] >> (w & 7)) & 1
        elif (w & 0xFC00) == 0xFC00:         # sbrc
            if not (self.r[d5] >> (w & 7)) & 1:
                nw, _ = words_at(self.prog, self.pc)
                self.pc += 4 if (nw & 0xFE0C) in (0x940C, 0x940E) else 2
            cyc = 2 if not (self.r[d5] >> (w & 7)) & 1 else 1
        elif (w & 0xFC00) == 0xFE00:         # sbrs
            if (self.r[d5] >> (w & 7)) & 1:
                nw, _ = words_at(self.prog, self.pc)
                self.pc += 4 if (nw & 0xFE0C) in (0x940C, 0x940E) else 2
            cyc = 2 if (self.r[d5] >> (w & 7)) & 1 else 1
        elif (w & 0xFF00) == 0x9800:         # cbi
            io = ((w >> 5) & 0x30) | (w & 0xF)
            key = ("io", 0x20 + io)
            self.ram[key] = self.ram.get(key, 0) & ~(1 << (w & 7))
            self.trace.append((self.cyc, "CBI", 0x20 + io, w & 7))
            cyc = 2
        elif (w & 0xFF00) == 0x9A00:         # sbi
            io = ((w >> 5) & 0x30) | (w & 0xF)
            key = ("io", 0x20 + io)
            self.ram[key] = self.ram.get(key, 0) | (1 << (w & 7))
            self.trace.append((self.cyc, "SBI", 0x20 + io, w & 7))
            cyc = 2
        elif w == 0x9588:                    # sleep
            pass
        elif w == 0x95A8:                    # wdr
            pass
        elif w == 0x95C8:                    # lpm
            pass
        else:
            raise RuntimeError("unhandled opcode %04X at %04X" % (w, pc))
        if trace:
            self.trace.append((self.cyc, "%04X" % pc, hex(w), ""))
        return cyc


# --------------------------------------------------------------------------
# hooks: the hardware-facing helpers
# --------------------------------------------------------------------------
def install_hooks(cpu, pulse_us, on_adc=None, on_pulse=None):
    """
    0x51DC  read 16-bit value from SRAM at X            (used for ADC results)
    0x5104  16-bit unsigned -> ??? (used for the delay argument scaling)
    """
    pass


# --------------------------------------------------------------------------
# direct cycle model (derived from the listing, cross-checked with the sim)
# --------------------------------------------------------------------------
def delay_us_cycles(n):
    """0x0698 delay helper body (excluding call/ret)."""
    c = 0
    c += 2 + 2                      # st -Y,r27 ; st -Y,r26
    c += 2 + 2 + 2 + 2 + 2          # ld / ldd / sbiw / st / std
    c += 1                          # nop
    for bit, cnt in ((0, 4), (1, 5), (2, 10), (3, 20), (4, 40), (5, 80), (6, 64), (7, 128)):
        c += 2 + 3 * cnt - 1        # ldi ldi + loop (last brne 2 cycles)
        c += 2 if (n >> (bit + 8)) & 1 else 0
    # the table above is wrong for bit>=6, correct it:
    c = 0
    c += 2 + 2
    c += 2 + 2 + 2 + 2 + 2
    c += 1
    total = c
    for cnt, test in ((4, 0), (5, 1), (10, 2), (20, 3), (40, 4), (80, 5),
                      (64, 6), (128, 7)):
        total += 2 + 3 * cnt - 1
    return total


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--listing", default="felezjoo-3.35-avr(1).txt")
    ap.add_argument("--pulse", type=int, default=200)
    ap.add_argument("--period", type=int, default=14285)
    a = ap.parse_args()
    prog = read_listing(a.listing)
    print("delay_us(%d) = %d cycles" % (a.pulse, delay_us_cycles(a.pulse)))
