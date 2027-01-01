/* Frame-by-frame window-sum comparison over the whole balance/detect phase.
 *   original 0x2B2E (sum=r3:r2, win0=0x062C, win1=0x062D, thr=r10:r11, table 0x046F)
 *   clone    write of fj_dbg_avg (sum/avg/thr current, win0/win1, fj_tbl 0x0360)
 *   node probe_framescan.js [amp] [decay] [t0] [t1]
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
const amp = +(process.argv[2] || 400), dec = +(process.argv[3] || 9.5);
const symf = path.join(__dirname, 'symbols_fw.json');
const sc = JSON.parse(fs.readFileSync(symf, 'utf8')).addr;
function newSim(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const o = newSim(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = newSim(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
const w = (s, a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
const tblOf = (s, base) => Array.from({ length: 44 }, (_, i) => w(s, base + 2 * i));
const ol = [], cl = [];
o.pcWatch = new Map();
o.pcWatch.set(0x2b2e >> 1, (cpu) => {
  const Y = cpu.data[28] | (cpu.data[29] << 8);
  ol.push({ t: cpu.cycles / 20000, w0: cpu.data[0x62c], w1: cpu.data[0x62d],
            sum: cpu.data[2] | (cpu.data[3] << 8), prev: w(o, Y + 44),
            thr: cpu.data[10] | (cpu.data[11] << 8), tbl: tblOf(o, 0x46f) });
});
{
  const prev = c.cpu.writeHooks[sc.avg];
  c.cpu.writeHooks[sc.avg] = (v, old, a, m) => {
    cl.push({ t: c.cpu.cycles / 20000, w0: c.cpu.data[sc.win0], w1: c.cpu.data[sc.win1],
              sum: w(c, sc.sum), avg: v | (c.cpu.data[sc.avg + 1] << 8),
              thr: w(c, sc.thr), tbl: tblOf(c, 0x0360) });
    if (prev) return prev(v, old, a, m);
  };
}
for (let t = 0; t < 14400; t += 20) { o.advance(20); c.advance(20); if (t === 14000) { o.stim.fbDecay = dec; c.stim.fbDecay = dec; } }
console.log('frames with a nonzero window: O', ol.filter(f => f.sum).length, ' C', cl.filter(f => f.sum).length);
const O = ol.filter(f => f.sum), C = cl.filter(f => f.sum);
let best = null;
for (let d = -4; d <= 4; d++) {
  let bad = 0, n = 0;
  for (let k = 0; k < O.length; k++) {
    const j = k + d; if (j < 0 || j >= C.length) continue;
    n++; if (O[k].sum !== C[j].sum) bad++;
  }
  console.log('  offset ' + d + ': ' + bad + ' / ' + n + ' frames differ');
  if (!best || bad < best.bad) best = { d, bad };
}
console.log('best offset', best.d, 'mismatches', best.bad);
let shown = 0;
for (let k = 0; k < O.length; k++) {
  const j = k + best.d; if (j < 0 || j >= C.length) continue;
  const A = O[k], B = C[j];
  if (A.sum === B.sum) continue;
  if (shown++ >= 6) break;
  const td = [];
  for (let i = 0; i < 44; i++) if (A.tbl[i] !== B.tbl[i]) td.push(i + ':' + A.tbl[i] + '/' + B.tbl[i]);
  console.log('#O' + k + ' t=' + A.t.toFixed(1) + ' win=' + A.w0 + '..' + A.w1 + ' sum=' + A.sum + ' prev=' + A.prev + ' thr=' + A.thr +
              '  | C t=' + B.t.toFixed(1) + ' win=' + B.w0 + '..' + B.w1 + ' sum=' + B.sum + ' thr=' + B.thr);
  console.log('   table diffs (' + td.length + '): ' + td.slice(0, 8).join(' '));
}
