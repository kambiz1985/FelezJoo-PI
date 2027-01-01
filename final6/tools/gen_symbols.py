#!/usr/bin/env python3
"""gen_symbols.py -- build final6/sim/symbols_fw.json from the linked ELF.

There is no avr-nm in this sandbox, so the host readelf parses the .symtab of
the AVR ELF instead.  Only the handful of symbols the comparison scripts need
are exported (same list as agent2/fw/build.sh).
"""
import json
import re
import subprocess
import sys

WANT = {
    "fj_frame": "fj_frame",
    "fj_dbg_sum": "sum",
    "fj_dbg_avg": "avg",
    "s_thr": "thr",
    "s_idx": "idx",
    "s_ring": "ring",
    "s_prev": "prev",
    "s_iron": "iron",
    "s_win0": "win0",
    "s_win1": "win1",
    "s_batt": "batt",
    "fj_dbg_stage": "stage",
    "s_bar": "bar",
    "fj_glide_entry": "glide",   # the asm glide step inside the frame loop
}

elf = sys.argv[1] if len(sys.argv) > 1 else "final6/hex/x3_335_clone_final.elf"
out = sys.argv[2] if len(sys.argv) > 2 else "final6/sim/symbols_fw.json"

txt = subprocess.run(["readelf", "-sW", elf], capture_output=True, text=True, check=True).stdout
addr = {}
for line in txt.splitlines():
    m = re.match(r"\s*\d+:\s+([0-9a-f]{8})\s+\d+\s+\w+\s+\w+\s+\w+\s+\w+\s+(\S+)", line)
    if not m:
        continue
    value, name = m.group(1), m.group(2)
    # strip the section prefix arabic names sometimes carry; keep plain symbols only
    if name in WANT:
        a = int(value, 16)
        addr[WANT[name]] = (a & 0xFFFF) if a >= 0x800000 else a
data = {
    "elf": elf,
    "prog_words": 16384,
    "sram_bytes": 2048,
    "register_space": 256,
    "data_section": None,
    "globals": {},
    "addr": addr,
}
with open(out, "w") as f:
    json.dump(data, f, indent=1)
print(json.dumps(addr))
missing = [k for k in WANT.values() if k not in addr]
if missing:
    print("MISSING:", missing, file=sys.stderr)
