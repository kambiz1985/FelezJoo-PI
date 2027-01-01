#!/usr/bin/env node
/* Temporary RE helper: find where 0x21 ('!') and 0x62B/0x63E/0x63F are written. */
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
const log = [];
for (let a = 0x100; a < 0x900; a++) {
  sim.cpu.writeHooks[a] = (v, o, addr) => {
    if (!on) return false;
    if (v === 0x21 || addr === 0x62b || addr === 0x63e || addr === 0x63f || addr === 0x654 || addr === 0x622 || addr === 0x623)
      log.push({ t: sim.cpu.cycles / 20000, pc: sim.cpu.pc * 2, addr, o, v });
    return false;
  };
}
sim.stim.tgt = amp ? { amp, tau, sign: 1 } : null;
on = true;
sim.advance(300);
on = false;
const seen = new Set();
for (const e of log) {
  const k = `${e.pc}:${e.addr}`;
  if (seen.has(k)) continue;
  seen.add(k);
  console.log(`t=${e.t.toFixed(1)} pc=0x${e.pc.toString(16)} [0x${e.addr.toString(16)}] ${e.o}->${e.v}`);
}
console.log('LCD', JSON.stringify(sim.lcdText()));
