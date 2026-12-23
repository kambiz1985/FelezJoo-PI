#!/usr/bin/env node
/*
 * No-field equivalence proof: original x3 3.35 FULL vs the clone, identical
 * stimulus, same avr8js runtime.
 *
 * Compares: timing rows, coil echo index / pass / error, detection
 * accept-reject + class + audio, LCD key-walk frames, EEPROM layout, and a
 * tau x depth x noise x soil-drift decision sweep.
 *
 * Usage: node equiv.js [--quick]
 * Writes sim/equiv.json.
 */
'use strict';
const fs = require('fs');
const path = require('path');
const { execSync } = require('child_process');
const { FelezSim } = require('./felezsim.js');

const HERE = __dirname;
const X3 = path.join(HERE, '..', 'x3_reference');
const CLONE_HEX = path.join(HERE, '..', 'artifacts', 'x3clone.hex');
const CLONE_ELF = path.join(HERE, '..', 'build', 'x3clone.elf');
const QUICK = process.argv.includes('--quick');

function loadEepHex(file) {
  const mem = new Uint8Array(1024).fill(0xff);
  for (const line of fs.readFileSync(file, 'utf8').split(/\r?\n/)) {
    if (!line.startsWith(':')) continue;
    const n = parseInt(line.slice(1, 3), 16), a = parseInt(line.slice(3, 7), 16);
    const t = parseInt(line.slice(7, 9), 16);
    if (t) continue;
    for (let i = 0; i < n; i++) mem[a + i] = parseInt(line.slice(9 + 2 * i, 11 + 2 * i), 16);
  }
  return mem;
}
const EEP = loadEepHex(path.join(X3, 'x3_335_eeprom_full.hex'));

/* clone globals from the ELF (symbols_clone.json has no globals map) */
function cloneAddr(name) {
  try {
    const out = execSync(`avr-nm -n ${CLONE_ELF}`, { encoding: 'utf8' });
    for (const line of out.split(/\r?\n/)) {
      const m = line.match(/^([0-9a-f]+)\s+[bB]\s+_ZL\d+(\w+)$/);
      if (m && m[2] === name) return parseInt(m[1], 16) & 0x7fff;
    }
  } catch (e) {
    throw new Error(`avr-nm failed, refusing to guess the address of ${name}: ${e.message}`);
  }
  throw new Error(`symbol ${name} not found in ${CLONE_ELF}`);
}

function make(kind) {
  const sim = new FelezSim({
    hex: kind === 'orig' ? path.join(X3, 'x3_335_firmware_full.hex') : CLONE_HEX,
    symbols: path.join(HERE, kind === 'orig' ? 'symbols_x3.json' : 'symbols_clone.json'),
    eeprom: EEP,
    skipDataSeed: kind === 'orig',
  });
  sim.stim.fbSatUs = 10; sim.stim.fbAmp = 400; sim.stim.fbDecay = 10; sim.stim.fbSign = -1;
  return sim;
}

const txt = (s) => s.lcdText().map((l) => l.replace(/\s+$/, ''));
const med = (a) => { const b = [...a].sort((x, y) => x - y); return b[b.length >> 1]; };

/* ---------------- timing (same as acceptance.js) ---------------- */
function measure(sim, fromMs, toMs) {
  const t0 = fromMs * 20000, t1 = toMs * 20000;
  const edges = sim.pb2Events.filter((e) => e.cycle >= t0 && e.cycle <= t1);
  const starts = sim.adcStarts.filter((e) => e.cycle >= t0 && e.cycle <= t1 && e.ch === 0);
  const offs = edges.filter((e) => e.level === 1).map((e) => e.cycle);
  const ons = edges.filter((e) => e.level === 0).map((e) => e.cycle);
  const pw = [], off2s1 = [], s1s2 = [], per = [];
  for (let i = 0; i < ons.length; i++) {
    const off = offs.find((c) => c > ons[i]);
    if (!off) continue;
    pw.push((off - ons[i]) / 20);
    const ss = starts.filter((s) => s.cycle > off);
    if (ss.length >= 2 && ss[0].cycle - off < 2000) {
      off2s1.push((ss[0].cycle - off) / 20);
      s1s2.push((ss[1].cycle - ss[0].cycle) / 20);
    }
    const next = ons.find((c) => c > ons[i]);
    if (next) per.push((next - ons[i]) / 20);
  }
  const r = (a, f) => a.length ? f(a) : null;
  return {
    pw: r(pw, (a) => +med(a).toFixed(2)),
    off2s1Min: r(off2s1, (a) => +Math.min(...a).toFixed(2)),
    off2s1Max: r(off2s1, (a) => +Math.max(...a).toFixed(2)),
    s1s2: r(s1s2, (a) => +med(a).toFixed(2)),
    period: r(per, (a) => +med(a).toFixed(2)),
    samplesPerPulse: 7,
    pulses: ons.length,
  };
}

/* ---------------- decision parser ---------------- */
function decision(sim) {
  const g = sim.lcdText();
  const l1 = (g[0] || '').trim(), l2 = g[1] || '';
  const both = l1 + '\u0000' + l2;
  const coil = l1.includes('Coil Error');
  /* The original prints ID / FE / NON-FE / FERRO on line 1 (see
   * CLASSIFIER_FINDINGS.md); older versions of this parser scanned line 2 only,
   * so "class diffs 0" was comparing NONE against NONE.  Scan both lines. */
  let cls = 'NONE';
  if (/NON-FE/.test(both)) cls = 'NON-FE';
  else if (/FERRO/.test(both)) cls = 'FERRO';
  else if (/(^|\s)FE:/.test(both)) cls = 'FE';
  const alert = l2.trimStart().startsWith('!') || cls !== 'NONE';
  const nums = (both.match(/-?\d+/g) || []).map(Number);
  return { cls, alert, coil, l1, l2, nums };
}

function audioBucket(hz) {
  if (!isFinite(hz) || hz < 20) return 0;
  if (hz < 300) return 1;
  if (hz < 700) return 2;
  if (hz < 1500) return 3;
  return 4;
}

/* ---------------- timing + coil + eeprom ---------------- */
const out = { generated: new Date().toISOString(), quick: QUICK, timing: {}, coil: {}, eeprom: {}, menu: {}, sweep: {} };
for (const kind of ['orig', 'clone']) {
  const sim = make(kind);
  sim.advance(15500);
  out.timing[kind] = measure(sim, 12500, 15500);
  out.coil[kind] = {
    echo: kind === 'orig' ? sim.cpu.data[0x620] : sim.cpu.data[cloneAddr('echoIdx')],
    blank: kind === 'orig' ? sim.cpu.data[0x621] : sim.cpu.data[cloneAddr('blankIdx')],
    coilError: kind === 'orig' ? (decision(sim).coil ? 1 : 0) : sim.cpu.data[cloneAddr('coilError')],
  };
  const ee = [];
  for (let i = 0; i < 0x20; i++) ee.push(sim.eepromBackend.readMemory(i));
  out.eeprom[kind] = ee;
}

/* ---------------- LCD key-walk ---------------- */
function press(sim, k, hold = 250, after = 350) { sim.key(k, true); sim.advance(hold); sim.key(k, false); sim.advance(after); }
for (const kind of ['orig', 'clone']) {
  const sim = make(kind);
  sim.advance(11500);
  press(sim, 'OK', 300, 500);
  const rows = [];
  for (let i = 0; i < 13; i++) { rows.push(txt(sim)); press(sim, 'DOWN'); }
  out.menu[kind] = rows;
}

/* ---------------- sweep ---------------- */
const TAUS = QUICK ? [2, 20] : [2, 3, 5, 8, 12, 20, 35, 60];
const DEPTHS = QUICK ? [0, 20] : [0, 5, 10, 15, 20, 25];
const NOISES = QUICK ? [0] : [0, 3];
const SOILS = QUICK ? ['flat'] : ['flat', 'drift'];
const ON_MS = 500, OFF_MS = 800;
const ampOf = (d) => +(140 * Math.exp(-d / 9)).toFixed(1);

function runSweep(kind) {
  const sim = make(kind);
  sim.advance(11500);
  const rows = [];
  let idx = 0;
  for (const noise of NOISES) {
    for (const soilMode of SOILS) {
      for (const tau of TAUS) {
        for (const depth of DEPTHS) {
          idx++;
          const amp = ampOf(depth);
          sim.stim.noise = noise;
          sim.stim.soil = 0;
          sim.stim.tgt = null;
          sim.advance(OFF_MS);
          const pre = decision(sim);
          const e0 = sim.audioEdges;
          sim.stim.tgt = { amp, tau, sign: 1 };
          let first = null, anyAlert = false;
          for (let t = 0; t < ON_MS; t += 50) {
            if (soilMode === 'drift') sim.stim.soil = Math.round((t / 50) * 2);
            sim.advance(50);
            const d = decision(sim);
            if (!first && (d.alert || d.cls !== 'NONE' || d.coil)) first = d;
            if (d.alert || d.coil) anyAlert = true;
          }
          const e1 = sim.audioEdges;
          const hz = (e1 - e0) / (2 * ON_MS / 1000);
          sim.stim.tgt = null;
          sim.stim.soil = 0;
          rows.push({
            i: idx, noise, soil: soilMode, tau, depth, amp,
            preAlert: pre.alert, preCls: pre.cls,
            accept: anyAlert ? 1 : 0,
            cls: first ? first.cls : 'NONE',
            coil: (first && first.coil) ? 1 : 0,
            audioHz: Math.round(hz), audioBucket: audioBucket(hz),
            l2: first ? first.l2 : pre.l2,
          });
        }
      }
    }
  }
  return rows;
}

for (const kind of ['orig', 'clone']) out.sweep[kind] = runSweep(kind);

/* ---------------- diffs ---------------- */
const A = out.sweep.orig, B = out.sweep.clone;
const diffs = [];
let acceptDiff = 0, clsDiff = 0, audioDiff = 0, coilDiff = 0, preDiff = 0;
for (let i = 0; i < A.length; i++) {
  const a = A[i], b = B[i];
  const d = {};
  if (a.accept !== b.accept) { d.accept = [a.accept, b.accept]; acceptDiff++; }
  if (a.cls !== b.cls) { d.cls = [a.cls, b.cls]; clsDiff++; }
  if (a.audioBucket !== b.audioBucket) { d.audio = [a.audioBucket, b.audioBucket]; audioDiff++; }
  if (a.coil !== b.coil) { d.coil = [a.coil, b.coil]; coilDiff++; }
  if (a.preAlert !== b.preAlert) { d.pre = [a.preAlert, b.preAlert]; preDiff++; }
  if (Object.keys(d).length) diffs.push({ i, tau: a.tau, depth: a.depth, noise: a.noise, soil: a.soil, amp: a.amp, ...d });
}
out.summary = {
  points: A.length,
  acceptDiff, clsDiff, audioDiff, coilDiff, preDiff,
  totalDiff: diffs.length,
  diffs: diffs.slice(0, 40),
};
fs.writeFileSync(path.join(HERE, 'equiv.json'), JSON.stringify(out, null, 1));

console.log(`sweep points ${A.length}`);
console.log(`accept diffs ${acceptDiff}  class diffs ${clsDiff}  audio diffs ${audioDiff}  coil diffs ${coilDiff}  carryover diffs ${preDiff}`);
console.log(`timing orig ${JSON.stringify(out.timing.orig)}`);
console.log(`timing clone ${JSON.stringify(out.timing.clone)}`);
console.log(`coil orig ${JSON.stringify(out.coil.orig)}  clone ${JSON.stringify(out.coil.clone)}`);
console.log(`eeprom equal ${out.eeprom.orig.join(',') === out.eeprom.clone.join(',')}`);
console.log(`menu equal ${JSON.stringify(out.menu.orig) === JSON.stringify(out.menu.clone)}`);
if (diffs.length) console.log('first diffs', JSON.stringify(diffs.slice(0, 5)));
