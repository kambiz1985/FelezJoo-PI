#!/usr/bin/env node
/* Sample the PC of the original image over time to locate wait loops. */
'use strict';
const fs = require('fs');
const path = require('path');
const { FelezSim } = require('./felezsim.js');
const HERE = __dirname;
const kind = process.argv[2] || 'full';
const ms = +(process.argv[3] || 8000);
const sim = new FelezSim({
  hex: path.join(HERE, '..', 'x3_reference', `x3_335_firmware_${kind}.hex`),
  symbols: path.join(HERE, 'symbols_x3.json'),
  eeprom: Uint8Array.from(fs.readFileSync(path.join(HERE, '..', 'x3_reference', `eeprom_x3_335_${kind}.eep`))),
  skipDataSeed: true,
});
sim.stim.fbSatUs = 10; sim.stim.fbAmp = 500; sim.stim.fbDecay = 2;
const hist = new Map();
for (let t = 0; t < ms; t += 10) {
  sim.advance(10);
  for (let k = 0; k < 40; k++) {
    sim.advance(0.25);
    const pc = sim.cpu.pc * 2;
    hist.set(pc, (hist.get(pc) || 0) + 1);
  }
}
const top = [...hist.entries()].sort((a, b) => b[1] - a[1]).slice(0, 25);
console.log('top PCs (byte addr):');
for (const [pc, n] of top) console.log(`  0x${pc.toString(16).padStart(4, '0')}  ${n}`);
console.log('lcd:', JSON.stringify(sim.lcdText()));
console.log('cycles:', sim.cpu.cycles, 'instr:', sim.instrCount);
