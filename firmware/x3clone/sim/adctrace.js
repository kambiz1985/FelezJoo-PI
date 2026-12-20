#!/usr/bin/env node
/* Record the analog samples the original firmware actually converts, with the
 * time offset from the preceding TX turn-off edge. */
'use strict';
const fs = require('fs');
const path = require('path');
const { FelezSim } = require('./felezsim.js');
const HERE = __dirname;
const kind = process.argv[2] || 'full';
const fbAmp = +(process.argv[3] || 400);
const fbSign = +(process.argv[4] || -1);
const fbDecay = +(process.argv[5] || 10);
const sim = new FelezSim({
  hex: path.join(HERE, '..', 'x3_reference', `x3_335_firmware_${kind}.hex`),
  symbols: path.join(HERE, 'symbols_x3.json'),
  eeprom: Uint8Array.from(fs.readFileSync(path.join(HERE, '..', 'x3_reference', `eeprom_x3_335_${kind}.eep`))),
  skipDataSeed: true,
});
sim.stim.fbSatUs = 10; sim.stim.fbAmp = fbAmp; sim.stim.fbDecay = fbDecay; sim.stim.fbSign = fbSign;
const orig = sim.adc.onADCRead.bind(sim.adc);
const samples = [];
sim.adc.onADCRead = (input) => {
  const raw = sim.stimSignal();
  let off = -1;
  for (let i = sim.pb2Events.length - 1; i >= 0; i--) { if (sim.pb2Events[i].level === 1) { off = sim.cpu.cycles - sim.pb2Events[i].cycle; break; } }
  samples.push({ cycle: sim.cpu.cycles, off, raw: Math.round(raw) });
  orig(input);
};
sim.advance(9900);
const t0=samples.length;
console.log('screen', JSON.stringify(sim.lcdText().map((l) => l.trim())));
// print the last 3 bursts grouped by turn-off edge
sim.advance(700);
const last = samples.slice(t0);
let line = [];
for (const s of last) {
  if (s.off < 0) continue;
  line.push(`${(s.off / 20).toFixed(1)}us:${s.raw}`);
}
console.log('samples (us:raw):');
for (let i = 0; i < line.length; i += 10) console.log('  ' + line.slice(i, i + 10).join(' '));
console.log('total', last.length);
