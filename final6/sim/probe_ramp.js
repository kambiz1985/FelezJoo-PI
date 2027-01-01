/* First 40 frames after the balance starts: window bounds + sum in both images. */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const symf = path.join(__dirname, 'symbols_fw.json');
const sc = JSON.parse(fs.readFileSync(symf, 'utf8')).addr;
function newSim(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const o = newSim(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = newSim(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
const w = (s, a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
const ol = [], cl = [];
o.pcWatch = new Map();
o.pcWatch.set(0x2b2e >> 1, (cpu) => ol.push([cpu.data[0x62c], cpu.data[0x62d], cpu.data[2] | (cpu.data[3] << 8), cpu.data[10] | (cpu.data[11] << 8)]));
{
  const prev = c.cpu.writeHooks[sc.prev];
  c.cpu.writeHooks[sc.prev] = (v, old, a, m) => {
    cl.push([c.cpu.data[sc.win0], c.cpu.data[sc.win1], w(c, sc.sum), w(c, sc.thr)]);
    if (prev) return prev(v, old, a, m);
  };
}
for (let t = 0; t < 13000; t += 100) { o.advance(100); c.advance(100); }
console.log('frames O=' + ol.length + ' C=' + cl.length);
const n = Math.min(ol.length, cl.length);
let first = -1;
for (let k = 0; k < n; k++) {
  const A = ol[k], B = cl[k];
  if (A[0] !== B[0] || A[1] !== B[1] || A[2] !== B[2]) { first = k; break; }
}
console.log('first (win0,win1,sum) mismatch at frame #' + first);
for (let k = Math.max(0, first - 1); k < Math.min(first + 6, n); k++)
  console.log('  #' + k, 'O ' + ol[k].join('/'), '| C ' + cl[k].join('/'));
const sumsO = ol.map(x => x[2]), sumsC = cl.map(x => x[2]);
let cnt = 0; for (let k = 0; k < n; k++) if (sumsO[k] !== sumsC[k]) cnt++;
console.log('frames with different sum:', cnt, '/', n);
