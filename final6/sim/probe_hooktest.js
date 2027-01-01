/* Is the emulation sensitive to installing pcWatch hooks?
 * Same timeline, three variants: no hooks, one pcWatch, one writeHook.
 *   node probe_hooktest.js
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
const w = (s, a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
function run(kind) {
  const s = new FelezSim({ hex: X + '/x3_reference/x3_335_firmware_full.hex',
    symbols: X + '/sim/symbols_x3.json', eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  if (kind === 'pc') { s.pcWatch = new Map(); s.pcWatch.set(0x2b5e >> 1, () => {}); }
  if (kind === 'wr') { const p = s.cpu.writeHooks[0x0600]; s.cpu.writeHooks[0x0600] = (v, o, a, m) => { if (p) return p(v, o, a, m); }; }
  for (let t = 0; t < 14600; t += 50) { s.advance(50); if (t === 14000) s.stim.fbDecay = 9.5; }
  const ring = Array.from({ length: 51 }, (_, i) => w(s, 0x54d + 2 * i));
  let sum = 0, n = 0;
  for (let i = 1; i <= 50 && ring[i]; i++) { sum += ring[i]; n++; }
  return { sum, n, ring: ring.slice(1, 51).join(',') };
}
for (const k of ['none', 'pc', 'wr']) {
  const a = run(k), b = run(k);
  console.log(k + ': run1 sum=' + a.sum + ' n=' + a.n + ' | run2 sum=' + b.sum + ' n=' + b.n +
              (a.ring === b.ring ? ' [deterministic]' : ' [NON-DETERMINISTIC]'));
}
