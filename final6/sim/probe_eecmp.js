/* Final EEPROM image, oracle vs clone, after the same timeline.
 *   node probe_eecmp.js <eeprom.hex> [ms]
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const eef = process.argv[2] || (X + '/x3_reference/x3_335_eeprom_full.hex');
const ms = +(process.argv[3] || 12000);
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(eef, 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const symf = path.join(__dirname, 'symbols_fw.json');
function mk(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const o = mk(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = mk(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
for (let t = 0; t < ms; t += 10) { o.advance(10); c.advance(10); }
const a = o.eepromBackend.memory, b = c.eepromBackend.memory;
const diffs = [];
for (let i = 0; i < 1024; i++) if ((a[i] | 0) !== (b[i] | 0)) diffs.push(i + ':O=' + (a[i] | 0).toString(16) + '/C=' + (b[i] | 0).toString(16));
console.log(path.basename(eef), 'EEPROM diffs:', diffs.length, diffs.slice(0, 10).join(' '));
console.log('O[0..7]:', Array.from(a.slice(0, 8)).map(x => (x | 0).toString(16)).join(' '));
console.log('C[0..7]:', Array.from(b.slice(0, 8)).map(x => (x | 0).toString(16)).join(' '));
