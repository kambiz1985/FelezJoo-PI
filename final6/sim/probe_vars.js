/* Timeline of the RAM words the delay epilogue reads (oracle only).
 *   node probe_vars.js [amp]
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
let last = '';
for (let t = 0; t < 11000; t += 20) {
  s.advance(20);
  const k = '[0549]=' + w(0x549) + ' [054B]=' + w(0x54b) + ' [0629]=' + s.cpu.data[0x629] +
            ' [0626]=' + s.cpu.data[0x626] + ' [0628]=' + s.cpu.data[0x628];
  if (k !== last) { last = k; console.log(t + 'ms ' + k); }
}
