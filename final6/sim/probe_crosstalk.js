/* Is a FelezSim affected by another FelezSim advanced in the same loop?
 * Runs the ORIGINAL alone, then the ORIGINAL interleaved with the CLONE,
 * then the CLONE alone, then interleaved again. Reports ring sum + entry count.
 *   node probe_crosstalk.js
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
const symf = path.join(__dirname, 'symbols_fw.json');
const sc = JSON.parse(fs.readFileSync(symf, 'utf8')).addr;
const w = (s, a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
function mk(kind) {
  const s = new FelezSim({ hex: kind === 'o' ? X + '/x3_reference/x3_335_firmware_full.hex'
                                           : path.join(__dirname, '../hex/x3_335_clone_final.hex'),
    symbols: kind === 'o' ? X + '/sim/symbols_x3.json' : symf,
    eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
function ring(s, base) {
  const r = Array.from({ length: 51 }, (_, i) => w(s, base + 2 * i));
  let sum = 0, n = 0;
  for (let i = 1; i <= 50 && r[i]; i++) { sum += r[i]; n++; }
  return sum + '/' + n;
}
const CH = 50;
{
  const o = mk('o');
  for (let t = 0; t < 14600; t += CH) { o.advance(CH); if (t === 14000) o.stim.fbDecay = 9.5; }
  console.log('original alone      : ring ' + ring(o, 0x54d));
}
{
  const o = mk('o'), c = mk('c');
  for (let t = 0; t < 14600; t += CH) {
    o.advance(CH); c.advance(CH);
    if (t === 14000) { o.stim.fbDecay = 9.5; c.stim.fbDecay = 9.5; }
  }
  console.log('original interleaved: ring ' + ring(o, 0x54d) + '   clone: ' + ring(c, sc.ring));
}
{
  const c = mk('c');
  for (let t = 0; t < 14600; t += CH) { c.advance(CH); if (t === 14000) c.stim.fbDecay = 9.5; }
  console.log('clone alone         : ring ' + ring(c, sc.ring));
}
