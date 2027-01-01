/* mag/3 history: original 0x392C stores s_mag3[r20]; clone s_mag3 at 0x03FD.
 *   node probe_mag.js [amp] [decay]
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
const symf = path.join(__dirname, 'symbols_fw.json');
function newSim(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const o = newSim(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = newSim(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
const ol = [], cl = [];
o.pcWatch = new Map();
o.pcWatch.set(0x392c >> 1, (cpu) => ol.push([cpu.data[20], cpu.data[26] | (cpu.data[27] << 8)]));
for (const a of [0x03fd, 0x03fe]) {
  const prev = c.cpu.writeHooks[a];
  c.cpu.writeHooks[a] = (v, old, ad, m) => {
    if (a === 0x03fe) cl.push([c.cpu.data[0x0403] & 3, c.cpu.data[0x03fd] | (v << 8)]);
    if (prev) return prev(v, old, ad, m);
  };
}
for (let t = 0; t < 14000; t += 200) { o.advance(200); c.advance(200); }
o.stim.fbDecay = dec; c.stim.fbDecay = dec;
ol.length = 0; cl.length = 0;
for (let t = 0; t < 700; t += 100) { o.advance(100); c.advance(100); }
console.log('O mag3 writes:', ol.map(x => x[0] + ':' + x[1]).join(' '));
console.log('C mag3 writes:', cl.map(x => x[0] + ':' + x[1]).join(' '));
