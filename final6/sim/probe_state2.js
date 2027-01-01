/* Compare the words around the window sum / baseline ring of oracle and clone.
 * Oracle addresses are derived from the frame base: 0x2B90 computes Y+0xB2 =
 * 0x046F (the sample table), so Y = 0x03BD; the sum is at Y+42 = 0x03E7, the
 * previous sum at Y+44 = 0x03E9, the 32-bit accumulator at Y+32..35, the five
 * baseline slots at 0x054F + 2i.
 *   node probe_state2.js [amp] [decay] [t0ms] [t1ms]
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
const [amp = 400, dec = 9.5, t0 = 14000, t1 = 4000] = process.argv.slice(2).map(Number);
function mk(hex, sym) {
  const s = new FelezSim({ hex, symbols: sym, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  for (let t = 0; t < t0; t += 200) s.advance(200);
  s.stim.fbDecay = dec;
  return s;
}
const o = mk(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = mk(path.join(__dirname, '../hex/x3_335_clone_final.hex'), path.join(__dirname, 'symbols_fw.json'));
const sc = JSON.parse(fs.readFileSync(path.join(__dirname, 'symbols_fw.json'), 'utf8')).addr;
const r16 = (s, a) => s.cpu.data[a] | (s.cpu.data[a + 1] << 8);
const O = { sum: 0x03e7, prev: 0x03e9, ring: 0x054f, idx: 0x062a, wait: 0x0624 };
const C = { sum: sc.sum, prev: sc.prev, ring: sc.ring, idx: sc.idx, wait: sc.wait };  /* s_ring[i] = ring + 2i */
console.log('clone ring base', sc.ring, 'idx', sc.idx, 'prev', sc.prev);
const bad = {};
let same = 0, n = 0;
for (let t = 0; t < t1; t += 50) {
  o.advance(50); c.advance(50); n++;
  const pairs = [['sum', r16(o, O.sum), r16(c, C.sum)], ['prev', r16(o, O.prev), r16(c, C.prev)]];
  for (let i = 1; i <= 5; i++) pairs.push(['ring' + i, r16(o, O.ring + 2 * (i - 1)), r16(c, C.ring + 2 * i)]);
  let anybad = false;
  for (const [k, vo, vc] of pairs) if (vo !== vc) {
    anybad = true; bad[k] = (bad[k] || 0) + 1;
    if (bad[k] <= 3) console.log(' t=' + t / 1000 + 's ' + k + ' oracle ' + vo + ' clone ' + vc);
  }
  if (!anybad) same++;
}
console.log('samples equal: ' + same + ' / ' + n);
for (const k in bad) console.log('  ' + k + ': ' + bad[k] + ' mismatches');
