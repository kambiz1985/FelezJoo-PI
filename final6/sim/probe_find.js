/* Find which SRAM word of the oracle holds the same value as the clone's
 * exported 'sum' at the same instant.  node probe_find.js [amp] */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const amp = +(process.argv[2] || 400);
function mk(hex, sym) {
  const s = new FelezSim({ hex, symbols: sym, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  for (let t = 0; t < 13000; t += 200) s.advance(200);
  return s;
}
const o = mk(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = mk(path.join(__dirname, '../hex/x3_335_clone_final.hex'), path.join(__dirname, 'symbols_fw.json'));
const sc = JSON.parse(fs.readFileSync(path.join(__dirname, 'symbols_fw.json'), 'utf8')).addr;
const r16 = (s, a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
o.advance(60); c.advance(60);
const target = r16(c, sc.sum);
console.log('clone sum =', target);
const hits = [];
for (let a = 0x100; a < 0x850; a++) if (r16(o, a) === target && r16(o, a + 1) !== target) hits.push('0x' + a.toString(16));
console.log('oracle words equal to it:', hits.join(' '));
