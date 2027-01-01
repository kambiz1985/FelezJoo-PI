/* Audio-register write timing: when (in CPU cycles) does the firmware program
 * TCCR2A (0xB0), TCCR2B (0xB1) and OCR2A (0xB3), and how does that line up with
 * the TX pulses?  Usage:
 *     node probe_audio.js orig|clone [amp] [decay] [t0ms] [t1ms]
 * Same stimulus as cmp_target.js so the two runs are comparable.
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
const kind = process.argv[2] || 'orig';
const [amp = 400, dec = 9.5, t0 = 14000, t1 = 300] = process.argv.slice(3).map(Number);
const hex = kind === 'clone' ? path.join(__dirname, '../hex/x3_335_clone_final.hex')
                             : X + '/x3_reference/x3_335_firmware_full.hex';
const sym = kind === 'clone' ? path.join(__dirname, 'symbols_fw.json')
                             : X + '/sim/symbols_x3.json';
const s = new FelezSim({ hex, symbols: sym, eeprom: eep, skipDataSeed: true });
Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
for (let t = 0; t < t0; t += 200) s.advance(200);
s.stim.fbDecay = dec;

/* Record every write to the three audio registers, with a cycle stamp. */
const AUD = new Map([[0xB0, 'TCCR2A'], [0xB1, 'TCCR2B'], [0xB3, 'OCR2A']]);
const ev = [];
for (const [addr, name] of AUD) {
  const prev = s.cpu.writeHooks[addr];
  s.cpu.writeHooks[addr] = (v, old, a, m) => {
    ev.push({ c: s.cpu.cycles, name, v,
            tone: s.cpu.data[0x654], bar: s.cpu.data[0x62B],
            mag: s.cpu.data[0x53D] | (s.cpu.data[0x53E] << 8),
            noff: s.cpu.data[0x625], feat: s.cpu.data[0x63F] });
    if (prev) return prev(v, old, a, m);
  };
}
const marks = [];
s.pcWatch = new Map();
s.advance(t1);
const us = c => (c / 20).toFixed(2);
console.log('== ' + kind + ' amp=' + amp + ' decay=' + dec + ' t0=' + t0 + ' ==');
console.log('audio writes recorded:', ev.length);
/* group the printout by OCR2A writes and show the gap to the previous write */
let n = 0;
for (let i = 0; i < ev.length && n < 40; i++) {
  const e = ev[i], p = ev[i - 1];
  console.log('  ' + (i ? '+' + (e.c - p.c) + 'cyc' : '        ') + '\t' + e.name + '=' + e.v +
              ' t=' + us(e.c) + 'us tone=' + e.tone + ' bar=' + e.bar + ' mag=' + e.mag +
              ' noff=' + e.noff + ' vol=' + e.feat);
  if (e.name === 'OCR2A') n++;
}
/* spacing statistics of OCR2A writes inside the steady state */
const oc = ev.filter(e => e.name === 'OCR2A').map(e => e.c);
const gaps = oc.slice(1).map((c, i) => c - oc[i]);
if (gaps.length) {
  const hist = {};
  for (const g of gaps) hist[g] = (hist[g] || 0) + 1;
  console.log('OCR2A gap histogram (cycles):', JSON.stringify(hist));
  console.log('mean gap us:', (gaps.reduce((a, b) => a + b, 0) / gaps.length / 20).toFixed(3));
}
