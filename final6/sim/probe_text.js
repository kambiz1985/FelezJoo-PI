/* LCD text timeline of both images, 4 s .. 12 s.
 *   node probe_text.js [amp]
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
function newSim(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const o = newSim(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = newSim(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
const txt = (s) => s.lcd.grid.map(r => r.join('')).join('|');
const oe = [], ce = [];
let lo = '', lc = '';
for (let t = 0; t < 12000; t += 5) {
  o.advance(5); c.advance(5);
  const a = txt(o); if (a !== lo) { lo = a; if (t >= 4000) oe.push([t, a]); }
  const b = txt(c); if (b !== lc) { lc = b; if (t >= 4000) ce.push([t, b]); }
}
console.log('ORACLE (' + oe.length + ' changes):');
for (const x of oe) console.log('  ' + x[0] + ' ms  ' + JSON.stringify(x[1]));
console.log('CLONE (' + ce.length + ' changes):');
for (const x of ce) console.log('  ' + x[0] + ' ms  ' + JSON.stringify(x[1]));
