#!/usr/bin/env node
/* Differential LCD/timing comparison: original x3 3.35 FULL vs the clone.
 *
 *   node compare.js            boot + search frames
 *   node compare.js menu       boot + full menu walk
 *   node compare.js target     boot + inject a target
 */
'use strict';
const fs = require('fs');
const path = require('path');
const { FelezSim } = require('./felezsim.js');
const HERE = __dirname;
const X3 = path.join(HERE, '..', 'x3_reference');
const EEP = path.join(X3, 'eeprom_x3_335_full.eep');

const mode = process.argv[2] || 'boot';

function make(kind) {
  const sim = new FelezSim({
    hex: kind === 'orig' ? path.join(X3, 'x3_335_firmware_full.hex') : path.join(HERE, '..', 'build', 'x3clone.hex'),
    symbols: path.join(HERE, kind === 'orig' ? 'symbols_x3.json' : 'symbols_clone.json'),
    eeprom: Uint8Array.from(fs.readFileSync(EEP)),
    skipDataSeed: kind === 'orig',
  });
  sim.stim.fbSatUs = 10; sim.stim.fbAmp = 400; sim.stim.fbDecay = 10; sim.stim.fbSign = -1;
  return sim;
}
const line = (s) => s.lcdText().map((l) => l.replace(/\s+$/, ''));
const key = (s) => JSON.stringify(line(s));

function record(sim, ms, step, out) {
  let last = key(sim);
  for (let t = 0; t < ms; t += step) {
    sim.advance(step);
    const k = key(sim);
    if (k !== last) { out.push({ t: sim.cpu.cycles / 20000, f: JSON.parse(k) }); last = k; }
  }
}

function press(sim, k, hold = 200, after = 300) { sim.key(k, true); sim.advance(hold); sim.key(k, false); sim.advance(after); }

function run(kind) {
  const sim = make(kind);
  const frames = [];
  record(sim, 11500, 25, frames);
  if (mode === 'menu') {
    press(sim, 'OK', 300, 500);
    for (let i = 0; i < 13; i++) {
      frames.push({ t: sim.cpu.cycles / 20000, f: line(sim), tag: `row${i}` });
      press(sim, 'DOWN', 250, 350);
    }
  } else if (mode === 'edit') {
    press(sim, 'OK', 300, 500);
    for (let i = 0; i < 11; i++) {
      press(sim, 'RIGHT', 250, 400);
      frames.push({ t: sim.cpu.cycles / 20000, f: line(sim), tag: `row${i}` });
      press(sim, 'DOWN', 250, 350);
    }
    // and back down with LEFT
    for (let i = 0; i < 3; i++) {
      press(sim, 'LEFT', 250, 400);
      frames.push({ t: sim.cpu.cycles / 20000, f: line(sim), tag: `left${i}` });
    }
  } else if (mode === 'sens') {
    press(sim, 'LEFT', 250, 500);
    frames.push({ t: sim.cpu.cycles / 20000, f: line(sim), tag: 'left' });
    press(sim, 'RIGHT', 250, 500);
    frames.push({ t: sim.cpu.cycles / 20000, f: line(sim), tag: 'right' });
    press(sim, 'UP', 250, 500);
    frames.push({ t: sim.cpu.cycles / 20000, f: line(sim), tag: 'up' });
    press(sim, 'DOWN', 250, 700);
    frames.push({ t: sim.cpu.cycles / 20000, f: line(sim), tag: 'down' });
  } else if (mode === 'target') {
    sim.stim.tgt = { amp: 60, tau: 200, sign: 1 };
    record(sim, 3000, 25, frames);
    sim.stim.tgt = null;
    record(sim, 2500, 25, frames);
  }
  return frames;
}

const a = run('orig');
const b = run('clone');

if (mode === 'boot') {
  const ta = a.map((x) => `${Math.round(x.t)}ms ${JSON.stringify(x.f)}`);
  const tb = b.map((x) => `${Math.round(x.t)}ms ${JSON.stringify(x.f)}`);
  console.log('ORIGINAL'.padEnd(46), 'CLONE');
  for (let i = 0; i < Math.max(ta.length, tb.length); i++)
    console.log((ta[i] || '').padEnd(46), tb[i] || '');
  console.log(`\nframes: original ${ta.length}, clone ${tb.length}`);
} else if (mode === 'menu' || mode === 'edit' || mode === 'sens') {
  const ra = a.filter((x) => x.tag), rb = b.filter((x) => x.tag);
  let same = 0, diff = 0;
  for (let i = 0; i < Math.min(ra.length, rb.length); i++) {
    const fa = JSON.stringify(ra[i].f), fb = JSON.stringify(rb[i].f);
    const ok = fa === fb;
    if (ok) same++; else { diff++; console.log(`row ${i}: orig ${fa}  clone ${fb}`); }
    if (ok) console.log(`row ${String(i).padStart(2)} OK  ${fa}`);
  }
  console.log(`\nmenu rows identical ${same}/${Math.min(ra.length, rb.length)}`);
} else {
  let same = 0, diff = 0;
  const n = Math.min(a.length, b.length);
  for (let i = 0; i < n; i++) {
    const fa = JSON.stringify(a[i].f), fb = JSON.stringify(b[i].f);
    if (fa === fb) same++;
    else { diff++; if (diff <= 20) console.log(`#${i} orig ${fa}  clone ${fb}`); }
  }
  console.log(`\n${mode}: identical frames ${same}/${n} (${(100 * same / n).toFixed(1)}%), differing ${diff}`);
}
