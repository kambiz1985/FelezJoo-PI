/* Oracle only, exactly cmp_target's timeline: thr/avg/mag/mag3 per frame. */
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
let f = null;
s.pcWatch = new Map();
s.pcWatch.set(0x2b5e >> 1, (cpu) => { f = { t: +(cpu.cycles / 20000).toFixed(1), thr: r(cpu, 10), avg: r(cpu, 2), mag: null, m3: null }; rows.push(f); });
s.pcWatch.set(0x2d1c >> 1, (cpu) => { if (f) f.mag = r(cpu, 30); });
s.pcWatch.set(0x392c >> 1, (cpu) => { if (f) f.m3 = r(cpu, 26); });
const resets = [];
s.pcWatch.set(0xd8e >> 1, (cpu) => resets.push(+(cpu.cycles / 20000).toFixed(1)));
s.pcWatch.set(0x0cbc >> 1, (cpu) => resets.push('entry@' + +(cpu.cycles / 20000).toFixed(1)));
global.__resets = resets;
for (let t = 0; t < 14000; t += 200) s.advance(200);
s.stim.fbDecay = 9.5;
for (let t = 0; t < 1200; t += 50) s.advance(50);
console.log('resets:', (global.__resets || []).slice(-12).join(' '));
for (const x of rows.slice(-14))
  console.log('t=' + x.t, 'thr=' + x.thr, 'avg=' + x.avg, 'mag=' + x.mag, 'mag3=' + x.m3);
