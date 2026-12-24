#!/usr/bin/env bash
# Rebuild the reconstruction, run original x3 and x3_reference in avr8js,
# and check every timing row against +/-1 us.
set -euo pipefail
cd "$(dirname "$0")"

# The repository stores EEPROM images as Intel HEX. The legacy timing harness
# consumes raw 1024-byte .eep files, so create compatibility artifacts locally
# and remove them on every exit. Do not check generated binaries into Git.
cleanup() {
  rm -f eeprom_x3_335_full.eep eeprom_x3_335_demo.eep
}
trap cleanup EXIT HUP INT TERM

convert_eeprom() {
  python3 - "$1" "$2" <<'PY'
import sys

src, dst = sys.argv[1:]
mem = bytearray([0xFF] * 1024)
upper = 0
eof = False

for lineno, line in enumerate(open(src, encoding="ascii"), 1):
    line = line.strip()
    if not line:
        continue
    if not line.startswith(":"):
        raise SystemExit(f"{src}:{lineno}: invalid Intel HEX record")
    try:
        rec = bytes.fromhex(line[1:])
    except ValueError as exc:
        raise SystemExit(f"{src}:{lineno}: invalid Intel HEX: {exc}")
    if len(rec) < 5 or sum(rec) & 0xFF:
        raise SystemExit(f"{src}:{lineno}: invalid Intel HEX checksum")
    count, addr, kind = rec[0], int.from_bytes(rec[1:3], "big"), rec[3]
    if count != len(rec) - 5:
        raise SystemExit(f"{src}:{lineno}: invalid Intel HEX length")
    payload = rec[4:4 + count]
    if kind == 0:
        start = (upper << 16) + addr
        end = start + count
        if start < 0 or end > len(mem):
            raise SystemExit(f"{src}:{lineno}: EEPROM address outside 0..0x3ff")
        mem[start:end] = payload
    elif kind == 1:
        eof = True
    elif kind == 4:
        if count != 2:
            raise SystemExit(f"{src}:{lineno}: invalid extended linear address")
        upper = int.from_bytes(payload, "big")
    elif kind not in (2, 3, 5):
        raise SystemExit(f"{src}:{lineno}: unsupported Intel HEX record type {kind}")

if not eof:
    raise SystemExit(f"{src}: missing EOF record")
with open(dst, "wb") as out:
    out.write(mem)
PY
}

convert_eeprom x3_335_eeprom_full.hex eeprom_x3_335_full.eep
convert_eeprom x3_335_eeprom_demo.hex eeprom_x3_335_demo.eep
make
{
  echo "=== original x3 3.00 ==="
  node ../sim/timing.js --only "x3 3.00" --json ../sim/timing_x3.json
  echo
  echo "=== x3_reference reconstruction ==="
  node ../sim/timing.js --only "x3 ref" --json ../sim/timing_x3ref.json
  echo
  python3 acceptance.py
} 2>&1 | tee ../sim/calibration.txt
status=${PIPESTATUS[0]}
exit "$status"
