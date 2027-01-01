#!/usr/bin/env node
/* Temporary RE helper: log LCD character writes with PC and Z pointer. */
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
const sim = new FelezSim({
  hex: path.join(X3, 'x3_335_firmware_full.hex'),
  symbols: path.join(HERE, 'symbols_x3.json'),
  eeprom: loadEepHex(path.join(X3, 'x3_335_eeprom_full.hex')),
  skipDataSeed: true,
});
sim.stim.fbSatUs = 10; sim.stim.fbAmp = 400; sim.stim.fbDecay = 10; sim.stim.fbSign = -1;
sim.advance(11500);
let on = false;
const orig = sim.lcdByte.bind(sim);
sim.lcdByte = (b, rs) => {
  if (on && rs) {
    const pc = sim.cpu.pc * 2;
    const Z = sim.cpu.data[30] | (sim.cpu.data[31] << 8);
    console.log(`t=${(sim.cpu.cycles / 20000).toFixed(2)} ch=${JSON.stringify(String.fromCharCode(b & 0x7f))} pc=0x${pc.toString(16)} Z=0x${Z.toString(16)}`);
  }
  orig(b, rs);
};
sim.stim.tgt = { amp, tau, sign: 1 };
on = true;
sim.advance(300);
on = false;
console.log('LCD', JSON.stringify(sim.lcdText()));
