#!/usr/bin/env node
/*
 * Small-gold depth comparison for x3 and x3fix builds.
 *
 * Stimulus model is the exponential target used by tools/sim_gold_sweep.js:
 *   sim.stim.tgt = { amp, tau, sign }
 *
 * ASSUMPTIONS (all GUESS unless stated):
 *   - small gold: tau = 8 us
 *   - depth attenuation: amp(d) = 40 * exp(-d / 8 cm)
 *   - depths: 0, 5, 10, 15, 20 cm
 *   - noise: 0.4 ADC count, deterministic xorshift
 *   - flyback: 300 counts, 10 counts/us, 5 us saturation (GUESS, non-clipping)
 *   - tap amplitude: max over the 7 sample slots and 14 phases of
 *     |mean(target-on) - mean(target-off)|; noise floor is the RMS per-slot
 *     sigma with target off.
 *   - v16: 140 pulses per measurement (10 frames), on/off in one boot.
 *   - x3: the original build stops after one 14-phase frame, so the off
 *     baseline is 4 boots with different deterministic RNG seeds and each
 *     depth is one target-on boot.
 *
 * The metric is a raw ADC-count margin, not a calibrated depth in centimetres.
 */
'use strict';
const path = require('path');
const fs = require('fs');
const { FelezSim } = require('./felezsim.js');

const HERE = __dirname;
const ROOT = path.resolve(HERE, '../../..');
const DEPTHS_CM = [0, 5, 10, 15, 20];
const TAU_US = 8;
const A0 = 40;
const L_CM = 8;
const NOISE = 0.4;
const PULSES = 140;
const CYC_PER_US = 20;
const X3_SEEDS = Array.from({ length: 10 }, (_, i) => i + 1);

function eeprom(kind) {
  const base = path.join(HERE, '..', 'x3_reference', `x3_335_eeprom_${kind}`);
  const raw = `${base}.eep`;
  if (fs.existsSync(raw)) return Uint8Array.from(fs.readFileSync(raw));

  /* The repository release artifact is Intel HEX.  Decode it in-memory so
   * this comparison does not require a generated, untracked .eep fixture. */
  const hex = `${base}.hex`;
  const mem = new Uint8Array(1024).fill(0xff);
  let upper = 0;
  let eof = false;
  for (const [index, line0] of fs.readFileSync(hex, 'ascii').split(/\r?\n/).entries()) {
    const line = line0.trim();
    if (!line) continue;
    if (!line.startsWith(':')) throw new Error(`${hex}:${index + 1}: invalid Intel HEX`);
    const rec = Buffer.from(line.slice(1), 'hex');
    if (rec.length < 5 || [...rec].reduce((a, x) => a + x, 0) % 256) {
      throw new Error(`${hex}:${index + 1}: invalid Intel HEX checksum`);
    }
    const count = rec[0];
    const addr = rec.readUInt16BE(1);
    const type = rec[3];
    if (count !== rec.length - 5) throw new Error(`${hex}:${index + 1}: invalid Intel HEX length`);
    if (type === 0) {
      const start = (upper << 16) + addr;
      if (start < 0 || start + count > mem.length) throw new Error(`${hex}:${index + 1}: EEPROM address out of range`);
      mem.set(rec.subarray(4, 4 + count), start);
    } else if (type === 1) {
      eof = true;
    } else if (type === 4) {
      if (count !== 2) throw new Error(`${hex}:${index + 1}: invalid linear address`);
      upper = rec.readUInt16BE(4);
    }
  }
  if (!eof) throw new Error(`${hex}: missing EOF record`);
  return mem;
}
function blank() { return new Uint8Array(1024).fill(0xff); }
function mean(a) { return a.reduce((x, y) => x + y, 0) / a.length; }
function variance(a) { const m = mean(a); return a.reduce((s, x) => s + (x - m) * (x - m), 0) / Math.max(1, a.length - 1); }

const BUILDS = [
  { name: 'x3 FULL', hex: path.join(ROOT, 'FelezJoo_PI_v3_00.hex'), symbols: path.join(HERE, 'symbols_x3.json'), eeprom: eeprom('full'), x3: true, skipDataSeed: true },
  { name: 'x3 clone audited', hex: path.join(HERE, '..', 'build', 'x3clone.hex'), symbols: path.join(HERE, 'symbols_clone.json'), eeprom: eeprom('full'), x3: true, skipDataSeed: true },
  { name: 'v16.18 prev', hex: path.join(HERE, 'prev', 'v16.18_prev.hex'), symbols: path.join(HERE, 'prev', 'symbols_v16.18_prev.json'), eeprom: blank(), x3: false, skipDataSeed: false },
  { name: 'v16.18 new', hex: path.join(ROOT, 'firmware/x3fix/v16.18/FelezJoo_v16.18_x3fix.hex'), symbols: path.join(HERE, 'symbols_v16.18.json'), eeprom: blank(), x3: false, skipDataSeed: false },
  { name: 'v16.21 prev', hex: path.join(HERE, 'prev', 'v16.21_prev.hex'), symbols: path.join(HERE, 'prev', 'symbols_v16.21_prev.json'), eeprom: blank(), x3: false, skipDataSeed: false },
  { name: 'v16.21 new', hex: path.join(ROOT, 'firmware/x3fix/v16.21/FelezJoo_v16.21_x3fix.hex'), symbols: path.join(HERE, 'symbols_v16.21.json'), eeprom: blank(), x3: false, skipDataSeed: false },
];

function makeSim(b, seed) {
  const sim = new FelezSim({ hex: b.hex, symbols: b.symbols, eeprom: b.eeprom, skipDataSeed: b.skipDataSeed });
  if (seed != null) sim.rngState = seed;
  sim.stim.noise = NOISE;
  /* GUESS: non-saturating healthy coil model so the small target is visible
   * in the raw taps (the default 511-count flyback clips ADC0 at 1023). */
  sim.stim.fbAmp = 300;
  sim.stim.fbDecay = 10;
  sim.stim.fbSatUs = 5;
  return sim;
}

function capture(sim) {
  const rec = [];
  const orig = sim.adc.onADCRead.bind(sim.adc);
  sim.adc.onADCRead = (input) => {
    if (input.channel === 0) {
      /* Align the flyback/target to the PB2 turn-off edge for every build.
       * This is the physical coil-off event; Timer1 OCR1B can lead it. */
      let last = null;
      for (const e of sim.pb2Events) if (e.level === 1 && e.cycle <= sim.cpu.cycles) last = e.cycle;
      if (last != null) sim.pulseOffCycle = last;
      rec.push({ c: sim.cpu.cycles, raw: sim.stimSignal() });
    }
    return orig(input);
  };
  return rec;
}

function boot(sim, isX3) {
  for (let t = 0; t < 16000; t += 250) {
    sim.advance(250);
    if (sim.lcdHas('Press OK')) sim.pressKey('OK', 80);
    if (isX3) {
      if (sim.pb2Events.length >= 14) break;
    } else if (sim.g16('s_pub_seq') > 6) break;
  }
  sim.advance(200);
  return isX3 ? sim.pb2Events.length >= 14 : sim.g16('s_pub_seq') > 6;
}

function vectors(sim, rec, startRec) {
  const offs = [];
  for (let i = 0; i < sim.pb2Events.length - 1; i++) {
    if (sim.pb2Events[i].level === 0 && sim.pb2Events[i + 1].level === 1) {
      offs.push(sim.pb2Events[i + 1].cycle);
    }
  }
  const out = [];
  for (const a of offs) {
    const s = rec.filter((e) => e.c >= startRec && e.c >= a && e.c <= a + 160 * CYC_PER_US);
    if (s.length === 7) {
      /* Phase 0 starts at ~1.9 us; each phase adds 1.6 us. */
      const phase = Math.max(0, Math.min(13, Math.round((((s[0].c - a) / CYC_PER_US) - 1.9) / 1.6)));
      out.push({ raw: s.map((e) => e.raw), phase });
    }
  }
  return out;
}

function phaseStats(v, minN) {
  const by = {};
  for (const p of v) (by[p.phase] || (by[p.phase] = [])).push(p.raw);
  const out = {};
  for (const ph of Object.keys(by)) {
    if (by[ph].length < minN) continue;
    const arr = by[ph];
    const m = [], sd = [];
    for (let k = 0; k < 7; k++) {
      const col = arr.map((x) => x[k]);
      m.push(mean(col)); sd.push(Math.sqrt(variance(col)));
    }
    out[ph] = { m, sd, n: arr.length };
  }
  return out;
}

function compare(offS, onS) {
  let tap = 0;
  let diffSum = 0, diffN = 0;
  const tapSums = Array(7).fill(0), tapNs = Array(7).fill(0);
  const ns = [];
  const used = [];
  for (const ph of Object.keys(onS)) {
    if (!offS[ph]) continue;
    used.push(Number(ph));
    for (let k = 0; k < 7; k++) {
      const diff = onS[ph].m[k] - offS[ph].m[k];
      tap = Math.max(tap, Math.abs(diff));
      diffSum += diff; diffN++;
      tapSums[k] += diff; tapNs[k]++;
    }
    for (const x of offS[ph].sd) ns.push(x * x);
  }
  const noise = ns.length ? Math.sqrt(mean(ns)) : NaN;
  return {
    tap, meanTap: diffN ? diffSum / diffN : NaN,
    tapMeans: tapSums.map((v, i) => tapNs[i] ? v / tapNs[i] : NaN),
    noise, margin: tap / Math.max(noise, 1e-9), phases: used.length,
  };
}

function measureV16(sim, rec, target) {
  sim.stim.tgt = target;
  sim.advance(120);
  const start = rec.length;
  sim.advance(2500);  /* >=140 pulses at 70 Hz (14.286 ms period) */
  const v = vectors(sim, rec, start).slice(-PULSES);
  sim.stim.tgt = null;
  return v;
}

function runV16(b) {
  const sim = makeSim(b);
  const rec = capture(sim);
  if (!boot(sim, false)) return { error: 'did not reach frames' };
  sim.advance(200);
  const offV = measureV16(sim, rec, null);
  const offS = phaseStats(offV, 2);
  const rows = [];
  for (const d of DEPTHS_CM) {
    const amp = A0 * Math.exp(-d / L_CM);
    const onV = measureV16(sim, rec, { amp, tau: TAU_US, sign: 1 });
    const onS = phaseStats(onV, 2);
    const c = compare(offS, onS);
    rows.push({ depth_cm: d, amp, tap: c.tap, meanTap: c.meanTap, tapMeans: c.tapMeans, noise: c.noise, margin: c.margin, pulses: onV.length, phases: c.phases });
  }
  return { rows, offPulses: offV.length };
}

function runX3(b) {
  const offV = [];
  for (const seed of X3_SEEDS) {
    const sim = makeSim(b, seed);
    sim.stim.tgt = null;
    const rec = capture(sim);
    if (!boot(sim, true)) return { error: `off seed ${seed} did not emit a frame` };
    offV.push(...vectors(sim, rec, 0));
  }
  const offS = phaseStats(offV, 2);
  const rows = [];
  for (const d of DEPTHS_CM) {
    const amp = A0 * Math.exp(-d / L_CM);
    const onV = [];
    for (const seed of X3_SEEDS) {
      const sim = makeSim(b, seed);
      sim.stim.tgt = { amp, tau: TAU_US, sign: 1 };
      const rec = capture(sim);
      if (!boot(sim, true)) return { error: `on depth ${d} seed ${seed} did not emit a frame` };
      onV.push(...vectors(sim, rec, 0));
    }
    const onS = phaseStats(onV, 2);
    const c = compare(offS, onS);
    rows.push({ depth_cm: d, amp, tap: c.tap, meanTap: c.meanTap, tapMeans: c.tapMeans, noise: c.noise, margin: c.margin, pulses: onV.length, phases: c.phases });
  }
  return { rows, offPulses: offV.length };
}

const results = [];
for (const b of BUILDS) {
  const r = b.x3 ? runX3(b) : runV16(b);
  if (r.error) {
    console.log(`FAIL ${b.name}: ${r.error}`);
    process.exitCode = 1;
    continue;
  }
  results.push({ build: b.name, rows: r.rows });
  console.log(`\n${b.name}  (clean off pulses=${r.offPulses})`);
  console.log('depth_cm  stim_amp  tap_max  tap_mean  noise  margin  phases');
  for (const row of r.rows) {
    console.log(`${String(row.depth_cm).padStart(8)}  ${row.amp.toFixed(2).padStart(8)}  ${row.tap.toFixed(3).padStart(7)}  ${row.meanTap.toFixed(3).padStart(8)}  ${row.noise.toFixed(3).padStart(5)}  ${row.margin.toFixed(2).padStart(6)}  ${String(row.phases).padStart(3)}`);
  }
}

const out = path.join(HERE, 'gold_depth_results.json');
fs.writeFileSync(out, JSON.stringify({
  meta: {
    note: 'Stimulus assumptions are GUESS; tap amplitude is raw ADC counts, not calibrated depth.',
    depths_cm: DEPTHS_CM, tau_us: TAU_US, a0_counts: A0, length_cm: L_CM,
    noise_counts: NOISE, pulses_per_measurement_v16: PULSES,
    x3_off_seeds: X3_SEEDS,
    model: 'sim.stim.tgt = {amp,tau,sign}; amp(d)=A0*exp(-d/L)',
  },
  results,
}, null, 2) + '\n');
console.log(`\nwrote ${out}`);
