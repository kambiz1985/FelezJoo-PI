/* Contrast-screen scenario, oracle vs clone: same EEPROM, OK pressed at okAt.
 *   node probe_contrast.js <eeprom.hex> <okAtMs> [ms]
 * Compares the LCD event list (time + text) and the whole EEPROM afterwards.
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const ef = process.argv[2] || '/tmp/eep_blank.hex';
const okAt = +(process.argv[3] || 6000), ms = +(process.argv[4] || 20000);
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(ef, 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const symf = path.join(__dirname, 'symbols_fw.json');
const sc = JSON.parse(fs.readFileSync(symf, 'utf8')).addr;
function mk(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const o = mk(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = mk(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
const txt = (s) => s.lcd.grid.map(r => r.join('')).join('|');
/* Sample every 100 ms and keep only the stable states: both LCD drivers write
 * character by character, so raw event counts are not comparable. */
const ev = { O: [], C: [] };
let lo = '', lc = '', pressedO = false, pressedC = false;
for (let t = 0; t < ms; t += 10) {
  o.advance(10); c.advance(10);
  if (t % 100 === 0) {
    const a = txt(o); if (a !== lo) { lo = a; ev.O.push(t + ' ' + a); }
    const b = txt(c); if (b !== lc) { lc = b; ev.C.push(t + ' ' + b); }
  }
  if (okAt && !pressedO && t >= okAt) { pressedO = true; o.pressKey('OK', 120); }
  if (okAt && !pressedC && t >= okAt) { pressedC = true; c.pressKey('OK', 120); }
}
console.log(path.basename(ef), 'OK at', okAt, 'ms');
console.log('LCD events: O', ev.O.length, ' C', ev.C.length);
const n = Math.min(ev.O.length, ev.C.length);
let same = 0, shown = 0;
for (let i = 0; i < n; i++) {
  if (ev.O[i] === ev.C[i]) { same++; continue; }
  if (shown++ < 6) console.log('  ! O ' + ev.O[i] + '\n    C ' + ev.C[i]);
}
console.log('identical events:', same, '/', n, ' (extra: O', ev.O.length - n, ' C', ev.C.length + ')');
/* The prompt runs on 250 ms ticks, so times can shift by one tick; the *order*
 * of the states is what must match.  Compare the de-duplicated text sequences. */
const seq = (e) => { const r = []; for (const x of e) { const t = x.slice(x.indexOf(' ') + 1); if (r[r.length - 1] !== t) r.push(t); } return r; };
const so = seq(ev.O), sci = seq(ev.C);
let k = 0, bad = 0;
for (let i = 0; i < so.length; i++) { if (so[i] === sci[k]) k++; else if (bad++ < 5) console.log('  seq !  O ' + so[i]); }
console.log('text sequence: O', so.length, ' C', sci.length, ' in-order matches', k, bad ? ('breaks ' + bad) : '');
const w = (s, a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
console.log('final LCD O', JSON.stringify(txt(o)));
console.log('          C', JSON.stringify(txt(c)));
console.log('O win', o.cpu.data[0x62c] + ':' + o.cpu.data[0x62d], 'thr', w(o, 10),
            '| C win', c.cpu.data[sc.win0] + ':' + c.cpu.data[sc.win1], 'thr', w(c, sc.thr));
const a = o.eepromBackend.memory, b = c.eepromBackend.memory, d = [];
for (let i = 0; i < 1024; i++) if ((a[i] | 0) !== (b[i] | 0)) d.push(i + ':O=' + (a[i] | 0).toString(16) + '/C=' + (b[i] | 0).toString(16));
console.log('EEPROM diffs:', d.length, d.slice(0, 8).join(' '));
