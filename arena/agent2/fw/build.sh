#!/bin/sh
# Build the rewrite and export the symbol map used by agent2/sim/cmp_search.js
set -e
cd "$(dirname "$0")"
avr-gcc -mmcu=atmega328p -DF_CPU=20000000UL -DFJ_T0=520 -Os \
    fj_main.c fj_boot.c fj_hw.c fj_lcd_hw.c fj_search.c -lm -o fw.elf
avr-objcopy -O ihex fw.elf fw.hex
avr-size fw.elf
avr-nm -n fw.elf > fw.sym
python3 - <<'PY'
import json, os
want = {'fj_frame':'fj_frame','fj_dbg_sum':'sum','fj_dbg_avg':'avg','s_thr':'thr','s_idx':'idx',
        's_ring':'ring','s_prev':'prev','s_iron':'iron','s_win0':'win0','s_win1':'win1','s_batt':'batt','fj_dbg_stage':'stage'}
addr = {}
for line in open('fw.sym'):
    p = line.split()
    if len(p) == 3 and p[2] in want:
        addr[want[p[2]]] = int(p[0], 16) & 0xFFFF
d = {'elf':'agent2/fw/fw.elf','prog_words':16384,'sram_bytes':2048,'register_space':256,
     'data_section':None,'globals':{},'addr':addr}
out = '../sim/symbols_fw.json'
if not os.path.isdir(os.path.dirname(out)):
    out = 'symbols_fw.json'
json.dump(d, open(out,'w'))
print(json.dumps(addr))
PY
