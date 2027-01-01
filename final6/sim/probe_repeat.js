/* Per-row key repeat: hold RIGHT (or LEFT) for holdms on one menu row and report
 * how far the value moved on each image.  Rows are reached with 200 ms presses
 * separated by 400 ms, verified on the LCD before the hold.
 *   node probe_repeat.js <row 0..10> [holdms] [RIGHT|LEFT]
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const row = +(process.argv[2] || 0), hold = +(process.argv[3] || 1000), KEY = process.argv[4] || 'RIGHT';
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const symf = path.join(__dirname, 'symbols_fw.json');
const sims = {};
for (const [tag, hex, sym] of [
  ['O', X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json'],
  ['C', path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf]]) {
  const s = new FelezSim({ hex, symbols: sym, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  s.T = 0; sims[tag] = s;
}
const adv = (ms) => { for (let i = 0; i < ms; i += 10) for (const t of ['O', 'C']) { sims[t].advance(10); sims[t].T += 10; } };
const press = (k, ms) => { for (const t of ['O', 'C']) sims[t].key(k, true); adv(ms); for (const t of ['O', 'C']) sims[t].key(k, false); adv(80); };
/* value of the selected row: the marker (\0) is on the selected line */
const val = (s) => {
  const l0 = s.lcd.grid[0].join(''), l1 = s.lcd.grid[1].join('');
  const sel = l1[0] === '\0' ? l1 : l0;
  const t = sel.replace(/\0/g, ' ');
  if (/OFF\s*$/.test(t)) return 0;
  const m = t.match(/\+?\s*(-?\d+)\s*$/) || t.match(/(-?\d+)/);
  return m ? +m[1] : NaN;
};
adv(12000);
press('OK', 150); adv(700);
for (let i = 0; i < row; i++) { press('DOWN', 200); adv(250); }
const name = (s) => s.lcd.grid[1].join('').replace(/\0/g, '>');
const v0 = { O: val(sims.O), C: val(sims.C) };
let prev = { O: v0.O, C: v0.C }, cnt = { O: 0, C: 0 };
for (const t of ['O', 'C']) sims[t].key(KEY, true);
/* count every change of the selected value: works even when the row wraps */
for (let i = 0; i < hold; i += 10) {
  adv(10);
  for (const t of ['O', 'C']) { const v = val(sims[t]); if (v !== prev[t]) { if (!isNaN(v)) cnt[t]++; prev[t] = v; } }
}
for (const t of ['O', 'C']) sims[t].key(KEY, false);
adv(600);
const v1 = { O: val(sims.O), C: val(sims.C) };
console.log(`  changes: O ${cnt.O}  C ${cnt.C}   period O ${(hold / Math.max(cnt.O, 1)).toFixed(0)} ms  C ${(hold / Math.max(cnt.C, 1)).toFixed(0)} ms`);
console.log(`row ${row} ${name(sims.O)}  ${KEY} held ${hold} ms`);
console.log(`  O ${v0.O} -> ${v1.O}  (delta ${v1.O - v0.O})`);
console.log(`  C ${v0.C} -> ${v1.C}  (delta ${v1.C - v0.C})   [${name(sims.C)}]`);
