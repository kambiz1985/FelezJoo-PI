#!/usr/bin/env node
/* Temporary RE helper: log flash strings printed (lpm at 0x4844) with Z and caller.
 * node trace_str.js [amp] [tau] [noise] [soil] [ms]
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
const amp = +(process.argv[2] || 0), tau = +(process.argv[3] || 20);
const noise = +(process.argv[4] || 0), soil = +(process.argv[5] || 0);
const ms = +(process.argv[6] || 400);
const sim = new FelezSim({
  hex: path.join(X3, 'x3_335_firmware_full.hex'),
  symbols: path.join(HERE, 'symbols_x3.json'),
  eeprom: loadEepHex(path.join(X3, 'x3_335_eeprom_full.hex')),
  skipDataSeed: true,
});
sim.stim.fbSatUs = 10; sim.stim.fbAmp = 400; sim.stim.fbDecay = 10; sim.stim.fbSign = -1;
sim.stim.noise = noise; sim.stim.soil = soil;
sim.advance(11500);
let on = false;
const out = [];
const strings = {};
// Read flash byte helper
const flashByte = (a) => (sim.hex.mem[a >> 1] >> ((a & 1) * 8)) & 0xff;
function readStr(addr) {
  let s = '';
  for (let i = 0; i < 40; i++) { const c = flashByte(addr + i); if (!c) break; s += String.fromCharCode(c); }
  return s;
}
for (let a = 0x100; a < 0x900; a++) {
  sim.cpu.writeHooks[a] = (v, o, addr) => {
    if (on && sim.cpu.pc * 2 === 0x483e) {
      const Z = sim.cpu.data[30] | (sim.cpu.data[31] << 8);
      const s = readStr(Z);
      if (!strings[Z]) { strings[Z] = s; out.push({ t: sim.cpu.cycles / 20000, Z, s, ret: sim.cpu.data[0x8fd] | (sim.cpu.data[0x8fe] << 8) }); }
    }
    return false;
  };
}
sim.stim.tgt = amp ? { amp, tau, sign: 1 } : null;
on = true;
sim.advance(ms);
on = false;
for (const e of out) console.log(`t=${e.t.toFixed(1)} Z=0x${e.Z.toString(16)} ${JSON.stringify(e.s)}`);
console.log('LCD', JSON.stringify(sim.lcdText()));
