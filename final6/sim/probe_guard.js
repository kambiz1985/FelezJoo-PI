/* Marker/flash self-test guard: oracle vs clone, LCD + win + thr timeline.
 *   node probe_guard.js <oracle.hex> [amp] [ms]
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const hex = process.argv[2] || (X + '/x3_reference/x3_335_firmware_full.hex');
const amp = +(process.argv[3] || 400), ms = +(process.argv[4] || 14000);
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const symf = path.join(__dirname, 'symbols_fw.json');
const sc = JSON.parse(fs.readFileSync(symf, 'utf8')).addr;
function mk(h, symbols) {
  const s = new FelezSim({ hex: h, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const PATCH_TOP = process.argv[6] === 'top';   /* put a 0x00 byte at flash 0x7001 */
const o = mk(hex, X + '/sim/symbols_x3.json');
const chex = process.argv[5] || path.join(__dirname, '../hex/x3_335_clone_final.hex');
const c = mk(chex, symf);
if (PATCH_TOP) for (const s of [o, c]) s.cpu.progMem[0x7001 >> 1] &= 0x00FF;
const txt = (s) => s.lcd.grid.map(r => r.join('')).join('|');
let lo = '', lc = '';
const ev = [];
for (let t = 0; t < ms; t += 10) {
  o.advance(10); c.advance(10);
  const a = txt(o); if (a !== lo) { lo = a; ev.push('O t=' + t + ' LCD ' + JSON.stringify(a)); }
  const b = txt(c); if (b !== lc) { lc = b; ev.push('C t=' + t + ' LCD ' + JSON.stringify(b)); }
}
const w = (s, a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
console.log('oracle hex:', path.basename(hex), ' clone hex:', path.basename(chex));
console.log(ev.slice(-8).join('\n'));
console.log('O: win', o.cpu.data[0x62c] + ':' + o.cpu.data[0x62d], 'marker', w(o, 0x549).toString(16), 'thr', w(o, 0x10 >> 1 === 0 ? 0 : 10) | (o.cpu.data[11] << 8), 'flag628', o.cpu.data[0x628]);
console.log('C: win', c.cpu.data[sc.win0] + ':' + c.cpu.data[sc.win1], 'marker', w(c, 0x549).toString(16), 'thr', w(c, sc.thr), 'flag628', '-');
console.log('final LCD o', JSON.stringify(txt(o)));
console.log('final LCD c', JSON.stringify(txt(c)));
