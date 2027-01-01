#!/usr/bin/env node
/* Temporary RE helper: trace x3 decision-path RAM + audio register writes.
 * node trace_x3.js [amp] [tau] [noise] [soil]
 */
'use strict';
const fs = require('fs');
const path = require('path');
const { FelezSim } = require('./felezsim.js');
const HERE = __dirname;
const X3 = path.join(HERE, '..', 'x3_reference');

function loadEepHex(file) {
  const mem = new Uint8Array(1024).fill(0xff);
  for (const line of fs.readFileSync(file, 'utf8').split(/\r?\n/)) {
    if (!line.startsWith(':')) continue;
    const n = parseInt(line.slice(1, 3), 16), a = parseInt(line.slice(3, 7), 16);
    const t = parseInt(line.slice(7, 9), 16);
    if (t) continue;
    for (let i = 0; i < n; i++) mem[a + i] = parseInt(line.slice(9 + 2 * i, 11 + 2 * i), 16);
  }
  return mem;
}
const amp = +(process.argv[2] || 140), tau = +(process.argv[3] || 20);
const noise = +(process.argv[4] || 0), soil = +(process.argv[5] || 0);

const sim = new FelezSim({
  hex: path.join(X3, 'x3_335_firmware_full.hex'),
  symbols: path.join(HERE, 'symbols_x3.json'),
  eeprom: loadEepHex(path.join(X3, 'x3_335_eeprom_full.hex')),
  skipDataSeed: true,
});
sim.stim.fbSatUs = 10; sim.stim.fbAmp = 400; sim.stim.fbDecay = 10; sim.stim.fbSign = -1;
sim.stim.noise = noise; sim.stim.soil = soil;
sim.advance(11500);

const WATCH = [];
for (let a = 0x61b; a <= 0x61e; a++) WATCH.push(a);
for (let a = 0x622; a <= 0x62e; a++) WATCH.push(a);
for (let a = 0x53d; a <= 0x542; a++) WATCH.push(a);
for (let a = 0x54d; a <= 0x558; a++) WATCH.push(a);
WATCH.push(0xb0, 0xb1, 0xb2, 0xb3);   // TCCR2A/B, OCR2A/B
WATCH.push(0x2b3, 0x2b4, 0x2b5, 0x2b6);
const log = [];
for (const a of WATCH) {
  sim.cpu.writeHooks[a] = (v, old, addr) => {
    log.push({ t: sim.cpu.cycles / 20000, pc: sim.cpu.pc * 2, addr, old, v });
    return false;
  };
}
sim.stim.tgt = { amp, tau, sign: 1 };
sim.advance(600);
for (const e of log) {
  console.log(`t=${e.t.toFixed(2).padStart(9)} pc=0x${e.pc.toString(16).padStart(4, '0')} [0x${e.addr.toString(16)}] ${e.old}->${e.v}`);
}
console.log('LCD', JSON.stringify(sim.lcdText()));
