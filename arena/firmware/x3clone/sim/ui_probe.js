#!/usr/bin/env node
/* Full UI transcript of the original x3 3.35: boot frames, all menu rows,
 * About, Password, and main-screen key actions. */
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
  return sim;
}
const j = (s) => JSON.stringify(s.lcdText().map((l) => l.replace(/\s+$/, '')));
function press(s, k, hold = 200, after = 300) { s.key(k, true); s.advance(hold); s.key(k, false); s.advance(after); }

const sim = mk();
console.log('--- boot frames ---');
let last = '';
for (let t = 0; t < 13000; t += 25) {
  sim.advance(25);
  const cur = j(sim);
  if (cur !== last) { console.log(`t=${String(t + 25).padStart(5)} ${cur}`); last = cur; }
}
console.log('--- menu walk ---');
press(sim, 'OK', 300, 500);
for (let i = 0; i < 13; i++) {
  console.log(`item${String(i).padStart(2)} ${j(sim)}`);
  if (i === 11) { console.log('  [OK on Password]'); press(sim, 'OK', 250, 400); console.log('  ', j(sim)); press(sim, 'OK', 250, 400); console.log('  after OK:', j(sim)); }
  if (i === 12) { console.log('  [OK on About]'); press(sim, 'OK', 250, 600); console.log('  ', j(sim)); press(sim, 'OK', 250, 600); console.log('  after OK:', j(sim)); }
  press(sim, 'DOWN', 250, 350);
}
console.log('--- main screen keys ---');
press(sim, 'OK', 250, 600);   // back to main
console.log('main      ', j(sim));
for (const k of ['LEFT', 'RIGHT', 'UP', 'DOWN']) {
  press(sim, k, 250, 700);
  console.log(`${k.padEnd(9)} `, j(sim));
}
