#!/usr/bin/env node
/* Temporary RE helper: dump detection-stage registers at key store points.
 * node trace_regs.js [amp] [tau] [noise] [soil] [ms]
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
const ms = +(process.argv[6] || 600);
const sim = new FelezSim({
  hex: path.join(X3, 'x3_335_firmware_full.hex'),
  symbols: path.join(HERE, 'symbols_x3.json'),
  eeprom: loadEepHex(path.join(X3, 'x3_335_eeprom_full.hex')),
  skipDataSeed: true,
});
sim.stim.fbSatUs = 10; sim.stim.fbAmp = 400; sim.stim.fbDecay = 10; sim.stim.fbSign = -1;
sim.stim.noise = noise; sim.stim.soil = soil;
sim.advance(11500);
const d = () => sim.cpu.data;
const r16 = (a) => d()[a] | (d()[a + 1] << 8);
const s16 = (v) => (v >= 0x8000 ? v - 0x10000 : v);
const r32 = (lo) => { const v = d()[lo] | (d()[lo + 1] << 8) | (d()[lo + 2] << 16) | (d()[lo + 3] << 24); return v; };
const regs = () => Array.from({ length: 32 }, (_, i) => d()[i]);

function snap(tag) {
  const g = regs();
  const ring = [];
  for (let i = 0; i < 6; i++) ring.push(s16(r16(0x54d + 2 * i)));
  console.log(`--- ${tag} t=${(sim.cpu.cycles / 20000).toFixed(1)} A=${d()[0x62c]} B=${d()[0x62d]} p549=${r16(0x549)}`);
  console.log(`  sum=${s16(r16(0x2b3))} prev=${s16(r16(0x2b5))} r3:r2=${s16(r16(2))} thr(r11:r10)=${s16(r16(10))} r17=${g[17]}`);
  console.log(`  ring=${JSON.stringify(ring)} flag062B=${d()[0x62b]} mag053D=${s16(r16(0x53d))} flag053F=${r16(0x53f)} c61B=${r16(0x61b)} c61D=${r16(0x61d)} v11D=${r16(0x11d)}`);
  console.log(`  r16=${g[16]} r17=${g[17]} r10:r11=${s16(r16(10))} 63E=${d()[0x63e]} 63F=${d()[0x63f]}`);
  const s2 = (a) => { let t=''; for (let i=0;i<16;i++){ const c=d()[a+i]; t += (c>=32&&c<127)?String.fromCharCode(c):'.'; } return t; };
  console.log(`  ram43A=${JSON.stringify(s2(0x43a))} ram44B=${JSON.stringify(s2(0x44b))} ram457=${JSON.stringify(s2(0x457))}`);
}

/* hook the sum store (0x2b2e writes 0x2b3) and the flag store (0x2cd0 writes 0x62b) */
sim.cpu.writeHooks[0x2b3] = (v, o) => { snap('sum-store'); return false; };
sim.stim.tgt = amp ? { amp, tau, sign: 1 } : null;
sim.advance(ms);
console.log('LCD', JSON.stringify(sim.lcdText()));
