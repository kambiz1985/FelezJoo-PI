#!/usr/bin/env python3
"""Print the x3 3.35 FULL disassembly for byte-address ranges.
Usage: python3 agent2/tools_dump.py 0x2854 0x2aea [0x2b70 0x2d00 ...]"""
import re, sys, os
LST = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                   '..', 'firmware/x3clone/x3_reference/x3_annotated.lst')
lines = open(LST, encoding='utf-8', errors='replace').read().split('\n')
pat = re.compile(r'^\s*([0-9a-f]+):\s')
ins = []
for l in lines:
    m = pat.match(l)
    if m:
        ins.append((int(m.group(1), 16), l))
args = [int(a, 0) for a in sys.argv[1:]]
for i in range(0, len(args), 2):
    print('---- 0x%x .. 0x%x' % (args[i], args[i+1]))
    for v, l in ins:
        if args[i] <= v < args[i+1]:
            print(l)
