/* Compare the *sequence* of writes to two state bytes instead of sampling them:
 * the baseline ring index (oracle 0x062A, clone s_idx) and the wait counter
 * (oracle 0x0624, clone s_wait).  Sampling aliases with the 50 ms ticks; the
 * write sequence does not.
 *   node probe_seq.js [amp] [decay] [t0ms] [t1ms]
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
const [amp = 400, dec = 9.5, t0 = 14000, t1 = 2000] = process.argv.slice(2).map(Number);
const symf = path.join(__dirname, 'symbols_fw.json');
const sc = JSON.parse(fs.readFileSync(symf, 'utf8')).addr;
function mk(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  for (let t = 0; t < t0; t += 200) s.advance(200);
  s.stim.fbDecay = dec;
  return s;
}
const o = mk(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = mk(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
function watch(s, addr, out) {
  const prev = s.cpu.writeHooks[addr];
  s.cpu.writeHooks[addr] = (v, old, a, m) => { out.push(v); if (prev) return prev(v, old, a, m); };
}
const oi = [], ci = [], ow = [], cw = [];
watch(o, 0x062a, oi); watch(c, sc.idx, ci);
watch(o, 0x0624, ow); watch(c, sc.wait, cw);
o.advance(t1); c.advance(t1);
function cmp(name, a, b) {
  const n = Math.min(a.length, b.length);
  let k = 0;
  while (k < n && a[k] === b[k]) k++;
  console.log(name + ': writes ' + a.length + ' / ' + b.length + ', identical prefix ' + k +
              (k < n ? ', first diff oracle ' + a[k] + ' clone ' + b[k] : ''));
  if (k < n) {
    console.log('  oracle ' + a.slice(Math.max(0, k - 3), k + 8).join(','));
    console.log('  clone  ' + b.slice(Math.max(0, k - 3), k + 8).join(','));
  }
}
cmp('ring index', oi, ci);
cmp('wait      ', ow, cw);
