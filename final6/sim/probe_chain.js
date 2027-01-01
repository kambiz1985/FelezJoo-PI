/* Per-frame chain in both images inside one window:
 *   original 0x2B2E sum, 0x2B5E avg (r2:r3), 0x2D1A mag, 0x392C mag/3
 *   clone    s_sum/s_avg/s_thr at the s_prev store, s_mag3 writes
 *   node probe_chain.js [amp] [decay]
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
const ol = [], cl = [];
let cur = null;
o.pcWatch = new Map();
o.pcWatch.set(0x2b2e >> 1, (cpu) => { cur = { sum: cpu.data[2] | (cpu.data[3] << 8) }; });
o.pcWatch.set(0x2b5e >> 1, (cpu) => { if (cur) { cur.avg = cpu.data[2] | (cpu.data[3] << 8); cur.thr = cpu.data[10] | (cpu.data[11] << 8); cur.mag = null; ol.push(cur); } });
o.pcWatch.set(0x2d1c >> 1, (cpu) => { const m = cpu.data[30] | (cpu.data[31] << 8); for (let i = ol.length - 1; i >= 0; i--) if (ol[i].mag == null) { ol[i].mag = m; break; } });
const w = (a) => c.cpu.data[a] | (c.cpu.data[a + 1] << 8);
{
  const prev = c.cpu.writeHooks[sc.prev];
  c.cpu.writeHooks[sc.prev] = (v, old, a, m) => {
    cl.push({ sum: w(sc.sum), avg: w(sc.avg), thr: w(sc.thr) });
    if (prev) return prev(v, old, a, m);
  };
}
for (let t = 0; t < 14000; t += 200) { o.advance(200); c.advance(200); }
o.stim.fbDecay = dec; c.stim.fbDecay = dec;
ol.length = 0; cl.length = 0;
for (let t = 0; t < 500; t += 100) { o.advance(100); c.advance(100); }
console.log('O:', ol.slice(-6).map(f => `sum=${f.sum} avg=${f.avg} thr=${f.thr} mag=${f.mag}`).join(' | '));
console.log('C:', cl.slice(-8).map(f => `sum=${f.sum} avg=${f.avg} thr=${f.thr}`).join(' | '));
