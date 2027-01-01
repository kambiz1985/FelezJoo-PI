#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Generate the Demo100 EEPROM install token Intel-HEX file.

The firmware refuses to create a fresh license unless address DEMO_INST_ADDR
contains DEMO_INST_MAGIC.  This marker is written only when the IC is
programmed (flash HEX + this .eep).  A plain EEPROM erase leaves 0xFFFF and
therefore locks the unit permanently.
"""
import sys

DEMO_INST_ADDR = 950          # 0x03B6
DEMO_INST_MAGIC = 0x5A3C     # little-endian bytes 3C 5A


def ihex_record(addr, data):
    if len(data) > 255:
        raise ValueError('record too long')
    rec = [len(data), (addr >> 8) & 0xFF, addr & 0xFF, 0] + list(data)
    chk = (-sum(rec)) & 0xFF
    rec.append(chk)
    return ':' + ''.join(f'{b:02X}' for b in rec)


def main():
    if len(sys.argv) != 2:
        print('usage: gen_demo_eep.py <output.eep>', file=sys.stderr)
        return 2
    low = DEMO_INST_MAGIC & 0xFF
    high = (DEMO_INST_MAGIC >> 8) & 0xFF
    text = ihex_record(DEMO_INST_ADDR, [low, high]) + '\n' + ':00000001FF\n'
    with open(sys.argv[1], 'w', encoding='ascii') as f:
        f.write(text)
    print(f'wrote {sys.argv[1]}: token 0x{DEMO_INST_MAGIC:04X} @ EEPROM byte {DEMO_INST_ADDR}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
