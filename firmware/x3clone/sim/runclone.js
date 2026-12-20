#!/usr/bin/env node
/* Boot the clone and print the LCD frames over time (smoke test). */
'use strict';
const fs = require('fs');
const path = require('path');
const { FelezSim } = require('./felezsim.js');
const HERE = __dirname;
const hex = process.argv[2] || path.join(HERE, '..', 'build', 'x3clone.hex');
const ms = +(process.argv[3] || 14000);
const sim = new FelezSim({
  hex,
  symbols: path.join(HERE, 'symbols_clone.json'),
  eeprom: Uint8Array.from(fs.readFileSync(path.join(HERE, '..', 'x3_reference', 'eeprom_x3_335_full.eep'))),
  skipDataSeed: false,
});
sim.stim.fbSatUs = 10; sim.stim.fbAmp = 400; sim.stim.fbDecay = 10; sim.stim.fbSign = -1;
const j = (s) => JSON.stringify(s.lcdText().map((l) => l.replace(/\s+$/, '')));
let last = '';
for (let t = 0; t < ms; t += 50) {
  sim.advance(50);
  const cur = j(sim);
  if (cur !== last) { console.log(`t=${String(t + 50).padStart(6)} ${cur}`); last = cur; }
}
console.log('pb2 edges', sim.pb2Events.length, 'adc starts', sim.adcStarts.length);
