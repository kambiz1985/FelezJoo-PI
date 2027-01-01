/* Values the auto-delay epilogue (0x0CBC..0x0D14) looks at, sampled at the
 * moment the epilogue runs, plus which branch it takes.
 *   original only: 0x0CBC entry, 0x0CD4, 0x0CDA, 0x0D0E, 0x0D14
 *   node probe_delay2.js [amp]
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
const amp = +(process.argv[2] || 400);
const s = new FelezSim({ hex: X + '/x3_reference/x3_335_firmware_full.hex',
  symbols: X + '/sim/symbols_x3.json', eeprom: eep, skipDataSeed: true });
Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
const w = (a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
const ev = [];
s.pcWatch = new Map();
const hook = (pc, tag) => s.pcWatch.set(pc >> 1, (cpu) =>
  ev.push(tag + ' t=' + (cpu.cycles / 20000).toFixed(0) + 'ms [0549]=' + w(0x549) +
          ' [054B]=' + w(0x54b) + ' [0629]=' + s.cpu.data[0x629] + ' [0620]=' + w(0x620) +
          ' win=' + s.cpu.data[0x62c] + ':' + s.cpu.data[0x62d] + ' [0628]=' + s.cpu.data[0x628]));
hook(0x0c9a, 'epilogue entry');
hook(0x0cbc, 'branch A (0x0620 != 0)');
hook(0x0cd4, 'win0 = 101');
hook(0x0cda, 'win0 kept');
hook(0x0d0e, 'win1 = 1');
hook(0x0d14, 'win1 kept');
hook(0x0d8e, 'thr = 0');
hook(0x0dc6, 'ring clear done');
for (let t = 0; t < 11200; t += 50) s.advance(50);
console.log(ev.join('\n'));
