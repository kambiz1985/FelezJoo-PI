/* Follow s_mag (0x053D) from the detection block to the bar division. */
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
const w = (a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
const ev = [];
let lastStore = null;
s.pcWatch = new Map();
s.pcWatch.set(0x2d1c >> 1, (cpu) => { lastStore = r(cpu, 30); });
s.pcWatch.set(0x2d2a >> 1, (cpu) => ev.push('after-detect 0x053D=' + w(0x053d)));
s.pcWatch.set(0x38e0 >> 1, (cpu) => ev.push('bar divides 0x053D=' + w(0x053d)));
s.pcWatch.set(0x38f0 >> 1, (cpu) => ev.push('   quotient=' + r(cpu, 30) + ' rem=' + r(cpu, 26)));
s.pcWatch.set(0x392c >> 1, (cpu) => ev.push('   mag3[' + cpu.data[20] + ']=' + r(cpu, 26) + ' 0x053D=' + w(0x053d)));
for (let t = 0; t < 14500; t += 200) { s.advance(200); if (t === 14000) s.stim.fbDecay = 9.5; }
console.log(ev.slice(-6).join('\n'));
