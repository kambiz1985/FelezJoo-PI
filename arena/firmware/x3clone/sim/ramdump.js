#!/usr/bin/env node
/* Boot the original, then dump the acquisition sample table and key RAM flags. */
'use strict';
const fs = require('fs');
const path = require('path');
const { FelezSim } = require('./felezsim.js');
const HERE = __dirname;
const kind = process.argv[2] || 'full';
const fbAmp = +(process.argv[3] || 400);
const fbSign = +(process.argv[4] || -1);
const fbDecay = +(process.argv[5] || 2);
const sim = new FelezSim({
  hex: path.join(HERE, '..', 'x3_reference', `x3_335_firmware_${kind}.hex`),
  symbols: path.join(HERE, 'symbols_x3.json'),
  eeprom: Uint8Array.from(fs.readFileSync(path.join(HERE, '..', 'x3_reference', `eeprom_x3_335_${kind}.eep`))),
  skipDataSeed: true,
});
sim.stim.fbSatUs = 10; sim.stim.fbAmp = fbAmp; sim.stim.fbDecay = fbDecay; sim.stim.fbSign = fbSign;
sim.advance(6000);
const d = sim.cpu.data, dv = sim.cpu.dataView;
const u16 = (a) => dv.getUint16(a, true);
const i16 = (a) => dv.getInt16(a, true);
console.log('screen', JSON.stringify(sim.lcdText().map((l) => l.trim())));
console.log('tbl (7 rows x 14 phases) at 0x046F:');
for (let k = 0; k < 7; k++) {
  const row = [];
  for (let p = 1; p <= 14; p++) row.push(u16(0x046F + 2 * (p + 14 * k)));
  console.log(`  k=${k} [${row.join(',')}]`);
}
console.log('phase2 tbl (5 rows) at 0x046F (overwritten):');
for (let k = 0; k < 5; k++) {
  const row = [];
  for (let p = 1; p <= 14; p++) row.push(u16(0x046F + 2 * (p + 14 * k)));
  console.log(`  k=${k} [${row.join(',')}]`);
}
const named = [0x0537, 0x0539, 0x053B, 0x053D, 0x053F, 0x0541, 0x0543, 0x0545, 0x0547, 0x0549, 0x054B, 0x054D, 0x054F, 0x0551, 0x0553, 0x0555, 0x0557];
console.log('scalars:', named.map((a) => `0x${a.toString(16)}=${u16(a)}`).join(' '));
console.log('flags:', [0x0617, 0x0619, 0x061B, 0x061D, 0x061F, 0x0620, 0x0621, 0x0622, 0x0623, 0x0624, 0x0625, 0x0626, 0x0627, 0x0628, 0x0629, 0x062A, 0x062B, 0x062C, 0x062D].map((a) => `0x${a.toString(16)}=${u16(a)}`).join(' '));
