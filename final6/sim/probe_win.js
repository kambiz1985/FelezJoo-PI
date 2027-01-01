/* Window bounds and the samples inside them, per frame, both images.
 *   original 0x2B00 (r26 = 0x061F = idx, r30 = 0x062D = win1); table at 0x046F
 *   clone    s_win0/s_win1 symbols, s_ring... table exported as 'fj_tbl'
 *   node probe_win.js [amp] [decay] [when]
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
const amp = +(process.argv[2] || 400), dec = +(process.argv[3] || 9.5), when = +(process.argv[4] || 13000);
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
o.pcWatch.set(0x2b2e >> 1, (cpu) => {
  const win1 = cpu.data[0x62d], sum = cpu.data[2] | (cpu.data[3] << 8);
  const tbl = []; for (let i = 0; i < 40; i++) tbl.push(w(o, 0x46f + 2 * i));
  ol.push({ win1, sum, idx0: cpu.data[0x62c], tbl: tbl.join(',') });
});
{
  const prev = c.cpu.writeHooks[sc.prev];
  c.cpu.writeHooks[sc.prev] = (v, old, a, m) => {
    const tbl = []; for (let i = 0; i < 40; i++) tbl.push(w(c, 0x0400 + 0)); // placeholder
    cl.push({ w0: c.cpu.data[sc.win0], w1: c.cpu.data[sc.win1], sum: w(c, sc.sum) });
    if (prev) return prev(v, old, a, m);
  };
}
for (let t = 0; t < 16100; t += 100) { o.advance(100); c.advance(100); if (t === 14000) { o.stim.fbDecay = dec; c.stim.fbDecay = dec; } }
const pick = (arr) => arr.filter((_, i) => i >= arr.length - 6);
console.log('O:', pick(ol).map(f => `idx0=${f.idx0} win1=${f.win1} sum=${f.sum}`).join(' | '));
console.log('C:', pick(cl).map(f => `w0=${f.w0} w1=${f.w1} sum=${f.sum}`).join(' | '));
console.log('O tbl head:', ol[ol.length - 1].tbl.split(',').slice(0, 20).join(','));
