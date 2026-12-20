#!/usr/bin/env node
/* Observe how the original reacts to a held OK key, printing the screen every
 * 100 ms.  Used to learn the key-scan timing. */
'use strict';
const fs = require('fs');
const path = require('path');
const { FelezSim } = require('./felezsim.js');
const HERE = __dirname;
const kind = process.argv[2] || 'full';
const sim = new FelezSim({
  hex: path.join(HERE, '..', 'x3_reference', `x3_335_firmware_${kind}.hex`),
  symbols: path.join(HERE, 'symbols_x3.json'),
  eeprom: Uint8Array.from(fs.readFileSync(path.join(HERE, '..', 'x3_reference', `eeprom_x3_335_${kind}.eep`))),
  skipDataSeed: true,
});
sim.stim.fbSatUs = 10; sim.stim.fbAmp = 400; sim.stim.fbDecay = 10; sim.stim.fbSign = -1;
sim.advance(12000);
const show = (tag) => console.log(`${tag.padEnd(22)} ${JSON.stringify(sim.lcdText().map((l) => l.replace(/\s+$/, '')))}`);
show('idle');
for (const [name, hold] of [['OK', 400]]) {
  sim.key(name, true);
  for (let t = 0; t < hold; t += 100) { sim.advance(100); show(`${name} held ${t + 100}ms`); }
  sim.key(name, false);
  for (let t = 0; t < 600; t += 100) { sim.advance(100); show(`released ${t + 100}ms`); }
}
