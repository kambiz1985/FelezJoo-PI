/* Timeline of every writer of r10:r11 (= thr) in the original, plus the value
 * read back at the top of the next frame.
 *   node probe_thrtime.js [amp] [decay]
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
const ev = [];
const ms = (c) => +(c / 20000).toFixed(1);
const r = (cpu, a) => cpu.data[a] | (cpu.data[a + 1] << 8);
s.pcWatch = new Map();
s.pcWatch.set(0x2ca2 >> 1, (cpu) => ev.push('t=' + ms(cpu.cycles) + ' init  thr=' + r(cpu, 10)));
s.pcWatch.set(0x3eda >> 1, (cpu) => ev.push('t=' + ms(cpu.cycles) + ' upd   thr=' + r(cpu, 30)));
s.pcWatch.set(0x2b32 >> 1, (cpu) => ev.push('t=' + ms(cpu.cycles) + ' frame thr=' + r(cpu, 10)));
for (let t = 0; t < 16000; t += 200) { s.advance(200); if (t === 14000) s.stim.fbDecay = dec; }
let lastV = null;
for (const e of ev) {
  const m = /thr=(\d+)/.exec(e); const v = m && +m[1];
  const isFrame = e.includes('frame');
  if (isFrame && v !== lastV) { console.log(e); lastV = v; }
  else if (!isFrame) console.log(e);
}
