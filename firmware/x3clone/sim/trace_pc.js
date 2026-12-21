#!/usr/bin/env node
/* Temporary RE helper: dump the last N PCs when '!' is written to the LCD. */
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

const avr8js = require('../../../tools/vendor/avr8js/runtime/index.js');
const origAvrInstruction = avr8js.avrInstruction;
const ring = [];
let recording = false;
let dumpOnce = false;
const origRun = sim.runCycles.bind(sim);
// monkeypatch: wrap avrInstruction through a proxy is not possible (sim captured it),
// so instead replace sim.runCycles with our own copy.
const CYC_PER_MS = 20000;
sim.runCycles = function (n) {
  const cpu = this.cpu;
  const end = cpu.cycles + n;
  while (cpu.cycles < end) {
    if (recording) {
      ring.push(cpu.pc * 2);
      if (ring.length > 4000) ring.shift();
    }
    origAvrInstruction(cpu);
    cpu.tick();
    this.instrCount++;
  }
};
const origLcd = sim.lcdByte.bind(sim);
sim.lcdByte = (b, rs) => {
  if (rs && (b & 0x7f) === 0x21 && !dumpOnce) {
    dumpOnce = true;
    console.log('--- PC trace before "!" write');
    console.log(ring.slice(-700).map((p) => '0x' + p.toString(16)).join(' '));
  }
  origLcd(b, rs);
};
sim.stim.tgt = amp ? { amp, tau, sign: 1 } : null;
recording = true;
sim.advance(300);
console.log('LCD', JSON.stringify(sim.lcdText()));
