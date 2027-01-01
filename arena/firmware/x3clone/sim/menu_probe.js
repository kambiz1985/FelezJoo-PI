#!/usr/bin/env node
/* Walk the original x3 3.35 menu and report every row + which EEPROM bytes each
 * row edits (press RIGHT once per row and diff the EEPROM image). */
'use strict';
const fs = require('fs');
const path = require('path');
const { FelezSim } = require('./felezsim.js');
const HERE = __dirname;
const kind = process.argv[2] || 'full';

function mk() {
  const sim = new FelezSim({
    hex: path.join(HERE, '..', 'x3_reference', `x3_335_firmware_${kind}.hex`),
    symbols: path.join(HERE, 'symbols_x3.json'),
    eeprom: Uint8Array.from(fs.readFileSync(path.join(HERE, '..', 'x3_reference', `eeprom_x3_335_${kind}.eep`))),
    skipDataSeed: true,
  });
  sim.stim.fbSatUs = 10; sim.stim.fbAmp = 400; sim.stim.fbDecay = 10; sim.stim.fbSign = -1;
  sim.advance(12000);
  return sim;
}
const snap = (s) => s.lcdText().map((l) => l.replace(/\s+$/, ''));
const eep = (s) => Uint8Array.from(s.eepromBackend.memory);

let sim = mk();
console.log('main:', JSON.stringify(snap(sim)));
sim.pressKey('OK', 80);
sim.advance(800);
console.log('menu:', JSON.stringify(snap(sim)));
for (let i = 0; i < 16; i++) {
  const before = snap(sim);
  const e0 = eep(sim);
  sim.pressKey('RIGHT', 80);
  sim.advance(600);
  const after = snap(sim);
  const e1 = eep(sim);
  const diff = [];
  for (let a = 0; a < 64; a++) if (e0[a] !== e1[a]) diff.push(`${a.toString(16)}:${e0[a]}->${e1[a]}`);
  console.log(`row ${String(i).padStart(2)}: ${JSON.stringify(before)} -> ${JSON.stringify(after)} eeprom{${diff.join(' ')}}`);
  sim.pressKey('DOWN', 80);
  sim.advance(600);
  const nx = snap(sim);
  if (nx[0] === '                ' && nx[1] === '                ') { console.log('menu closed at row', i); break; }
}
console.log('after walk:', JSON.stringify(snap(sim)));
