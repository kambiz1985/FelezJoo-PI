/* Compare the named search-state words of the oracle and the clone at the same
 * instant of the stimulus, to find the first word that diverges.
 *   node probe_state.js [amp] [decay] [t0ms] [t1ms]
 * Both symbol files are read: firmware/x3clone/sim/symbols_x3.json (oracle) and
 * final6/sim/symbols_fw.json (clone).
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
const [amp = 400, dec = 9.5, t0 = 14000, t1 = 4000] = process.argv.slice(2).map(Number);
const so = JSON.parse(fs.readFileSync(X + '/sim/symbols_x3.json', 'utf8')).addr;
const sc = JSON.parse(fs.readFileSync(path.join(__dirname, 'symbols_fw.json'), 'utf8')).addr;
function mk(hex, sym) {
  const s = new FelezSim({ hex, symbols: sym, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  for (let t = 0; t < t0; t += 200) s.advance(200);
  s.stim.fbDecay = dec;
  return s;
}
const o = mk(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = mk(path.join(__dirname, '../hex/x3_335_clone_final.hex'), path.join(__dirname, 'symbols_fw.json'));
const keys = ['thr', 'avg', 'sum', 'idx', 'ring', 'prev', 'iron', 'win0', 'win1', 'batt', 'stage'];
const first = {};
let rows = 0, bad = {};
for (let t = 0; t < t1; t += 50) {
  o.advance(50); c.advance(50);
  const r = [];
  for (const k of keys) {
    if (!(k in so) || !(k in sc)) continue;
    const vo = o.cpu.data[so[k]], vc = c.cpu.data[sc[k]];
    if (vo !== vc) { bad[k] = (bad[k] || 0) + 1; if (!(k in first)) first[k] = { t: t / 1000, o: vo, c: vc }; }
    r.push(k + '=' + vo + '/' + vc);
  }
  if (rows < 1 && t === 0) console.log(r.join(' '));
  rows++;
}
console.log('mismatch counts over ' + rows + ' samples of 50 ms:');
for (const k of keys) if (bad[k]) console.log('  ' + k + ': ' + bad[k] + '  first at t=' + first[k].t + 's  oracle ' + first[k].o + ' clone ' + first[k].c);
if (!Object.keys(bad).length) console.log('  none');
