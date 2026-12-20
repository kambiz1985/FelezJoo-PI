#!/usr/bin/env node
/*
 * x3 timing verification on the vendored avr8js 0.21.1 runtime.
 *
 * Boots the real HEX at 20 MHz with Timer0/1/2, GPIO B/C/D, ADC (free-running
 * ADATE chaining + ADIF write-1-to-clear) and EEPROM.  Logs PB2 (TX gate)
 * transitions, ADC conversion-start (S&H) and ADCL-read events with exact
 * CPU cycle timestamps, then reports:
 *   - pulse width (PB2 low)
 *   - gate turn-off -> first signal sample
 *   - first -> second signal sample
 *   - pulse period
 *   - samples per pulse
 *
 * Usage:
 *   node timing.js [--only x3|v16.18|...] [--json out.json]
 *
 * Writable output is confined to firmware/x3fix/sim/.
 */
'use strict';
const fs = require('fs');
const path = require('path');
const { FelezSim } = require('./felezsim.js');

const HERE = __dirname;
const ROOT = path.resolve(HERE, '../../..');
const CYC_PER_US = 20;

function firstExisting(list) {
  for (const p of list) if (fs.existsSync(p)) return p;
  return null;
}

function x3Eeprom() {
  const e = new Uint8Array(1024).fill(0xff);
  const w = (a, v) => { e[a] = v & 0xff; e[a + 1] = (v >> 8) & 0xff; };
  w(0x00, 70);        // Frequency 70 Hz
  w(0x02, 200);       // Pulse width 200 us
  w(0x04, 0x07df);    // factory/default marker
  e[0x06] = 5; e[0x07] = 5; e[0x09] = 44; e[0x0a] = 8; e[0x0b] = 50; e[0x0f] = 10;
  return e;
}

function v16Eeprom() {
  /* Blank EEPROM => settings_defaults() applies the EEPROM-true defaults. */
  return new Uint8Array(1024).fill(0xff);
}

function realEeprom(kind) {
  const file = path.join(HERE, '..', 'x3_reference', `eeprom_x3_335_${kind}.eep`);
  const b = fs.readFileSync(file);
  if (b.length !== 1024) throw new Error(`${file}: expected 1024 bytes, got ${b.length}`);
  return Uint8Array.from(b);
}

const X3STIM = {
  fbSatUs: +(process.env.X3_FB_SAT || 10),
  fbAmp: +(process.env.X3_FB_AMP || 400),
  fbDecay: +(process.env.X3_FB_DECAY || 10),
  fbSign: +(process.env.X3_FB_SIGN || -1),
};

const BUILDS = [
  {
    name: 'clone',
    x3: true,
    hex: path.join(HERE, '..', 'build', 'x3clone.hex'),
    symbols: path.join(HERE, 'symbols_clone.json'),
    eeprom: realEeprom('full'),
    skipDataSeed: false,
    bootMs: 12000,
    stim: X3STIM,
  },
  {
    name: 'x3 3.35 FULL',
    x3: true,
    hex: path.join(HERE, '..', 'x3_reference', 'x3_335_firmware_full.hex'),
    symbols: path.join(HERE, 'symbols_x3.json'),
    eeprom: realEeprom('full'),
    skipDataSeed: true,
    bootMs: 12000,
    stim: X3STIM,
  },
  {
    name: 'x3 3.35 DEMO',
    x3: true,
    hex: path.join(HERE, '..', 'x3_reference', 'x3_335_firmware_demo.hex'),
    symbols: path.join(HERE, 'symbols_x3.json'),
    eeprom: realEeprom('demo'),
    skipDataSeed: true,
    bootMs: 12000,
    stim: X3STIM,
  },
  {
    name: 'x3 3.00',
    x3: true,
    hex: path.join(ROOT, 'FelezJoo_PI_v3_00.hex'),
    symbols: path.join(HERE, 'symbols_x3.json'),
    eeprom: x3Eeprom(),
    skipDataSeed: true,
    bootMs: 12000,
  },
  {
    name: 'x3 3.00 + FULL EEPROM',
    x3: true,
    hex: path.join(ROOT, 'FelezJoo_PI_v3_00.hex'),
    symbols: path.join(HERE, 'symbols_x3.json'),
    eeprom: realEeprom('full'),
    skipDataSeed: true,
    bootMs: 12000,
  },
  {
    name: 'x3 3.00 + DEMO EEPROM',
    x3: true,
    hex: path.join(ROOT, 'FelezJoo_PI_v3_00.hex'),
    symbols: path.join(HERE, 'symbols_x3.json'),
    eeprom: realEeprom('demo'),
    skipDataSeed: true,
    bootMs: 12000,
  },
  {
    name: 'x3 ref',
    x3: false,
    raw: true,
    hex: path.join(HERE, 'x3_ref_recon.hex'),
    symbols: path.join(HERE, 'symbols_x3.json'),
    eeprom: x3Eeprom(),
    skipDataSeed: true,
    bootMs: 1200,
  },
  {
    name: 'x3 recon',
    x3: false,
    raw: true,
    hex: path.join(HERE, 'x3_recon.hex'),
    symbols: path.join(HERE, 'symbols_x3.json'),
    eeprom: x3Eeprom(),
    skipDataSeed: true,
    bootMs: 1200,
  },
  ...[
    ['v16.18', 'v16.18/FelezJoo_v16.18', 'FelezJoo_v16.18'],
    ['v16.19', 'v16.19/FelezJoo_v16.19', 'FelezJoo_v16.19'],
    ['v16.19-Opt', 'v16.19-Opt/FelezJoo_v16.19_Opt', 'FelezJoo_v16.19_Opt'],
    ['v16.20', 'v16.20/FelezJoo_v16.20', 'FelezJoo_v16.20'],
    ['v16.21', 'v16.21/FelezJoo_v16.21', 'FelezJoo_v16.21'],
  ].map(([name, dir, base]) => ({
    name,
    x3: false,
    hex: firstExisting([
      path.join(ROOT, 'firmware/x3fix', dir + '_x3fix.hex'),
      path.join(ROOT, 'firmware/x3fix', dir + '.hex'),
      path.join('/tmp/x3build', base + '.hex'),
    ]),
    symbols: path.join(HERE, `symbols_${name}.json`),
    eeprom: v16Eeprom(),
    skipDataSeed: false,
    bootMs: 9000,
  })),
  {
    name: 'v16.18 prev',
    x3: false,
    hex: path.join(HERE, 'prev', 'v16.18_prev.hex'),
    symbols: path.join(HERE, 'prev', 'symbols_v16.18_prev.json'),
    eeprom: v16Eeprom(),
    skipDataSeed: false,
    bootMs: 9000,
  },
  {
    name: 'v16.21 prev',
    x3: false,
    hex: path.join(HERE, 'prev', 'v16.21_prev.hex'),
    symbols: path.join(HERE, 'prev', 'symbols_v16.21_prev.json'),
    eeprom: v16Eeprom(),
    skipDataSeed: false,
    bootMs: 9000,
  },
];

function mean(a) { return a.length ? a.reduce((x, y) => x + y, 0) / a.length : NaN; }
function median(a) {
  if (!a.length) return NaN;
  const b = [...a].sort((x, y) => x - y);
  const m = b.length >> 1;
  return (b.length & 1) ? b[m] : (b[m - 1] + b[m]) / 2;
}
function std(a) {
  if (a.length < 2) return 0;
  const m = mean(a);
  return Math.sqrt(a.reduce((s, x) => s + (x - m) * (x - m), 0) / (a.length - 1));
}

function analyze(sim) {
  const edges = sim.pb2Events;
  const starts = sim.adcStarts.filter((e) => e.ch === 0);
  const pulses = [];
  // only the tail keeps this cheap
  const e0 = Math.max(0, edges.length - 80);
  for (let i = e0; i < edges.length - 1; i++) {
    if (edges[i].level !== 0 || edges[i + 1].level !== 1) continue;
    const low = edges[i], high = edges[i + 1];
    let nextLow = null;
    for (let j = i + 2; j < edges.length; j++) {
      if (edges[j].level === 0) { nextLow = edges[j]; break; }
    }
    if (!nextLow) continue;
    const off = high.cycle;
    const windowEnd = off + 160 * CYC_PER_US;   /* 7-sample burst ends <=151 us */
    const s = starts.filter((e) => e.cycle >= off && e.cycle <= windowEnd);
    if (s.length < 2) continue;
    if (s[0].cycle - off > 100 * CYC_PER_US) continue;   /* skip TX-restart transient */
    pulses.push({
      pw_us: (off - low.cycle) / CYC_PER_US,
      off_to_s1_us: (s[0].cycle - off) / CYC_PER_US,
      s1_to_s2_us: (s[1].cycle - s[0].cycle) / CYC_PER_US,
      period_us: (nextLow.cycle - low.cycle) / CYC_PER_US,
      n: s.length,
    });
  }
  return pulses;
}

function runBuild(b) {
  if (!b.hex) throw new Error(`${b.name}: HEX not found`);
  if (!fs.existsSync(b.symbols)) throw new Error(`${b.name}: symbols not found: ${b.symbols}`);
  const sim = new FelezSim({
    hex: b.hex, symbols: b.symbols, eeprom: b.eeprom, skipDataSeed: b.skipDataSeed,
  });
  if (b.x3) {
    if (b.stim) Object.assign(sim.stim, b.stim);
    else {
      /* Slow enough flyback decay to cover the full 1.5..147 us x3 window,
         so the original firmware does not stop on Coil Error. */
      sim.stim.fbSatUs = 10;
      sim.stim.fbAmp = 500;
      sim.stim.fbDecay = 2;
    }
  }

  // Boot.  v16 may stop at "Press OK !" on a blank EEPROM; press it.
  if (b.raw) {
    sim.advance(b.bootMs);
  } else if (b.x3) {
    for (let t = 0; t < b.bootMs; t += 500) {
      sim.advance(500);
      if (sim.lcdHas('Press OK')) sim.pressKey('OK', 80);
    }
  } else {
    for (let t = 0; t < b.bootMs; t += 500) {
      sim.advance(500);
      if (sim.lcdHas('Press OK')) sim.pressKey('OK', 80);
      const a = sim.map.globals.s_isr_delay_us;
      if (a != null && sim.cpu.data[a] === 0 && sim.g16('s_pub_seq') > 8 && t > 2500) break;
    }
  }

  // Collect ~1.5 s of steady-state pulses.
  const startEdges = sim.pb2Events.length;
  for (let t = 0; t < 3000; t += 100) {
    sim.advance(100);
    if (sim.pb2Events.length - startEdges >= 80) break;
  }

  const pulses = analyze(sim);
  const tail = pulses.slice(-28);
  const out = {
    name: b.name,
    hex: b.hex,
    flash_b: sim.hex.maxByteAddr + 1,
    cycles: sim.cpu.cycles,
    instr_M: +(sim.instrCount / 1e6).toFixed(1),
    pb2_edges: sim.pb2Events.length,
    adc_starts_ch0: sim.adcStarts.filter((e) => e.ch === 0).length,
    adc_reads: sim.adcReads.length,
    pulses_valid: pulses.length,
    pw_us: mean(tail.map((p) => p.pw_us)),
    pw_sd: std(tail.map((p) => p.pw_us)),
    pw_min: Math.min(...tail.map((p) => p.pw_us)),
    pw_max: Math.max(...tail.map((p) => p.pw_us)),
    off_to_s1_us: mean(tail.map((p) => p.off_to_s1_us)),
    off_to_s1_sd: std(tail.map((p) => p.off_to_s1_us)),
    off_to_s1_min: Math.min(...tail.map((p) => p.off_to_s1_us)),
    off_to_s1_max: Math.max(...tail.map((p) => p.off_to_s1_us)),
    s1_to_s2_us: mean(tail.map((p) => p.s1_to_s2_us)),
    s1_to_s2_sd: std(tail.map((p) => p.s1_to_s2_us)),
    s1_to_s2_min: Math.min(...tail.map((p) => p.s1_to_s2_us)),
    s1_to_s2_max: Math.max(...tail.map((p) => p.s1_to_s2_us)),
    period_us: mean(tail.map((p) => p.period_us)),
    period_sd: std(tail.map((p) => p.period_us)),
    period_min: Math.min(...tail.map((p) => p.period_us)),
    period_max: Math.max(...tail.map((p) => p.period_us)),
    period_med: median(tail.map((p) => p.period_us)),
    period_outliers: tail.filter((p) => p.period_us > 20000).length,
    samples_per_pulse: mean(tail.map((p) => p.n)),
    tail,
  };
  return { sim, out };
}

function main() {
  const args = process.argv.slice(2);
  const only = args.includes('--only') ? args[args.indexOf('--only') + 1] : null;
  const jsonOut = args.includes('--json') ? args[args.indexOf('--json') + 1] : path.join(HERE, 'timing_results.json');
  const rows = [];
  for (const b of BUILDS) {
    if (only && b.name !== only) continue;
    process.stdout.write(`\n=== ${b.name} ===\n`);
    const t0 = Date.now();
    try {
      const { out } = runBuild(b);
      rows.push(out);
      console.log(`  hex=${path.basename(out.hex)} flash=${out.flash_b}B cycles=${(out.cycles / 1e6).toFixed(0)}M instr=${out.instr_M}M (${((Date.now() - t0) / 1000).toFixed(1)}s)`);
      console.log(`  pulses=${out.pulses_valid}  samples/pulse=${out.samples_per_pulse.toFixed(1)}  ADC starts(ch0)=${out.adc_starts_ch0}  ADC reads=${out.adc_reads}`);
      console.log(`  pulse width        = ${out.pw_us.toFixed(3)} us  (sd ${out.pw_sd.toFixed(3)})`);
      console.log(`  turn-off -> sample1= ${out.off_to_s1_us.toFixed(3)} us  (sd ${out.off_to_s1_sd.toFixed(3)}, min ${out.off_to_s1_min.toFixed(3)}, max ${out.off_to_s1_max.toFixed(3)})`);
      console.log(`  sample1 -> sample2 = ${out.s1_to_s2_us.toFixed(3)} us  (sd ${out.s1_to_s2_sd.toFixed(3)}, min ${out.s1_to_s2_min.toFixed(3)}, max ${out.s1_to_s2_max.toFixed(3)})`);
      console.log(`  pulse period       = ${out.period_us.toFixed(3)} us  (sd ${out.period_sd.toFixed(3)}, median ${out.period_med.toFixed(3)}, outliers ${out.period_outliers})`);
    } catch (e) {
      console.log(`  FAILED: ${e && e.stack || e}`);
      rows.push({ name: b.name, error: String(e && e.message || e) });
    }
  }

  const base = rows.find((r) => r.name === 'x3 3.00' && !r.error);
  console.log('\n=== SUMMARY (original x3 vs x3fix) ===');
  console.log('build            pw_us    off->s1_us  s1->s2_us  period_us  samples  flash_B');
  for (const r of rows) {
    if (r.error) { console.log(`${r.name.padEnd(16)} ERROR ${r.error}`); continue; }
    console.log(`${r.name.padEnd(16)} ${r.pw_us.toFixed(2).padStart(7)}  ${r.off_to_s1_us.toFixed(2).padStart(10)}  ${r.s1_to_s2_us.toFixed(2).padStart(9)}  ${r.period_med.toFixed(1).padStart(9)}  ${r.samples_per_pulse.toFixed(1).padStart(7)}  ${String(r.flash_b).padStart(7)}`);
  }
  if (base) {
    console.log('\n=== REMAINING DEVIATION vs x3 (us) ===');
    console.log('build            d(pw)     d(off->s1)  d(s1->s2)  d(period)');
    for (const r of rows) {
      if (r.error || r.name === base.name) continue;
      console.log(`${r.name.padEnd(16)} ${(r.pw_us - base.pw_us).toFixed(2).padStart(7)}  ${(r.off_to_s1_us - base.off_to_s1_us).toFixed(2).padStart(10)}  ${(r.s1_to_s2_us - base.s1_to_s2_us).toFixed(2).padStart(9)}  ${(r.period_med - base.period_med).toFixed(2).padStart(9)}`);
    }
  }
  fs.writeFileSync(jsonOut, JSON.stringify({ generated: new Date().toISOString(), rows }, null, 2));
  console.log(`\nwrote ${jsonOut}`);
  process.exit(rows.some((r) => r.error) ? 1 : 0);
}

main();
