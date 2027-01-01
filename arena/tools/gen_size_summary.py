#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Generate firmware/v16.19-Opt/size_summary.json from avr-size -B.

Usage:
  AVR_SIZE=avr-size python3 tools/gen_size_summary.py \
      baseline_v16.19:path/to/baseline.elf \
      v16.19P_Full:path/to/full.elf \
      v16.19P_Demo100:path/to/demo.elf \
      firmware/v16.19-Opt/size_summary.json
"""
import json
import os
import subprocess
import sys
from pathlib import Path

AVR_SIZE = os.environ.get('AVR_SIZE', 'avr-size')


def size_of(elf):
    out = subprocess.check_output([AVR_SIZE, '-B', str(elf)], text=True)
    fields = out.splitlines()[1].split()
    text, data, bss = int(fields[0]), int(fields[1]), int(fields[2])
    return {
        'text': text,
        'data': data,
        'bss': bss,
        'flash': text + data,
        'static_ram': data + bss,
    }


def hex_flash_bytes(hex_path):
    """Count bytes in type-00 Intel-HEX records (used for the report)."""
    if not hex_path or not Path(hex_path).is_file():
        return None
    n = 0
    for line in Path(hex_path).read_text(encoding='ascii').splitlines():
        if not line.startswith(':'):
            continue
        b = bytes.fromhex(line[1:])
        if len(b) < 5:
            continue
        cnt, typ = b[0], b[3]
        if typ == 0x00:
            n += cnt
    return n


def main():
    if len(sys.argv) < 3:
        print('usage: gen_size_summary.py NAME:ELF[:HEX] ... OUTPUT.json', file=sys.stderr)
        return 2
    *specs, out = sys.argv[1:]
    result = {}
    for spec in specs:
        parts = spec.split(':')
        if len(parts) not in (2, 3):
            raise SystemExit(f'bad spec {spec!r}; use NAME:ELF[:HEX]')
        name, elf = parts[0], parts[1]
        hex_path = parts[2] if len(parts) == 3 else None
        entry = size_of(elf)
        if hex_path:
            entry['hex_flash_bytes'] = hex_flash_bytes(hex_path)
        result[name] = entry
    Path(out).write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print(f'wrote {out}')
    for k, v in result.items():
        print(f'  {k}: flash={v["flash"]} B, static RAM={v["static_ram"]} B')
    return 0


if __name__ == '__main__':
    sys.exit(main())
