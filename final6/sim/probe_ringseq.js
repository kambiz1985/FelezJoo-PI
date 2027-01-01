/* Log every value written into the adaptive-baseline ring, per image, and report
 * the first frame where they differ.
 *   original 0x3E56 (std Z+1, r3) - Z = 0x054D + 2*idx
 *   clone    hook on the store of s_idx, then read s_ring[s_idx]
 *   node probe_ringseq.js [amp] [decay]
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
o.pcWatch = new Map();
o.pcWatch.set(0x3e56 >> 1, (cpu) => {
  const Z = cpu.data[30] | (cpu.data[31] << 8);
  const idx = (Z - 0x054d) >> 1;
  ol.push([idx, cpu.data[2] | (cpu.data[3] << 8), Z]);
});
for (let i = 0; i <= 90; i++) {          /* the write hook runs before the store: */
  const a = sc.ring + 2 * i + 1;         /* watch the high byte, low byte is already home */
  const prev = c.cpu.writeHooks[a];
  c.cpu.writeHooks[a] = (v, old, ad, m) => {
    cl.push([i, c.cpu.data[a - 1] | (v << 8), a]);
    if (prev) return prev(v, old, ad, m);
  };
}
const T = 14600;
for (let t = 0; t < T; t += 200) {
  o.advance(200); c.advance(200);
  if (t === 14000) { o.stim.fbDecay = dec; c.stim.fbDecay = dec; }
}
const ov = ol.filter(x => x[1]), cv = cl.filter(x => x[1]);
console.log('oracle nonzero ring writes:', ov.length, ' clone nonzero:', cv.length);
ol.length = 0; cl.length = 0; ol.push(...ov); cl.push(...cv);
let firstBad = -1;
for (let k = 0; k < Math.min(ol.length, cl.length); k++)
  if (ol[k][0] !== cl[k][0] || ol[k][1] !== cl[k][1]) { firstBad = k; break; }
console.log('first divergence at write #' + firstBad);
if (firstBad >= 0) {
  for (let k = Math.max(0, firstBad - 3); k < Math.min(firstBad + 4, Math.min(ol.length, cl.length)); k++)
    console.log('  #' + k, 'oracle idx=' + ol[k][0] + ' v=' + ol[k][1] + ' Z=' + ol[k][2].toString(16),
                '| clone idx=' + cl[k][0] + ' v=' + cl[k][1] + ' a=' + cl[k][2].toString(16));
}
console.log('O:', ol.map(x => x[0] + '=' + x[1]).join(' '));
console.log('C:', cl.map(x => x[0] + '=' + x[1]).join(' '));
if (0) {
  console.log('  sequences agree for the first', Math.min(ol.length, cl.length), 'writes');
  console.log('  tail oracle:', ol.slice(-3).map(x => x[0] + '=' + x[1]).join(' '));
  console.log('  tail clone :', cl.slice(-3).map(x => x[0] + '=' + x[1]).join(' '));
}
