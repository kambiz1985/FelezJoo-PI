/* When does each image reset / finish its five-slot fill / run its first
 * periodic update?
 *   original 0xD8E (thr=0), 0x2CA0 (init quotient), 0x3EDA (update quotient)
 *   clone    writes of s_thr and s_idx
 *   node probe_start.js [amp]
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
const oe = [], ce = [];
o.pcWatch = new Map();
o.pcWatch.set(0xd8e >> 1, (cpu) => oe.push([+(cpu.cycles / 20000).toFixed(0), 'reset thr=0']));
o.pcWatch.set(0x2ca0 >> 1, (cpu) => oe.push([+(cpu.cycles / 20000).toFixed(0), 'init  thr=' + (cpu.data[10] | (cpu.data[11] << 8))]));
o.pcWatch.set(0x3eda >> 1, (cpu) => oe.push([+(cpu.cycles / 20000).toFixed(0), 'upd   thr=' + (cpu.data[30] | (cpu.data[31] << 8))]));
{
  const p1 = c.cpu.writeHooks[sc.thr];
  c.cpu.writeHooks[sc.thr] = (v, old, a, m) => {
    ce.push([+(c.cpu.cycles / 20000).toFixed(0), 'thr lo=' + v + ' idx=' + c.cpu.data[sc.idx]]);
    if (p1) return p1(v, old, a, m);
  };
  const p2 = c.cpu.writeHooks[sc.idx];
  c.cpu.writeHooks[sc.idx] = (v, old, a, m) => { ce.push([+(c.cpu.cycles / 20000).toFixed(0), 'idx=' + v]); if (p2) return p2(v, old, a, m); };
}
for (let t = 0; t < 12000; t += 20) { o.advance(20); c.advance(20); }
const pick = (e) => e.filter(x => x[0] > 8000);
console.log('ORACLE:'); for (const x of pick(oe).slice(0, 10)) console.log('  ', x.join('  '));
console.log('  count after 8s:', pick(oe).length);
console.log('CLONE:'); for (const x of pick(ce).slice(0, 12)) console.log('  ', x.join('  '));
console.log('  count after 8s:', pick(ce).length);
