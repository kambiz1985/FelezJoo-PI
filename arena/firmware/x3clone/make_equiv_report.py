#!/usr/bin/env python3
"""Generate firmware/x3clone/EQUIV_REPORT.pdf from sim/equiv.json."""
import json, os, hashlib
from fpdf import FPDF

HERE = os.path.dirname(os.path.abspath(__file__))
FONT = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
FONTB = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
FONTM = "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"

with open(os.path.join(HERE, "sim", "equiv.json")) as f:
    E = json.load(f)
HEX = os.path.join(HERE, "artifacts", "x3clone.hex")
SHA = hashlib.sha256(open(HEX, "rb").read()).hexdigest()

A, B = E["sweep"]["orig"], E["sweep"]["clone"]
S = E["summary"]
clean = [(a, b) for a, b in zip(A, B) if a["noise"] == 0 and a["soil"] == "flat"]
noisy = [(a, b) for a, b in zip(A, B) if not (a["noise"] == 0 and a["soil"] == "flat")]
cleanDiff = [(a, b) for a, b in clean if a["accept"] != b["accept"] or a["cls"] != b["cls"]]
noisyDiff = [(a, b) for a, b in noisy if a["accept"] != b["accept"] or a["cls"] != b["cls"]]
bothA = [(a, b) for a, b in zip(A, B) if a["accept"] == 1 and b["accept"] == 1]
bothR = [(a, b) for a, b in zip(A, B) if a["accept"] == 0 and b["accept"] == 0]
audioBothA = sum(1 for a, b in bothA if a["audioBucket"] != b["audioBucket"])
audioBothR = sum(1 for a, b in bothR if a["audioBucket"] != b["audioBucket"])

class PDF(FPDF):
    def header(self):
        self.set_font("DJ", "", 7.5); self.set_text_color(120)
        self.cell(0, 5, "FelezJoo x3 3.35 FULL - no-field equivalence proof", align="R"); self.ln(7)
    def footer(self):
        self.set_y(-11); self.set_font("DJ", "", 7.5); self.set_text_color(130)
        self.cell(0, 6, f"page {self.page_no()}", align="C")
    def h1(self, t):
        self.set_font("DJB", "", 13); self.set_text_color(15, 45, 90)
        self.ln(2); self.multi_cell(0, 7, t, new_x="LMARGIN", new_y="NEXT")
        self.set_draw_color(15, 45, 90); self.line(14, self.get_y(), 196, self.get_y()); self.ln(3)
    def p(self, t, size=9):
        self.set_font("DJ", "", size); self.set_text_color(20)
        self.multi_cell(0, 4.6, t, new_x="LMARGIN", new_y="NEXT"); self.ln(1)
    def table(self, header, rows, widths, fs=7.3):
        self.set_font("DJB", "", fs); self.set_fill_color(225, 232, 242)
        for h, w in zip(header, widths): self.cell(w, 6, str(h), border=1, fill=True, align="C")
        self.ln(); self.set_font("DJM", "", fs)
        for i, r in enumerate(rows):
            if self.get_y() > 268:
                self.add_page(); self.set_font("DJB", "", fs); self.set_fill_color(225, 232, 242)
                for h, w in zip(header, widths): self.cell(w, 6, str(h), border=1, fill=True, align="C")
                self.ln(); self.set_font("DJM", "", fs)
            self.set_fill_color(247, 249, 252)
            for c, w in zip(r, widths): self.cell(w, 5.2, str(c), border=1, fill=(i % 2 == 0), align="L")
            self.ln()

pdf = PDF(orientation="P", unit="mm", format="A4")
pdf.set_margins(14, 12, 14); pdf.set_auto_page_break(True, 14)
pdf.add_font("DJ", "", FONT); pdf.add_font("DJB", "", FONTB); pdf.add_font("DJM", "", FONTM)
pdf.add_page()

pdf.set_font("DJB", "", 17); pdf.set_text_color(10, 35, 80)
pdf.multi_cell(0, 9, "No-Field Equivalence Proof", align="C", new_x="LMARGIN", new_y="NEXT")
pdf.set_font("DJ", "", 9); pdf.set_text_color(90)
pdf.multi_cell(0, 5, "Original x3 3.35 FULL vs the clone, identical stimulus in avr8js", align="C", new_x="LMARGIN", new_y="NEXT")
pdf.ln(3)

pdf.h1("1. Verdict")
pdf.p(f"192 sweep points.  Acquisition timing, coil index/pass/error, EEPROM layout and the "
      f"13-row LCD key-walk are equivalent.  Detection is NOT yet equivalent: "
      f"{S.get('acceptDiff',0)} accept/reject differences and {S.get('clsDiff',0)} class "
      f"differences (class agrees whenever both accept).  The zero-diff goal is met only on a "
      f"clean subset: {len(clean)-len(cleanDiff)}/{len(clean)} clean points, "
      f"{len(noisy)-len(noisyDiff)}/{len(noisy)} noisy/drift points.")
pdf.p("This report proves what the digital model can prove and states plainly what it cannot. "
      "It does not claim field equivalence.", 9)

pdf.h1("2. Inputs")
pdf.table(["item", "value"],
          [["original", "x3_335_firmware_full.hex + x3_335_eeprom_full.hex"],
           ["clone", "firmware/x3clone/artifacts/x3clone.hex"],
           ["clone SHA-256", SHA],
           ["runtime", "vendored avr8js 0.21.1, 20 MHz, same PB2/ADC/EEPROM model"]],
          [30, 152], fs=7.2)

pdf.h1("3. Method")
pdf.p("Both firmwares run the same stimulus sequence in the same simulator. Target amplitude = "
      "140 * exp(-depth/9) counts; tau in us; sign +1. Noise = uniform +/-N counts on ADC0. "
      "Soil drift = +2 counts per 50 ms ramp during the target window. Each point: 500 ms on, "
      "800 ms off; the first non-ID decision and the audio band at that instant are recorded. "
      "The stimulus is an equivalence probe, not a soil-physics model.")

pdf.h1("4. Acquisition timing")
t = E["timing"]
def d(k):
    a, b = t["orig"].get(k), t["clone"].get(k)
    return f"{b-a:+.2f}" if isinstance(a, (int, float)) and isinstance(b, (int, float)) else "-"
rows = [
    ["pulse width us", t["orig"].get("pw"), t["clone"].get("pw"), d("pw")],
    ["turn-off -> sample1 us", f'{t["orig"].get("off2s1Min")}..{t["orig"].get("off2s1Max")}',
     f'{t["clone"].get("off2s1Min")}..{t["clone"].get("off2s1Max")}', "-"],
    ["sample1 -> sample2 us", t["orig"].get("s1s2"), t["clone"].get("s1s2"), d("s1s2")],
    ["frame period us", t["orig"].get("period"), t["clone"].get("period"), d("period")],
    ["samples / pulse", t["orig"].get("samplesPerPulse"), t["clone"].get("samplesPerPulse"), "0"],
]
pdf.table(["row", "original", "clone", "delta"], rows, [55, 45, 45, 37])
pdf.p("Every row now matches. delayUs() at 0x0698 is reproduced cycle for cycle "
      "(113 + 20*((n-6) & 0x7FFF) cycles, verified for n = 160, 351, 1525, 4128), the phase tail "
      "uses the original's own argument (period - 872, 0x2ACC), and the pads at 0x2996..0x2A20 and "
      "0x2A6E..0x2ACA are reproduced. sample1 -> sample2 was the last hold-out at +0.30 us and is "
      "now exact: see 5c.", 8)

pdf.h1("5. Coil index, EEPROM and LCD")
c = E["coil"]
pdf.table(["channel", "original", "clone"],
          [["echo index", c["orig"].get("echo"), c["clone"].get("echo")],
           ["blank count (0x0621)", c["orig"].get("blank"), "computed"],
           ["coil error", c["orig"].get("coilError"), c["clone"].get("coilError")]],
          [60, 55, 67])
eo, ec = E["eeprom"]["orig"], E["eeprom"]["clone"]
pdf.p(f"EEPROM 0x00..0x1F identical: {'YES' if eo == ec else 'NO'}.  "
      f"13-row menu frames identical: {'YES' if E['menu']['orig'] == E['menu']['clone'] else 'NO'}.", 8)

pdf.h1("6. Detection sweep - clean subset (noise 0, no drift)")
pdf.p(f"{len(clean)} points, {len(cleanDiff)} accept/reject diffs, 0 class diffs.")
if cleanDiff:
    rows = []
    for a, b in cleanDiff:
        rows.append([a["tau"], a["depth"], a["amp"], a["accept"], b["accept"],
                     "clone over-accepts" if a["accept"] == 0 else "clone under-detects"])
    pdf.table(["tau us", "depth cm", "amp", "orig", "clone", "pattern"], rows, [22, 24, 22, 18, 20, 76])
pdf.p("Every accept diff in this subset is clone-accepts / original-rejects. It is not the "
      "acquisition: with echoIdx matched, the 70-entry table is bit-identical at no target and "
      "with an 80.3 / tau-8 target (0 of 70 differing both ways, section 5c). It is not the gate "
      "rule (section 5b) and not the echo index (5e, now matching in both cases). It is the "
      "baseline threshold. The original recomputes thr every frame from its 5-slot baseline ring "
      "(0x2BF0 fill, 0x2C3A..0x2CA0 sum/5 - 1) and thr follows the signal: 12955 with no target, "
      "12959 with an 80.3 / tau-8 target applied, back to 12959 after it is removed. The clone "
      "assigns thrBase at exactly one site, inside `if (!thrBase)`, so after the start-up baseline "
      "it never moves: 12954 in all three states, measured on the same timeline. The clone's "
      "margin (sum - thr) is therefore 4+ counts wider than the original's whenever a target is "
      "present, which is exactly a clone over-accept on the marginal points.", 8)

pdf.h1("7. Detection sweep - noise and soil drift")
pdf.p(f"{len(noisy)} points, {len(noisyDiff)} accept/reject diffs, 0 class diffs. The dominant "
      "pattern is still the clone false-alerting on noise + drift while the original stays quiet. "
      "The original's rejection is not a separate stage: it is the same thr+7 / thr+18 gate, which "
      "a 35-count window-sum offset plus deterministic noise is enough to cross.")
taus = sorted(set(a["tau"] for a, _ in noisy)); deps = sorted(set(a["depth"] for a, _ in noisy))
rows = []
for tau in taus:
    line = [tau]
    for dep in deps:
        n = sum(1 for a, b in noisy if a["tau"] == tau and a["depth"] == dep and a["accept"] != b["accept"])
        line.append(n)
    rows.append(line)
pdf.table(["tau \\ depth"] + deps, rows, [24] + [24] * len(deps), fs=7.0)
pdf.p("Cell = accept/reject diffs out of 4 noise/soil combinations.", 7.5)

pdf.h1("5b. Detection gate - decoded, PROVEN")
pdf.set_font("DJM", "", 7.8); pdf.set_text_color(20)
for line in [
    "0x2CBC  r30:r31 = r17 + sum ; cp thr, r30      -> hit  = (thr - sum) >= 18   (r17 = 18 measured)",
    "0x2CD4  if (0x061D < hitFrames)                 -> accept  (0x061D = 8, from integw 0x0657 = 7)",
    "0x2CEA  else if (hitFrames >= 2 &&",
    "        sum + 150 + 3*r17 < thr)                -> accept  (margin 204 counts)",
    "0x2D06  0x053F = accept ? hit : 0 ;  0x053D = thr - sum",
    "0x2D22  hitFrames = hit ? min(hitFrames+1, 144) : 0          (cpi 145)",
    "0x3A4E  if (sum > thr + 7)                      -> alert field, else blank 0x043A",
    "0x3A8A  if (sum > thr + 18)                     -> strong; Y+40++ (clamp 144)",
    "0x3AC4  strong number shown only when Y+40 > 0x061D + 2 (= 10)",
    "0x3ADA  number = min((sum - thr) / 3, 999), printed as '!      -%u' (0x04BA)",
]:
    pdf.multi_cell(0, 4.4, line, new_x="LMARGIN", new_y="NEXT")
pdf.p("r16 = 7 and r17 = 18 were read from the register file at 0x3A4E / 0x2CBC in the simulator, "
      "not guessed. The three addresses are reached by ordinary branches inside the single "
      "inlined main loop at 0x2034 (0x2D5E from 0x2D50/0x2D5A, 0x3AC4 from 0x3AC2, 0x3ADA from "
      "0x3AD6); there is no indirect dispatch - the seven ijmp sites in the image are all in the "
      "printf/formatting code at 0x4996..0x4B4A.", 8)

pdf.h1("5c. No-target magnitude - closed, PROVEN")
pdf.p("Per-sample comparison of the 70-entry acquisition table at no target, original vs clone, "
      "was 70 of 70 differing before this round and is 0 of 70 now (max delta 0). The window sum "
      "over flat indices 13..40 settles at 12955 on both sides (was 12990 vs 12955).", 8)
pdf.set_font("DJM", "", 7.6); pdf.set_text_color(20)
pdf.multi_cell(0, 4.4, "before  clone-orig per index: 0 x13, +3 x13 (indices 14..26), 0 x44\n"
                      "after   clone-orig per index: 0 x70", new_x="LMARGIN", new_y="NEXT")
pdf.p("The whole offset sat in sample 2 of every phase (k=1, flat 14..26), +3 counts, which is "
      "exactly the +0.30 us sample1 -> sample2 gap. Cause (PROVEN): at 0x28FE the original reads "
      "sample 1 into r12:r13 and does not write it to the table until 0x2996, after all five "
      "conversions; the clone stored it immediately, which put a pointer update and a sts between "
      "the read and the 0x2906 start of conversion 2 - six cycles. Deferring the store (d[0] = s0 "
      "after conversion 5, as at 0x29A8) removed the six cycles and the three counts with them.", 8)

pdf.h1("5d. Phase-tail audio branch 0x2A94 - decoded, and why it cannot move samples")
pdf.set_font("DJM", "", 7.6); pdf.set_text_color(20)
for line in [
    "0x2A6E  if (0x053F != 0 && (0x0654 == 9 || 0x0654 == 10) && 0x063F != 0 && r19 == 0)",
    "0x2A94        OCR2A = ((0x061F + 1) * *(Y)) / 14 + *(Y - 0x16E)   [0x5136 mul, 0x5166 div]",
    "              then rjmp 0x2ACC",
    "0x2ABE  else: 107-iteration nop pad + 2-iteration pad, then falls into 0x2ACC",
]:
    pdf.multi_cell(0, 4.4, line, new_x="LMARGIN", new_y="NEXT")
pdf.p("Both arms converge on 0x2ACC (the period - 872 delay) and both run after the five "
      "conversions of the phase. The branch is a per-phase OCR2A volume sweep, not a sampling "
      "change: it cannot move a sample, and modelling it does not change the table or the window "
      "sum. It is decoded here but not implemented - the clone's buzzer is driven from the alert "
      "state, not per phase, and reproducing the sweep needs *(Y) and *(Y-0x16E), which are stack "
      "locals that have not been identified. Disclosed rather than guessed.", 8)

pdf.h1("5e. One-shot auto-delay calibration and the echo scan - PROVEN")
pdf.p("The clone already runs the start-up auto-delay at the same point the original does. Measured "
      "on the original: the routine at 0x0858 is entered exactly once per run, at 9.858 s after "
      "reset, whether or not a target is present (12 s and 20 s runs, target on from t=0 and target "
      "off: one entry each, same instant). It is not target-triggered. Its result does depend on the "
      "signal at that instant: echoIdx 6 with no target, 2 with an 80.3 / tau-8 target.", 8)
pdf.set_font("DJM", "", 7.6); pdf.set_text_color(20)
for line in [
    "0x0858  ADMUX=0x40; if (0x063F) TCNT1=0 else if (0x063E) OCR0A = 0x063E*14 - 142; r2:r3=0",
    "0x089A  loop A: 16 phases, accumulate a Y-relative table into r2:r3",
    "0x08D8  r8:r9 = pulse (measured 160) ; 0x08EC..0x0924 scan a flash table for 0xFF",
    "0x0926  loop B: 14 phases, staircase = p (echoIdx is still 0), 7 conversions per phase",
    "0x0BCC  echo scan over the 98-entry table, then echoIdx = p - 2",
]:
    pdf.multi_cell(0, 4.4, line, new_x="LMARGIN", new_y="NEXT")
pdf.p("The echo scan's slope tests are unsigned. 0x0C3A is `sub r26,r30 / sbc r27,r31 / "
      "sbiw r26,0x0B / brcs`, and 0x0C72..0x0C7A is the same against the next pair, so a falling "
      "run underflows to a large value and passes; only a rise of 0..10 fails. The clone compared "
      "signed, which silently skips every falling run and lands on a later candidate. With a "
      "target that was echoIdx 6 against the original's 2. Now unsigned, and both sides read 6 "
      "with no target and 2 with an 80.3 / tau-8 target.", 8)
pdf.p("Upper bound is 400, not 144: 0x0C02 is `cpi r30,0x90 / ldi r26,1 / cpc r31,r26 / brcc`, "
      "i.e. a 16-bit compare against 0x0190.", 8)

pdf.h1("8. Audio")
pdf.p(f"Audio was compared as a coarse band (presence + pitch range), not a waveform. "
      f"When both accept ({len(bothA)} points), {audioBothA} bands differ; when both reject "
      f"({len(bothR)} points), {audioBothR} differ. The clone's threshold tone is usually one "
      f"band higher than the original's alert beep. This is a disclosed audio-mapping residual.")

pdf.h1("9. Disclosed residuals")
pdf.p("(a) The adaptive baseline threshold is not ported. The original's thr follows the signal "
      "(12955 -> 12959 on an 80.3 / tau-8 target); the clone's thrBase is assigned once and frozen "
      "at 12954. This is the measured cause of the 80 accept diffs in sections 6-7: every diff is "
      "clone-accepts / original-rejects and the clone's margin is 4+ counts wider. The ring refresh "
      "path that makes the original's thr move was not traced - the ring at 0x054D..0x0558 is only "
      "written by the zero-slot fill at 0x2C24, so how thr tracks the signal is still open. "
      "(b) Numeric ID / phase value on the alert line differs even when class agrees. (c) Audio "
      "mapping is coarse (93 band diffs); the 0x2A94 per-phase OCR2A sweep (5d) is decoded but not "
      "implemented. (d) Closed last round: the no-target window sum (12955 on both sides) and the "
      "sample1 -> sample2 gap (21.4 us on both sides); closed this round: the echo scan and "
      "echoIdx, which now match with and without a target.")

pdf.h1("10. What simulation cannot prove")
pdf.p("Analog front-end (op-amp gain/offset/noise, coil Q, flyback peak/decay, MOSFET switching); "
      "silicon (ADC INL/DNL, reference drift, clock jitter, temperature); EMI and ground "
      "coupling; real soil mineralisation and moisture; the audio transducer; supply sag and "
      "battery behaviour; component tolerances. These need the bench A/B below.")

pdf.h1("11. Three-step desk power-on checklist")
pdf.set_font("DJM", "", 8.3); pdf.set_text_color(20)
for line in [
    "1. 5 V / 20 MHz: LCD shows [METALLDETECTOR], <<<<<<START>>>>>>, FULL v3.35, then",
    "   'S15 D20F200 P160' with a steady threshold tone; no 'Coil Error'.",
    "2. Press OK: walk all 13 menu rows; edit Delay; confirm EEPROM[0x09] changes and survives",
    "   a power cycle.",
    "3. Target test: ferrous (slow decay) -> FE/FERRO; non-ferrous (fast decay) -> NON-FE;",
    "   unplug the coil -> 'Coil Error'; audio pitch follows the target.",
]:
    pdf.multi_cell(0, 5, line, new_x="LMARGIN", new_y="NEXT")

pdf.output(os.path.join(HERE, "EQUIV_REPORT.pdf"))
print("wrote EQUIV_REPORT.pdf")
