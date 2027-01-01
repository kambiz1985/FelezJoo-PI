/* TX pulse train comparison: period between consecutive TX-on events, per frame.
 *   node probe_period.js orig|clone [freq] [pw] [t0ms] [t1ms]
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
const [freq = 200, pw = 160, t0 = 14000, t1 = 1200] = process.argv.slice(3).map(Number);
eep[0] = freq & 255; eep[1] = freq >> 8; eep[2] = pw & 255; eep[3] = pw >> 8;
const hex = kind === 'clone' ? path.join(__dirname, '../hex/x3_335_clone_final.hex')
                             : X + '/x3_reference/x3_335_firmware_full.hex';
const sym = kind === 'clone' ? path.join(__dirname, 'symbols_fw.json')
                             : X + '/sim/symbols_x3.json';
const s = new FelezSim({ hex, symbols: sym, eeprom: eep, skipDataSeed: true });
Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
for (let t = 0; t < t0; t += 200) s.advance(200);
const c0 = s.cpu.cycles;
s.advance(t1);
const on = s.pb2Events.filter(e => e.level === 0).map(e => e.cycle).filter(c => c >= c0);
const gaps = on.slice(1).map((c, i) => c - on[i]);
const hist = {};
for (const g of gaps) hist[g] = (hist[g] || 0) + 1;
console.log(kind, 'pulses:', on.length, 'gap histogram:', JSON.stringify(hist));
console.log(kind, 'mean gap us:', (gaps.reduce((a, b) => a + b, 0) / gaps.length / 20).toFixed(3),
            ' nominal', (1e6 / freq).toFixed(3));
const adc = s.adcStarts.filter(a => a.cycle >= c0).map(a => a.cycle);
if (adc.length > 2) {
  const d = adc.slice(1).map((c, i) => c - adc[i]);
  const h2 = {};
  for (const x of d) h2[x] = (h2[x] || 0) + 1;
  console.log(kind, 'ADC gap histogram:', JSON.stringify(h2));
}
