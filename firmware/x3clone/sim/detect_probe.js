#!/usr/bin/env node
/* Boot the original, then inject a target and log the detection display. */
'use strict';
const fs = require('fs');
const path = require('path');
const { FelezSim } = require('./felezsim.js');
const HERE = __dirname;
const kind = process.argv[2] || 'full';
const amp = +(process.argv[3] || 60);
const tau = +(process.argv[4] || 200);
const sign = +(process.argv[5] || 1);

const sim = new FelezSim({
  hex: path.join(HERE, '..', 'x3_reference', `x3_335_firmware_${kind}.hex`),
  symbols: path.join(HERE, 'symbols_x3.json'),
  eeprom: Uint8Array.from(fs.readFileSync(path.join(HERE, '..', 'x3_reference', `eeprom_x3_335_${kind}.eep`))),
  skipDataSeed: true,
});
sim.stim.fbSatUs = 10; sim.stim.fbAmp = 400; sim.stim.fbDecay = 10; sim.stim.fbSign = -1;
sim.advance(11500);
const j = (s) => JSON.stringify(s.lcdText().map((l) => l.replace(/\s+$/, '')));
console.log('idle ', j(sim));
sim.stim.tgt = { amp, tau, sign };
let last = '';
for (let t = 0; t < 6000; t += 100) {
  sim.advance(100);
  const cur = j(sim);
  if (cur !== last) { console.log(`t=${String(t + 100).padStart(4)} ${cur}`); last = cur; }
}
sim.stim.tgt = null;
console.log('removed target');
last = '';
for (let t = 0; t < 3000; t += 100) {
  sim.advance(100);
  const cur = j(sim);
  if (cur !== last) { console.log(`t=${String(t + 100).padStart(4)} ${cur}`); last = cur; }
}
