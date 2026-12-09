#!/usr/bin/env python3
"""Compare the x3_reference reconstruction against the original x3 in avr8js."""
import json
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
SIM = HERE.parent / "sim"


def load(name):
    data = json.loads((SIM / name).read_text())
    return {r["name"]: r for r in data["rows"]}


a = load("timing_x3.json")["x3 3.00"]
b = load("timing_x3ref.json")["x3 ref"]

rows = [
    ("pulse width (us)", "pw_us"),
    ("turn-off -> sample1 mean (us)", "off_to_s1_us"),
    ("turn-off -> sample1 min (us)", "off_to_s1_min"),
    ("sample1 -> sample2 (us)", "s1_to_s2_us"),
    ("pulse period (us)", "period_med"),
]

print("=== ACCEPTANCE: original x3 vs x3_reference (+/-1 us) ===")
print(f"{'row':32} {'x3':>10} {'recon':>10} {'delta':>9}  result")
failed = 0
for label, key in rows:
    delta = b[key] - a[key]
    ok = abs(delta) <= 1.0
    if not ok:
        failed += 1
    print(f"{label:32} {a[key]:10.3f} {b[key]:10.3f} {delta:+9.3f}  {'PASS' if ok else 'FAIL'}")

ok_n = (a["samples_per_pulse"] == 7.0 and b["samples_per_pulse"] == 7.0)
if not ok_n:
    failed += 1
print(f"{'samples per pulse':32} {a['samples_per_pulse']:10.1f} {b['samples_per_pulse']:10.1f} {'':>9}  {'PASS' if ok_n else 'FAIL'}")

print(f"\nACCEPTANCE: {'PASS' if failed == 0 else 'FAIL'} ({failed} failing rows)")
sys.exit(0 if failed == 0 else 1)
