/* Does the baseline ring / threshold depend on the simulation chunk size?
 * Runs both images with several advance() chunk sizes and reports, at 14.6 s:
 *   ring sum of slots 1..50 (zero-terminated loop result), the quotient the
 *   oracle would store (sum / (phase-1)) and the live thr.
 *   node probe_phase.js [amp] [decay]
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
const sc = JSON.parse(fs.readFileSync(symf, 'utf8')).addr;
const w = (s, a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
function newSim(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
for (const chunk of [10, 20, 50, 100, 200]) {
  const o = newSim(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
  const c = newSim(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
  let othr = 0;
  o.pcWatch = new Map();
  o.pcWatch.set(0x2b5e >> 1, (cpu) => { othr = cpu.data[10] | (cpu.data[11] << 8); });
  let applied = false;
  for (let t = 0; t < 14600; t += chunk) {
    o.advance(chunk); c.advance(chunk);
    if (!applied && t + chunk >= 14000) { o.stim.fbDecay = dec; c.stim.fbDecay = dec; applied = true; }
  }
  const oring = Array.from({ length: 60 }, (_, i) => w(o, 0x54d + 2 * i));
  const cring = Array.from({ length: 60 }, (_, i) => w(c, sc.ring + 2 * i));
  const loopSum = (r) => { let s = 0, i = 1; while (i <= 50 && r[i]) { s += r[i]; i++; } return [s, i]; };
  const [os, on] = loopSum(oring), [cs, cn] = loopSum(cring);
  console.log('chunk ' + chunk + 'ms: O sum=' + os + ' entries=' + (on - 1) + ' q=' + Math.floor(os / Math.max(1, on - 1)) + ' thr=' + othr +
              '  | C sum=' + cs + ' entries=' + (cn - 1) + ' q=' + Math.floor(cs / Math.max(1, cn - 1)) + ' thr=' + w(c, sc.thr));
}
