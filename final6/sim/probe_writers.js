/* Who writes 0x054B/0x054C/0x0629 (and 0x0549/0x054A)? Print the PC at each write.
 *   node probe_writers.js [amp]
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
const ev = [];
for (const a of [0x0549, 0x054a, 0x054b, 0x054c, 0x0629]) {
  const prev = s.cpu.writeHooks[a];
  s.cpu.writeHooks[a] = (v, old, ad, m) => {
    const X = s.cpu.data[26] | (s.cpu.data[27] << 8);
    const Z = s.cpu.data[30] | (s.cpu.data[31] << 8);
    ev.push('t=' + (s.cpu.cycles / 20000).toFixed(1) + 'ms [' + ad.toString(16) + ']=' + v +
            ' pc=0x' + ((s.cpu.pc * 2) & 0xffff).toString(16) +
            ' X=0x' + X.toString(16) + ' Z=0x' + Z.toString(16) + ' sp=0x' + (s.cpu.data[0x5d] | (s.cpu.data[0x5e] << 8)).toString(16));
    if (prev) return prev(v, old, ad, m);
  };
}
for (let t = 0; t < 5000; t += 20) s.advance(20);
console.log(ev.slice(0, 20).join('\n'));
console.log('total writes:', ev.length);
