#!/bin/sh
# Rebuild the reconstruction, run original x3 and x3_reference in avr8js,
# and check every timing row against +/-1 us.
set -eu
cd "$(dirname "$0")"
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
