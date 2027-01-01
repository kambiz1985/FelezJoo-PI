/* When do win0/win1 (0x062C/0x062D) change in each image?
 *   node probe_wintime.js [amp]
 */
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
const symf = path.join(__dirname, 'symbols_fw.json');
const sc = JSON.parse(fs.readFileSync(symf, 'utf8')).addr;
function newSim(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const o = newSim(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = newSim(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
const oe = [], ce = [];
let lo = null, lc = null;
for (let t = 0; t < 11600; t += 5) {
  o.advance(5); c.advance(5);
  const a = o.cpu.data[0x62c] + ':' + o.cpu.data[0x62d];
  if (a !== lo) { lo = a; oe.push(t + ' ' + a); }
  const b = c.cpu.data[sc.win0] + ':' + c.cpu.data[sc.win1];
  if (b !== lc) { lc = b; ce.push(t + ' ' + b); }
}
console.log('ORACLE win0:win1 changes:', oe.join(' | '));
console.log('CLONE  win0:win1 changes:', ce.join(' | '));
