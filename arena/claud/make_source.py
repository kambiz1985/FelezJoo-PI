#!/usr/bin/env python3
"""Turn the original x3 3.35 FULL hex into labelled AVR assembly and verify it.
Run from the claud/ folder:  python3 make_source.py
Needs gcc-avr and binutils-avr. Reads the repo only; writes to claud/build/."""
import hashlib, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, "..", "firmware/x3clone/x3_reference/x3_335_firmware_full.hex")
OUT = os.path.join(HERE, "build")
os.makedirs(OUT, exist_ok=True)
p = lambda n: os.path.join(OUT, n)
run = lambda *a: subprocess.run(a, check=True, capture_output=True, text=True).stdout

run("avr-objcopy", "-I", "ihex", "-O", "binary", SRC, p("orig.bin"))
orig = open(p("orig.bin"), "rb").read()
dis = run("avr-objdump", "-b", "binary", "-m", "avr:5", "-D", "-z", p("orig.bin"))

insns = []
for line in dis.splitlines():
    m = re.match(r"\s*([0-9a-f]+):\t([0-9a-f ]+?)\s*\t(.*)", line)
    if m:
        insns.append((int(m[1], 16), len(m[2].split()), m[3].split(";")[0].strip(), line))
starts = {a for a, *_ in insns}

def raw(addr, size):
    words = [orig[i] | orig[i + 1] << 8 for i in range(addr, addr + size, 2)]
    return ".word " + ", ".join("0x%04x" % w for w in words)

def target(addr, text, line):
    op = text.split()[0]
    if op in ("jmp", "call"):
        t = int(text.split()[1], 16)
    elif op in ("rjmp", "rcall") or op.startswith("br") and op != "break":
        off = re.search(r"\.([+-]\d+)", text)
        if not off:
            return None
        t = addr + 2 + int(off[1])
    else:
        return None
    return t if t in starts else -1

body, labels = [], set()
for addr, size, text, line in insns:
    t = target(addr, text, line)
    if t == -1 or text.startswith(".word") or "?" in text:
        asm = raw(addr, size)
    elif t is not None:
        labels.add(t)
        ops = text.split(None, 1)[1]
        first = ops.split(",")[0] + ", " if "," in ops else ""
        asm = "%s %sL_%04X" % (text.split()[0], first, t)
    else:
        asm = text
    body.append([addr, size, asm])

def emit():
    with open(p("x3_335.S"), "w") as f:
        f.write('.section .text\n.global __start\n__start:\n')
        for addr, size, asm in body:
            if addr in labels:
                f.write("L_%04X:\n" % addr)
            f.write("    %s\n" % asm)

def build():
    run("avr-gcc", "-mmcu=atmega328p", "-nostartfiles", "-nostdlib",
        p("x3_335.S"), "-o", p("x3_335.elf"))
    run("avr-objcopy", "-O", "binary", p("x3_335.elf"), p("new.bin"))
    run("avr-objcopy", "-O", "ihex", p("x3_335.elf"), p("x3_335_rebuilt.hex"))
    return open(p("new.bin"), "rb").read()

# Any line the assembler encodes differently is kept as raw words.
for attempt in range(5):
    emit()
    new = build()
    bad = [r for r in body if new[r[0]:r[0] + r[1]] != orig[r[0]:r[0] + r[1]]]
    if len(new) == len(orig) and not bad:
        break
    for r in bad:
        r[2] = raw(r[0], r[1])

if new != orig:
    sys.exit("FAIL: rebuilt image differs from the original")
n_raw = sum(r[2].startswith(".word") for r in body)
print("OK: byte-identical, %d bytes" % len(new))
print("sha256", hashlib.sha256(new).hexdigest())
print("instructions %d, kept as raw words %d, labels %d" % (len(body), n_raw, len(labels)))
