/* Every baseline-update divide in the original: divisor, 32-bit sum, quotient.
 *   0x3EC8 = ldd r26,Y+32 (r30 = phase-1, Y = frame base)
 *   node probe_div.js [amp] [decay]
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
const s = new FelezSim({ hex: X + '/x3_reference/x3_335_firmware_full.hex',
  symbols: X + '/sim/symbols_x3.json', eeprom: eep, skipDataSeed: true });
Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
const log = [];
s.pcWatch = new Map();
s.pcWatch.set(0x3ec8 >> 1, (cpu) => {
  const Y = cpu.data[28] | (cpu.data[29] << 8);
  const sum = cpu.data[Y + 32] | (cpu.data[Y + 33] << 8) | (cpu.data[Y + 34] << 16) | (cpu.data[Y + 35] << 24);
  const ring = [];
  for (let i = 1; i <= 8; i++) ring.push(cpu.data[0x54d + 2 * i] | (cpu.data[0x54e + 2 * i] << 8));
  log.push({ cyc: cpu.cycles, ms: +(cpu.cycles / 20000).toFixed(1), div: cpu.data[30], sum,
             q: Math.floor(sum / (cpu.data[30] || 1)), real: -1, ring: ring.join(',') });
});
s.pcWatch.set(0x3eda >> 1, (cpu) => {
  if (!log.length) return;
  log[log.length - 1].real = cpu.data[30] | (cpu.data[31] << 8);
});
for (let t = 0; t < 16000; t += 200) { s.advance(200); if (t === 14000) s.stim.fbDecay = dec; }
console.log('updates:', log.length);
for (const e of log.slice(0, 4))
  console.log('  t=' + e.ms, 'div=' + e.div, 'sum=' + e.sum, 'floor=' + e.q, 'REAL=' + e.real, e.ring);
console.log('  ...');
for (const e of log.slice(-6))
  console.log('  t=' + e.ms, 'div=' + e.div, 'sum=' + e.sum, 'floor=' + e.q, 'REAL=' + e.real);
const t0 = log[0].ms, tN = log[log.length - 1].ms;
console.log('  update span ms:', t0, '..', tN, ' count', log.length);
console.log('  REAL values seen:', [...new Set(log.map(e => e.real))].join(','));
