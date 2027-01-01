/* How many CPU cycles does one tone-glide step cost?
 * oracle: entry 0x2A94 (word 0x154A) ... OCR2A write at 0x2AB8
 * clone : entry fj_glide_pulse (from the map file) ... OCR2A write
 *   node probe_glide.js orig|clone [amp] [t0ms] [t1ms]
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
const [amp = 400, t0 = 14000, t1 = 400] = process.argv.slice(3).map(Number);
const hex = kind === 'clone' ? path.join(__dirname, '../hex/x3_335_clone_final.hex')
                             : X + '/x3_reference/x3_335_firmware_full.hex';
const sym = kind === 'clone' ? path.join(__dirname, 'symbols_fw.json')
                             : X + '/sim/symbols_x3.json';
/* clone: address of the global label fj_glide_entry, read from symbols_fw.json
 * (re-run tools/gen_symbols.py after every build); oracle: 0x2A94.
 * A 6th argument overrides it. */
const j = kind === 'clone' ? JSON.parse(require('fs').readFileSync(sym, 'utf8')) : null;
const ENTRY = +(process.argv[6] || (kind === 'clone' ? j.addr.glide : 0x2A94));
const s = new FelezSim({ hex, symbols: sym, eeprom: eep, skipDataSeed: true });
Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
for (let t = 0; t < t0; t += 200) s.advance(200);
s.stim.fbDecay = 9.5;

let entry = null;
const dur = [];
s.pcWatch = new Map();
s.pcWatch.set(ENTRY >> 1, () => { entry = s.cpu.cycles; });
const prev = s.cpu.writeHooks[0xB3];
s.cpu.writeHooks[0xB3] = (v, o, a, m) => {
  if (entry != null) { dur.push(s.cpu.cycles - entry); entry = null; }
  if (prev) return prev(v, o, a, m);
};
s.advance(t1);
const hist = {};
for (const d of dur) hist[d] = (hist[d] || 0) + 1;
console.log(kind, 'glide steps:', dur.length, 'cycle histogram:', JSON.stringify(hist));
console.log(kind, 'us:', [...new Set(dur)].map(d => (d / 20).toFixed(2)).join(' '));
