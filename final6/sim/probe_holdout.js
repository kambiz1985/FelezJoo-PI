/* Held-out EEPROM comparison: same timeline, both images, LCD text + internals.
 *   node probe_holdout.js <eeprom.hex> [amp] [ms]
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const eef = process.argv[2] || (X + '/x3_reference/x3_335_eeprom_demo.hex');
const amp = +(process.argv[3] || 400), ms = +(process.argv[4] || 12000);
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(eef, 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const symf = path.join(__dirname, 'symbols_fw.json');
const sc = JSON.parse(fs.readFileSync(symf, 'utf8')).addr;
function mk(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const o = mk(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = mk(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
const w = (s, a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
const txt = (s) => s.lcd.grid.map(r => r.join('')).join('|');
let lo = '', lc = '', oe = [], ce = [];
let ow = '', cw = '';
for (let t = 0; t < ms; t += 10) {
  o.advance(10); c.advance(10);
  const a = txt(o); if (a !== lo) { lo = a; oe.push(t + ' ' + a); }
  const b = txt(c); if (b !== lc) { lc = b; ce.push(t + ' ' + b); }
  const ows = o.cpu.data[0x62c] + ':' + o.cpu.data[0x62d] + ' thr=' + (o.cpu.data[10] | (o.cpu.data[11] << 8));
  const cws = c.cpu.data[sc.win0] + ':' + c.cpu.data[sc.win1] + ' thr=' + w(c, sc.thr);
  if (ows !== ow) { ow = ows; oe.push(t + ' WIN ' + ows); }
  if (cws !== cw) { cw = cws; ce.push(t + ' WIN ' + cws); }
}
console.log('EEPROM:', path.basename(eef));
console.log('ORACLE events:', oe.length, ' CLONE events:', ce.length);
const n = Math.max(oe.length, ce.length);
for (let i = 0; i < Math.min(n, 24); i++) {
  const A = oe[i] || '', B = ce[i] || '';
  console.log((A === B ? '  = ' : '  ! ') + A.padEnd(46) + (A === B ? '' : '|| ' + B));
}
console.log('final LCD o:', JSON.stringify(txt(o)));
console.log('final LCD c:', JSON.stringify(txt(c)));
console.log('final O win/thr:', o.cpu.data[0x62c] + ':' + o.cpu.data[0x62d], w(o, 0x549).toString(16), o.cpu.data[10] | (o.cpu.data[11] << 8));
console.log('final C win/thr:', c.cpu.data[sc.win0] + ':' + c.cpu.data[sc.win1], w(c, sc.thr));
