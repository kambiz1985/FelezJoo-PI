/* Dump both baseline rings (slots 1..50) and the writes with timestamps.
 *   node probe_ringdump.js [amp] [decay]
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
const ow = [], cw = [];
o.pcWatch = new Map();
o.pcWatch.set(0x3e56 >> 1, (cpu) => {
  const Z = cpu.data[30] | (cpu.data[31] << 8);
  if (Z < 0x54d || Z > 0x54d + 2 * 50) return;
  ow.push([+((cpu.cycles / 20000).toFixed(0)), (Z - 0x54d) >> 1, cpu.data[Z] | (cpu.data[Z + 1] << 8)]);
});
for (let i = 0; i <= 90; i++) {
  const a = sc.ring + 2 * i + 1;
  const prev = c.cpu.writeHooks[a];
  c.cpu.writeHooks[a] = (v, old, ad, m) => {
    cw.push([+(c.cpu.cycles / 20000).toFixed(0), i, c.cpu.data[a - 1] | (v << 8)]);
    if (prev) return prev(v, old, ad, m);
  };
}
for (let t = 0; t < 14600; t += 50) { o.advance(50); c.advance(50); if (t === 14000) { o.stim.fbDecay = dec; c.stim.fbDecay = dec; } }
const nz = (xs) => xs.filter(x => x[2]);
console.log('oracle ring writes:', nz(ow).length, ' clone ring writes:', nz(cw).length);
console.log('O writes:', nz(ow).slice(0, 6).map(x => x[0] + 'ms[#' + x[1] + ']=' + x[2]).join(' '), '...',
            nz(ow).slice(-3).map(x => x[0] + 'ms[#' + x[1] + ']=' + x[2]).join(' '));
console.log('C writes:', nz(cw).slice(0, 6).map(x => x[0] + 'ms[#' + x[1] + ']=' + x[2]).join(' '), '...',
            nz(cw).slice(-3).map(x => x[0] + 'ms[#' + x[1] + ']=' + x[2]).join(' '));
const oring = Array.from({ length: 51 }, (_, i) => w(o, 0x54d + 2 * i));
const cring = Array.from({ length: 51 }, (_, i) => w(c, sc.ring + 2 * i));
console.log('O ring 1..50:'); 
for (let i = 1; i <= 50; i++) if (oring[i] !== 13072) console.log('   slot ' + i + ' = ' + oring[i]);
console.log('C ring 1..50:');
for (let i = 1; i <= 50; i++) if (cring[i] !== 13072) console.log('   slot ' + i + ' = ' + cring[i]);
const sum = (r, n) => r.slice(1, n + 1).reduce((a, b) => a + b, 0);
console.log('O ring 1..50 sum', sum(oring, 50), 'q/49=', Math.floor(sum(oring, 50) / 49));
console.log('C ring 1..50 sum', sum(cring, 50), 'q/49=', Math.floor(sum(cring, 50) / 49));
console.log('O thr(regs) not readable here; C s_thr =', w(c, sc.thr));
