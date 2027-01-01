#!/usr/bin/env node
/* Walk the original x3 3.35 menu with human-like key timing (200 ms hold),
 * capturing every screen and the EEPROM bytes each row edits. */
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
const show = (tag, s) => console.log(`${tag.padEnd(16)} ${JSON.stringify(snap(s))}`);
function press(s, k) { s.key(k, true); s.advance(200); s.key(k, false); s.advance(250); }

const sim = mk();
show('idle', sim);
press(sim, 'OK');
show('menu0', sim);
for (let i = 0; i < 16; i++) {
  const e0 = eep(sim);
  press(sim, 'RIGHT');
  const e1 = eep(sim);
  const diff = [];
  for (let a = 0; a < 0x30; a++) if (e0[a] !== e1[a]) diff.push(`${a.toString(16)}:${e0[a]}->${e1[a]}`);
  show(`row${i}+RIGHT`, sim);
  if (diff.length) console.log(`   eeprom{${diff.join(' ')}}`);
  press(sim, 'DOWN');
  show(`row${i + 1}`, sim);
}
