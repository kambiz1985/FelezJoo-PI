/* Register-level comparison of the window sum, the 2-frame average and the
 * baseline threshold.
 *
 * The original keeps its hot state in registers, so RAM comparison is useless:
 *   0x2B2E  std Y+42, r2   -> r3:r2 = window sum, Y = frame base
 *   0x2B54  movw r2, r30   -> r3:r2 = avg  = (sum + prev) >> 1
 *   0x2CBC  mov r30,r17 / add r30,r2 -> r17 = neg_th, r3:r2 = avg, r11:r10 = thr
 * The clone exports fj_dbg_sum, fj_dbg_avg and s_thr, so the two can be
 * compared at every 50 ms tick of an identical stimulus.
 *
 *   node probe_reg.js [amp] [decay] [t0ms] [t1ms]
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
const sym = path.join(__dirname, 'symbols_fw.json');
const sc = JSON.parse(fs.readFileSync(sym, 'utf8')).addr;
function mk(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  for (let t = 0; t < t0; t += 200) s.advance(200);
  s.stim.fbDecay = dec;
  return s;
}
const o = mk(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = mk(path.join(__dirname, '../hex/x3_335_clone_final.hex'), sym);
const r16 = (s, a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);

/* ---- oracle: catch the registers at the two anchor instructions ---- */
const O = { sum: null, avg: null, thr: null, neg: null, ybase: null, cyc: 0 };
o.pcWatch = new Map();
o.pcWatch.set(0x2b2e >> 1, (cpu) => {
  O.sum = cpu.data[2] | (cpu.data[3] << 8);
  O.ybase = cpu.data[28] | (cpu.data[29] << 8);
});
o.pcWatch.set(0x2cbc >> 1, (cpu) => {
  O.avg = cpu.data[2] | (cpu.data[3] << 8);
  O.thr = cpu.data[10] | (cpu.data[11] << 8);
  O.neg = cpu.data[17];
  O.cyc = cpu.cycles;
});

const keys = ['sum', 'avg', 'thr'];
/* the baseline ring: oracle 0x054F + 2i, clone s_ring[i+1] = ring + 2(i+1) */
const RINGO = 0x054f;
const ringBad = {};
let ringFirst = null;
function ringCmp(i) {
  const a = r16(o, RINGO + 2 * (i - 1)), b = r16(c, sc.ring + 2 * i);
  if (a !== b) {
    ringBad[i] = (ringBad[i] || 0) + 1;
    if (!ringFirst) ringFirst = { i, t: null, o: a, c: b };
  }
}
const extra = { n: 0, wait: 0, idx: 0 };
const bad = { sum: 0, avg: 0, thr: 0 }, first = {};
let n = 0, equal = 0, yb = null, ybw = null;
for (let t = 0; t < t1; t += 50) {
  o.advance(50); c.advance(50); n++;
  if (!O.sum) continue;
  if (yb === null && O.ybase) {
    yb = O.ybase;
    console.log('oracle frame base Y = 0x' + yb.toString(16) +
                '  -> sum at 0x' + ((yb + 42) & 0xffff).toString(16) +
                ', prev at 0x' + ((yb + 44) & 0xffff).toString(16) +
                ', accumulator at 0x' + ((yb + 32) & 0xffff).toString(16));
    ybw = r16(o, yb + 42);
  }
  for (let i = 1; i <= 90; i++) ringCmp(i);
  const no = o.cpu.data[0x62b], nc = r16(c, sc.ring) ? 0 : 0;   /* n only in the oracle */
  const wo = o.cpu.data[0x624], wc = c.cpu.data[sc.wait];
  const io = o.cpu.data[0x62a], ic = c.cpu.data[sc.idx];
  if (no) extra.n = no;
  if (wo !== wc) extra.wait++;
  if (io !== ic) extra.idx++;
  const cv = { sum: r16(c, sc.sum), avg: r16(c, sc.avg), thr: r16(c, sc.thr) };
  const ov = { sum: O.sum, avg: O.avg, thr: O.thr };
  let ok = true;
  for (const k of keys) if (cv[k] !== ov[k]) {
    ok = false; bad[k]++;
    if (!first[k]) first[k] = { t: t / 1000, o: ov[k], c: cv[k] };
  }
  if (ok) equal++;
}
console.log('ticks compared: ' + n + ', all three equal: ' + equal);
for (const k of keys) {
  if (bad[k]) console.log('  ' + k + ': ' + bad[k] + ' mismatches, first at t=' +
    first[k].t + 's oracle ' + first[k].o + ' clone ' + first[k].c);
  else console.log('  ' + k + ': identical');
}
console.log('oracle n (0x062B) = ' + extra.n + ', wait mismatches ' + extra.wait + ', idx mismatches ' + extra.idx);
{
  const ks = Object.keys(ringBad);
  console.log('ring slots that differ: ' + (ks.length ? ks.join(',') : 'none'));
  if (ringFirst) console.log('  first: slot ' + ringFirst.i + ' oracle ' + ringFirst.o + ' clone ' + ringFirst.c);
}
console.log('oracle last: sum=' + O.sum + ' avg=' + O.avg + ' thr=' + O.thr + ' neg_th=' + O.neg);
console.log('clone  last: sum=' + r16(c, sc.sum) + ' avg=' + r16(c, sc.avg) + ' thr=' + r16(c, sc.thr));
