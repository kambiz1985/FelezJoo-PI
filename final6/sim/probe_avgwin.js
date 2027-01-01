/* avg/sum of both images at fixed times (default: the decay-10 phase and after).
 *   node probe_avgwin.js [amp] */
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
const symf = path.join(__dirname, 'symbols_fw.json');
const sc = JSON.parse(fs.readFileSync(symf, 'utf8')).addr;
function newSim(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const o = newSim(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = newSim(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
const w = (s, a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
let osum = 0, oavg = 0, csum = 0, cavg = 0;
o.pcWatch = new Map();
o.pcWatch.set(0x2b5e >> 1, (cpu) => { oavg = cpu.data[2] | (cpu.data[3] << 8); osum = w(o, (cpu.data[28] | (cpu.data[29] << 8)) + 42); });
{
  const prev = c.cpu.writeHooks[sc.prev];
  c.cpu.writeHooks[sc.prev] = (v, old, a, m) => { csum = w(c, sc.sum); cavg = w(c, sc.avg); if (prev) return prev(v, old, a, m); };
}
const marks = [10500, 11000, 12000, 13000, 13900, 14500, 15000, 16000];
let t = 0;
for (const mk of marks) {
  while (t < mk) { const st = Math.min(100, mk - t); o.advance(st); c.advance(st); t += st; if (t === 14000) { o.stim.fbDecay = 9.5; c.stim.fbDecay = 9.5; } }
  console.log('t=' + t, 'O sum=' + osum + ' avg=' + oavg, '| C sum=' + csum + ' avg=' + cavg);
}
