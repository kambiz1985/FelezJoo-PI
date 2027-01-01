/* Read thr (r10:r11) at three points of the same frame and print pairs. */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const s = new FelezSim({ hex: X + '/x3_reference/x3_335_firmware_full.hex',
  symbols: X + '/sim/symbols_x3.json', eeprom: eep, skipDataSeed: true });
Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
const r = (cpu, a) => cpu.data[a] | (cpu.data[a + 1] << 8);
const rows = [];
let a1 = 0, a2 = 0, a3 = 0;
s.pcWatch = new Map();
s.pcWatch.set(0x2b32 >> 1, (cpu) => { a1 = r(cpu, 10); });
s.pcWatch.set(0x2b5e >> 1, (cpu) => { a2 = r(cpu, 10); });
let avg = 0, mag = null;
s.pcWatch.set(0x2cbc >> 1, (cpu) => { a3 = r(cpu, 10); avg = r(cpu, 2); mag = null; rows.push([a1, a2, a3, avg, null]); });
s.pcWatch.set(0x2d1c >> 1, (cpu) => { const m = r(cpu, 30); const k = rows[rows.length - 1]; k[4] = m; k[0] = a1; });
for (let t = 0; t < 14500; t += 200) { s.advance(200); if (t === 14000) s.stim.fbDecay = 9.5; }
for (const row of rows.slice(-6))
  console.log('thr@2B32=' + row[0], '@2B5E=' + row[1], '@2CBC=' + row[2],
              'avg=' + row[3], 'mag=' + row[4], 'thr-avg=' + (row[2] - row[3]));
const mags = [...new Set(rows.map(x => x[4]).filter(v => v != null))];
console.log('mag values seen:', mags.slice(0, 10).join(','));
const thrs = [...new Set(rows.map(x => x[2]))];
console.log('thr values seen:', thrs.join(','));
