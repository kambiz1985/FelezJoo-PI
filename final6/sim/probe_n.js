/* What count does the original's baseline update use?
 *   0x3E2C  sts 0x062B, r30   <- n = Integ.W * 10 (8-bit store)
 *   0x3EBA  loop exit: 0x061F = phase (entries summed)
 *   0x3EDA  movw r10, r30     <- new threshold
 *   node probe_n.js [amp] [decay]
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
s.pcWatch.set(0x3e2c >> 1, (cpu) => log.push(['n', cpu.data[30]]));
s.pcWatch.set(0x3eba >> 1, (cpu) => log.push(['exitPhase', cpu.data[30]]));
s.pcWatch.set(0x3eda >> 1, (cpu) => log.push(['thr', cpu.data[30] | (cpu.data[31] << 8)]));
for (let t = 0; t < 14000; t += 200) s.advance(200);
s.stim.fbDecay = dec;
log.length = 0;
s.advance(2000);
const ns = [...new Set(log.filter(x => x[0] === 'n').map(x => x[1]))];
const ex = [...new Set(log.filter(x => x[0] === 'exitPhase').map(x => x[1]))];
const th = [...new Set(log.filter(x => x[0] === 'thr').map(x => x[1]))];
console.log('n values (0x062B):', ns.slice(0, 8).join(','), ns.length > 8 ? '...' : '');
console.log('loop exit phase  :', ex.slice(0, 12).join(','), ex.length > 12 ? '...' : '');
console.log('threshold values :', th.slice(0, 8).join(','), th.length > 8 ? '...' : '');
console.log('events:', log.length);
