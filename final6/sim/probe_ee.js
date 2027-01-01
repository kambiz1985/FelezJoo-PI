/* EEPROM bytes 0..15 as the simulator holds them, at boot and after 5 s. */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
console.log('file   :', Array.from(eep.slice(0, 16)).map(b => b.toString(16).padStart(2, '0')).join(' '));
const s = new FelezSim({ hex: X + '/x3_reference/x3_335_firmware_full.hex',
  symbols: X + '/sim/symbols_x3.json', eeprom: eep.slice(), skipDataSeed: true });
Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
const dump = (tag) => {
  const mem = s.eepromBackend.memory;
  console.log(tag, Array.from(mem.slice(0, 16)).map(b => b.toString(16).padStart(2, '0')).join(' '));
};
dump('t=0    :');
for (let t = 0; t < 100; t += 20) s.advance(20);
dump('t=0.1s :');
for (let t = 0; t < 4900; t += 20) s.advance(20);
dump('t=5s   :');
