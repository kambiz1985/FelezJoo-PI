/* Per-frame (sum, avg, thr, prev) trace of both images, cycle-stamped.
 *   original: 0x2B54 movw r2,r30 (avg ready), frame base Y
 *   clone   : write of s_prev (end of the same block)
 *   node probe_frame2.js [amp] [decay] [ms]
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
const amp = +(process.argv[2] || 400), dec = +(process.argv[3] || 9.5), ms = +(process.argv[4] || 3000);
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
const ol = [], cl = [];
o.pcWatch = new Map();
o.pcWatch.set(0x2b54 >> 1, (cpu) => {
  const Y = cpu.data[28] | (cpu.data[29] << 8);
  ol.push({ cyc: cpu.cycles, sum: w(o, Y + 42), avg: cpu.data[2] | (cpu.data[3] << 8),
            thr: cpu.data[10] | (cpu.data[11] << 8), prev: w(o, Y + 44) });
});
{
  const prev = c.cpu.writeHooks[sc.prev];
  c.cpu.writeHooks[sc.prev] = (v, old, a, m) => {
    cl.push({ cyc: c.cpu.cycles, sum: w(c, sc.sum), avg: w(c, sc.avg), thr: w(c, sc.thr), prev: w(c, sc.prev) });
    if (prev) return prev(v, old, a, m);
  };
}
for (let t = 0; t < 14000; t += 200) { o.advance(200); c.advance(200); }
o.stim.fbDecay = dec; c.stim.fbDecay = dec;
ol.length = 0; cl.length = 0;
for (let t = 0; t < ms; t += 250) { o.advance(250); c.advance(250); }
console.log('frames oracle', ol.length, 'clone', cl.length);
const n = Math.min(ol.length, cl.length);
let bad = -1;
for (let k = 0; k < n; k++) {
  const O = ol[k], C = cl[k];
  if (O.sum !== C.sum || O.avg !== C.avg || O.thr !== C.thr || O.prev !== C.prev) { bad = k; break; }
}
console.log('first per-frame divergence at frame #' + bad);
for (let k = Math.max(0, bad - 2); k < Math.min(bad + 3, n); k++) {
  const O = ol[k], C = cl[k];
  console.log('  #' + k, 'O sum=' + O.sum + ' avg=' + O.avg + ' thr=' + O.thr + ' prev=' + O.prev,
              '| C sum=' + C.sum + ' avg=' + C.avg + ' thr=' + C.thr + ' prev=' + C.prev);
}
console.log('  last: O', ol[n - 1].sum, ol[n - 1].avg, ol[n - 1].thr, '| C', cl[n - 1].sum, cl[n - 1].avg, cl[n - 1].thr);
