/* Edit one menu row on both images, exit with OK, compare LCD and the whole EEPROM.
 *   node probe_menuedit.js <row:0..10> <presses> [eeprom.hex]
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const row = +(process.argv[2] || 10), presses = +(process.argv[3] || 1);
const ef = process.argv[4] || (X + '/x3_reference/x3_335_eeprom_full.hex');
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(ef, 'utf8').split(/\r?\n/)) {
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
const txt = (s) => s.lcd.grid.map(r => r.join('')).join('|');
for (let t = 0; t < 12000; t += 10) { o.advance(10); c.advance(10); }
for (const s of [o, c]) s.pressKey('OK', 120);
for (let t = 0; t < 400; t += 10) { o.advance(10); c.advance(10); }
for (let i = 0; i < row; i++) { o.pressKey('DOWN', 120); c.pressKey('DOWN', 120); for (let t = 0; t < 300; t += 10) { o.advance(10); c.advance(10); } }
for (let i = 0; i < presses; i++) { o.pressKey('RIGHT', 120); c.pressKey('RIGHT', 120); for (let t = 0; t < 250; t += 10) { o.advance(10); c.advance(10); } }
console.log('row', row, 'after RIGHT  O', JSON.stringify(txt(o)));
console.log('               C', JSON.stringify(txt(c)));
for (const s of [o, c]) s.pressKey('OK', 120);
for (let t = 0; t < 800; t += 10) { o.advance(10); c.advance(10); }
console.log('after OK exit  O', JSON.stringify(txt(o)));
console.log('               C', JSON.stringify(txt(c)));
const a = o.eepromBackend.memory, b = c.eepromBackend.memory;
const d = [];
for (let i = 0; i < 1024; i++) if ((a[i] | 0) !== (b[i] | 0)) d.push(i + ':O=' + (a[i] | 0).toString(16) + '/C=' + (b[i] | 0).toString(16));
console.log('EEPROM diffs:', d.length, d.slice(0, 8).join(' '));
console.log('O[0..15]', Array.from(a.slice(0, 16)).map(x => (x | 0).toString(16)).join(' '));
console.log('C[0..15]', Array.from(b.slice(0, 16)).map(x => (x | 0).toString(16)).join(' '));
