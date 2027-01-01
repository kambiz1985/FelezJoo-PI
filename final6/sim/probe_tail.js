/* Tail conversions: how long after the end of the TX pulse do the five
 * conversions of the frame start?  node probe_tail.js orig|clone [amp] */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const kind = process.argv[2] || 'orig', amp = +(process.argv[3] || 400);
const hex = kind === 'clone' ? path.join(__dirname, '../hex/x3_335_clone_final.hex')
                             : X + '/x3_reference/x3_335_firmware_full.hex';
const sym = kind === 'clone' ? path.join(__dirname, 'symbols_fw.json')
                             : X + '/sim/symbols_x3.json';
const s = new FelezSim({ hex, symbols: sym, eeprom: eep, skipDataSeed: true });
Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
for (let t = 0; t < 14000; t += 200) s.advance(200);
const c0 = s.cpu.cycles;
s.advance(400);                        /* a few complete frames */
const off = s.pb2Events.filter(e => e.level === 1 && e.cycle >= c0).map(e => e.cycle);
const adc = s.adcStarts.filter(a => a.cycle >= c0).map(a => a.cycle);
/* the five conversions that follow each TX-off */
const rows = [];
for (const o of off) {
  const nx = off[off.indexOf(o) + 1] || Infinity;
  const five = adc.filter(c => c > o && c < nx).slice(-5);
  if (five.length === 5) rows.push(five.map(c => ((c - o) / 20).toFixed(2)));
}
console.log(kind, 'tail offsets (us after TX-on):');
for (const r of rows.slice(0, 6)) console.log('  ' + r.join('  '));
if (rows.length) {
  const first = rows.map(r => +r[0]);
  const mean = first.reduce((a, b) => a + b, 0) / first.length;
  console.log(kind, 'first tail conversion mean:', mean.toFixed(2), 'us  (n=' + rows.length + ')');
}
