#!/usr/bin/env node
/* Acceptance run: original x3 3.35 FULL vs the clone, same stimulus.
 * Writes sim/acceptance.json and prints the table used in CLONE_REPORT. */
'use strict';
const fs = require('fs');
const path = require('path');
const { FelezSim } = require('./felezsim.js');
const HERE = __dirname;
const X3 = path.join(HERE, '..', 'x3_reference');

/* Decode the committed Intel-HEX EEPROM image so acceptance runs from a
 * fresh clone (the .eep binary is gitignored). */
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

function make(kind) {
  const sim = new FelezSim({
    hex: kind === 'orig' ? path.join(X3, 'x3_335_firmware_full.hex') : path.join(HERE, '..', 'build', 'x3clone.hex'),
    symbols: path.join(HERE, kind === 'orig' ? 'symbols_x3.json' : 'symbols_clone.json'),
    eeprom: EEP,
    skipDataSeed: kind === 'orig',
  });
  sim.stim.fbSatUs = 10; sim.stim.fbAmp = 400; sim.stim.fbDecay = 10; sim.stim.fbSign = -1;
  return sim;
}
const txt = (s) => s.lcdText().map((l) => l.replace(/\s+$/, ''));
const med = (a) => { const b = [...a].sort((x, y) => x - y); return b[b.length >> 1]; };
const sd = (a) => { const m = a.reduce((x, y) => x + y, 0) / a.length; return Math.sqrt(a.reduce((s, v) => s + (v - m) ** 2, 0) / a.length); };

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
    const off2 = offs.find((c) => c > off + 1000);
    if (off2) per.push((off2 - off) / 20);
  }
  return {
    pw: med(pw), pwSd: sd(pw),
    off2s1Min: Math.min(...off2s1), off2s1Max: Math.max(...off2s1),
    s1s2: med(s1s2), s1s2Sd: sd(s1s2),
    period: med(per), nPulse: pw.length,
  };
}

const out = { timing: {}, screens: {}, menu: {}, eeprom: {}, resources: {} };

/* ---------- timing (search mode, 12.5 s .. 15.5 s) ---------- */
for (const kind of ['orig', 'clone']) {
  const sim = make(kind);
  sim.advance(15500);
  out.timing[kind] = measure(sim, 12500, 15500);
}

/* ---------- boot + search screens ---------- */
for (const kind of ['orig', 'clone']) {
  const sim = make(kind);
  const frames = [];
  let last = '';
  for (let t = 0; t < 11500; t += 25) {
    sim.advance(25);
    const k = JSON.stringify(txt(sim));
    if (k !== last) { frames.push({ t: Math.round(sim.cpu.cycles / 20000), f: JSON.parse(k) }); last = k; }
  }
  out.screens[kind] = frames;
}

/* ---------- menu walk ---------- */
function press(sim, k, hold = 250, after = 350) { sim.key(k, true); sim.advance(hold); sim.key(k, false); sim.advance(after); }
for (const kind of ['orig', 'clone']) {
  const sim = make(kind);
  sim.advance(11500);
  press(sim, 'OK', 300, 500);
  const rows = [];
  for (let i = 0; i < 13; i++) { rows.push(txt(sim)); press(sim, 'DOWN'); }
  out.menu[kind] = rows;
}

/* ---------- detection sweep ---------- */
const cases = [
  ['no target', null],
  ['amp 10 tau 20 +', { amp: 10, tau: 20, sign: 1 }],
  ['amp 30 tau 40 +', { amp: 30, tau: 40, sign: 1 }],
  ['amp 60 tau 200 +', { amp: 60, tau: 200, sign: 1 }],
  ['amp 120 tau 400 +', { amp: 120, tau: 400, sign: 1 }],
  ['amp 30 tau 40 -', { amp: 30, tau: 40, sign: -1 }],
];
out.detect = {};
for (const kind of ['orig', 'clone']) {
  const sim = make(kind);
  sim.advance(11500);
  const rows = [];
  for (const [name, t] of cases) {
    sim.stim.tgt = t; sim.advance(2500);
    rows.push({ name, f: txt(sim) });
    sim.stim.tgt = null; sim.advance(1500);
  }
  out.detect[kind] = rows;
}

/* ---------- resources ---------- */
const size = require('child_process').execSync('avr-size -A ' + path.join(HERE, '..', 'build', 'x3clone.elf')).toString();
const get = (n) => { const m = size.match(new RegExp('^' + n + '\\s+(\\d+)', 'm')); return m ? +m[1] : 0; };
out.resources = { text: get('\\.text'), data: get('\\.data'), bss: get('\\.bss') };

fs.writeFileSync(path.join(HERE, 'acceptance.json'), JSON.stringify(out, null, 1));

/* ---------- report ---------- */
const A = out.timing.orig, B = out.timing.clone;
console.log('timing                     original      clone       delta');
const row = (n, a, b, u) => console.log(n.padEnd(24), String(a.toFixed(2)).padStart(9), String(b.toFixed(2)).padStart(11), String((b - a).toFixed(2)).padStart(10), u);
row('pulse width', A.pw, B.pw, 'us');
row('sample1->sample2', A.s1s2, B.s1s2, 'us');
row('frame period', A.period, B.period, 'us');
console.log('turn-off->sample1        ', `${A.off2s1Min.toFixed(2)}..${A.off2s1Max.toFixed(2)}`.padStart(9),
  `${B.off2s1Min.toFixed(2)}..${B.off2s1Max.toFixed(2)}`.padStart(11));

let same = 0;
for (let i = 0; i < 13; i++) if (JSON.stringify(out.menu.orig[i]) === JSON.stringify(out.menu.clone[i])) same++;
console.log(`\nmenu rows identical: ${same}/13`);

console.log('\ndetection screen parity:');
for (let i = 0; i < cases.length; i++) {
  const a = out.detect.orig[i].f, b = out.detect.clone[i].f;
  const ta = a[0].startsWith('ID:') ? 'ID' : a[1].startsWith('!') ? 'alert' : 'search';
  const tb = b[0].startsWith('ID:') ? 'ID' : b[1].startsWith('!') ? 'alert' : 'search';
  console.log(` ${cases[i][0].padEnd(18)} ${ta.padEnd(7)} ${tb.padEnd(7)} ${ta === tb ? 'MATCH' : 'DIFF'}`);
  console.log(`   orig  ${JSON.stringify(a)}`);
  console.log(`   clone ${JSON.stringify(b)}`);
}
console.log('\nflash', out.resources.text + out.resources.data, 'B; .data', out.resources.data, 'B; .bss', out.resources.bss, 'B');
