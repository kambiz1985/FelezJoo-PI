#!/usr/bin/env node
/* Boot the original x3 3.35 image in the avr8js harness and dump observable
 * behaviour: LCD frames over time, PB2 pulse metrics, ADC sample timing.
 * Usage: node probe.js [full|demo] [bootMs]
 */
'use strict';
const fs = require('fs');
const path = require('path');
const { FelezSim } = require('./felezsim.js');

const HERE = __dirname;
const kind = process.argv[2] || 'full';
const bootMs = +(process.argv[3] || 6000);

function eep(kind) {
  return Uint8Array.from(fs.readFileSync(path.join(HERE, '..', 'x3_reference', `eeprom_x3_335_${kind}.eep`)));
}

const sim = new FelezSim({
  hex: path.join(HERE, '..', 'x3_reference', `x3_335_firmware_${kind}.hex`),
  symbols: path.join(HERE, 'symbols_x3.json'),
  eeprom: eep(kind),
  skipDataSeed: true,
});
sim.stim.fbSatUs = 10;
sim.stim.fbAmp = 500;
sim.stim.fbDecay = 2; sim.stim.fbSign = -1;

// boot in 25 ms slices, snapshot LCD every slice
let last = ['', ''];
for (let t = 0; t < bootMs; t += 25) {
  sim.advance(25);
  sim.lcdSnapshot();
  const cur = sim.lcdText();
  if (cur[0] !== last[0] || cur[1] !== last[1]) {
    console.log(`t=${(t + 25).toString().padStart(5)}ms | ${cur[0]}|`);
    console.log(`             | ${cur[1]}|`);
    last = cur.slice();
  }
}
console.log('--- final grid ---');
console.log(sim.lcdText().join('\n'));

// PB2 pulse metrics over the last ~1.5 s
const edges = sim.pb2Events;
const starts = sim.adcStarts.filter((e) => e.ch === 0);
const CYC = 20;
const pulses = [];
for (let i = Math.max(0, edges.length - 200); i < edges.length - 1; i++) {
  if (edges[i].level !== 0 || edges[i + 1].level !== 1) continue;
  const low = edges[i], high = edges[i + 1];
  let nextLow = null;
  for (let j = i + 2; j < edges.length; j++) if (edges[j].level === 0) { nextLow = edges[j]; break; }
  if (!nextLow) continue;
  const off = high.cycle;
  const s = starts.filter((e) => e.cycle >= off && e.cycle <= off + 400 * CYC);
  if (!s.length) continue;
  pulses.push({
    pw: (off - low.cycle) / CYC,
    off2s1: (s[0].cycle - off) / CYC,
    gaps: s.slice(1).map((e, k) => (e.cycle - s[k].cycle) / CYC),
    period: (nextLow.cycle - low.cycle) / CYC,
    n: s.length,
  });
}
const tail = pulses.slice(-14);
console.log('--- pulses (last 14) ---');
for (const p of tail) {
  console.log(`pw=${p.pw.toFixed(2)} off2s1=${p.off2s1.toFixed(2)} n=${p.n} gaps=[${p.gaps.map((g) => g.toFixed(2)).join(',')}] period=${p.period.toFixed(1)}`);
}
const mean = (a) => a.reduce((x, y) => x + y, 0) / a.length;
console.log(`mean pw=${mean(tail.map((p) => p.pw)).toFixed(2)} mean off2s1=${mean(tail.map((p) => p.off2s1)).toFixed(2)} mean period=${mean(tail.map((p) => p.period)).toFixed(1)} samples=${mean(tail.map((p) => p.n))}`);
console.log(`pb2 edges=${edges.length} adc starts=${starts.length} audio edges=${sim.audioEdges} wdt=${sim.wdtTimeouts} lcdOverflow=${sim.lcdOverflows}`);
