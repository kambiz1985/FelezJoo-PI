/* Print the five baseline slots and the threshold in both images.
 *   node probe_ring5.js [amp] [decay] */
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
function mk(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  for (let t = 0; t < 14000; t += 200) s.advance(200);
  s.stim.fbDecay = dec;
  return s;
}
function mkraw(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const o = mkraw(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = mkraw(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
const r16 = (s, a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
/* capture the initial-fill division in the oracle: 0x2C92 loads the 32-bit sum,
 * 0x2C9A divides by 5, 0x2CA0 moves the quotient (minus 1) into thr */
const cap = [];
o.pcWatch = new Map();
o.pcWatch.set(0x2c92 >> 1, (cpu) => cap.push('sum=' +
  (cpu.data[26] | (cpu.data[27] << 8) | (cpu.data[24] << 16) | (cpu.data[25] << 24)) +
  ' / ' + (cpu.data[30] | (cpu.data[31] << 8))));
o.pcWatch.set(0x2ca0 >> 1, (cpu) => cap.push('thr=' + (cpu.data[10] | (cpu.data[11] << 8))));
const cthr = [];
{
  const prev = c.cpu.writeHooks[sc.thr];
  c.cpu.writeHooks[sc.thr] = (v, old, a, m) => { cthr.push(v | (c.cpu.data[sc.thr + 1] << 8)); if (prev) return prev(v, old, a, m); };
}
/* install the hooks first, then let both images boot and balance */
const cthrEarly = [];
{
  const prev = c.cpu.writeHooks[sc.thr];
  c.cpu.writeHooks[sc.thr] = (v, old, a, m) => {
    cthrEarly.push('thr=' + (v | (c.cpu.data[sc.thr + 1] << 8)) +
                   ' slots=' + [1,2,3,4,5].map(i => r16(c, sc.ring + 2 * i)).join(','));
    if (prev) return prev(v, old, a, m);
  };
}
for (let t = 0; t < 14000; t += 200) { o.advance(200); c.advance(200); }
c.stim.fbDecay = dec; o.stim.fbDecay = dec;
const tick = () => {
  o.advance(50); c.advance(50);
  console.log('5 slots oracle ' + [1,2,3,4,5].map(i => r16(o, 0x054f + 2 * (i - 1))).join(',') +
              '  clone ' + [1,2,3,4,5].map(i => r16(c, sc.ring + 2 * i)).join(','));
};
tick(); tick(); tick();
o.advance(300); c.advance(300);
console.log('clone thr writes during boot:', cthrEarly.slice(0, 6).join(' | '));
console.log('oracle init captures:', cap.join(' | '));
console.log('clone thr write sequence:', cthr.join(','));
console.log('final: oracle thr(slot read via regs) see above; clone s_thr=' + r16(c, sc.thr));
