/* Compare each baseline-update step (divisor, 32-bit sum, new thr, ring) between
 * the original and the clone.
 *   original: 0x3EC8 holds (r30 = phase-1, Y = frame) just before the divide
 *   clone   : hook the write of s_thr, s_idx gives the ring population
 *   node probe_ringupd.js [amp] [decay] [secs]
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
const secs = +(process.argv[4] || 2);
const symf = path.join(__dirname, 'symbols_fw.json');
const sc = JSON.parse(fs.readFileSync(symf, 'utf8')).addr;
function newSim(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const o = newSim(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = newSim(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
const ringO = (cpu) => { const a = []; for (let i = 0; i <= 95; i++) a.push(cpu.data[0x54d + 2 * i] | (cpu.data[0x54e + 2 * i] << 8)); return a; };
const ringC = (cpu) => { const a = []; for (let i = 0; i <= 95; i++) a.push(cpu.data[sc.ring + 2 * i] | (cpu.data[sc.ring + 2 * i + 1] << 8)); return a; };
const ol = [], cl = [];
o.pcWatch = new Map();
o.pcWatch.set(0x3ec8 >> 1, (cpu) => {
  const Y = cpu.data[28] | (cpu.data[29] << 8);
  const sum = cpu.data[Y + 32] | (cpu.data[Y + 33] << 8) | (cpu.data[Y + 34] << 16) | (cpu.data[Y + 35] << 24);
  ol.push({ div: cpu.data[30], sum, ring: ringO(cpu), idx: cpu.data[0 + 0] });
});
{
  const prev = c.cpu.writeHooks[sc.thr];
  c.cpu.writeHooks[sc.thr] = (v, old, a, m) => {
    cl.push({ thr: v | (c.cpu.data[sc.thr + 1] << 8), idx: c.cpu.data[sc.idx], ring: ringC(c.cpu) });
    if (prev) return prev(v, old, a, m);
  };
}
for (let t = 0; t < 14000; t += 200) { o.advance(200); c.advance(200); }
o.stim.fbDecay = dec; c.stim.fbDecay = dec;
ol.length = 0; cl.length = 0;
for (let t = 0; t < secs * 1000; t += 250) { o.advance(250); c.advance(250); }
console.log('oracle updates:', ol.length, ' clone thr writes:', cl.length);
const n = Math.min(ol.length, cl.length);
for (let k = 0; k < Math.min(n, 4); k++) {
  const O = ol[k], C = cl[k];
  let bad = -1;
  for (let i = 1; i <= 90; i++) if (O.ring[i] !== C.ring[i]) { bad = i; break; }
  console.log('#' + k, 'oracle div=' + O.div + ' sum=' + O.sum + ' | clone thr=' + C.thr +
    ' idx=' + C.idx + ' | first ring diff index ' + bad +
    (bad > 0 ? ' (' + O.ring[bad] + ' vs ' + C.ring[bad] + ')' : ''));
}
const Olast = ol[ol.length - 1], Clast = cl[cl.length - 1];
let diffs = [];
for (let i = 1; i <= 90; i++) if (Olast.ring[i] !== Clast.ring[i]) diffs.push(i + ':' + Olast.ring[i] + '/' + Clast.ring[i]);
console.log('last: oracle div=' + Olast.div + ' sum=' + Olast.sum + '  clone thr=' + Clast.thr + ' idx=' + Clast.idx);
console.log('ring diffs (last):', diffs.length, diffs.slice(0, 8).join(' '));
