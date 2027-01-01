/* LCD-driven menu edit: after every key press wait until the screen really reacts,
 * so both images end up on the same row (the oracle ignores a press when the key was
 * still down at the previous scan, so blind 300 ms pacing lands on different rows).
 *   node probe_menuedit2.js <row 0..10> <presses> [eeprom.hex]
 * Prints the EE writes of both images, the LCD after each step and the EE diff.
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const row = +(process.argv[2] || 10), presses = +(process.argv[3] || 1);
const ef = process.argv[4] || (X + '/x3_reference/x3_335_eeprom_full.hex');
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(ef, 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const symf = path.join(__dirname, 'symbols_fw.json');
const sims = {};
for (const [tag, hex, sym] of [
  ['O', X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json'],
  ['C', path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf]]) {
  const s = new FelezSim({ hex, symbols: sym, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  s.T = 0; s.log = [];
  const eb = s.eepromBackend, ow = eb.writeMemory.bind(eb);
  eb.writeMemory = (a, v) => {
    if ((eb.memory[a] | 0) !== (v & 0xff))
      s.log.push(`t=${s.T} [${a}] ${(eb.memory[a] | 0).toString(16)}->${(v & 0xff).toString(16)} pc=0x${((s.cpu.pc * 2) & 0xffff).toString(16)}`);
    return ow(a, v);
  };
  sims[tag] = s;
}
const txt = (s) => s.lcd.grid.map(r => r.join('')).join('|');
const adv = (ms) => { for (const s of [sims.O, sims.C]) { for (let i = 0; i < ms; i += 10) { s.advance(10); s.T += 10; } } };
/* advance until the LCD text of `s` differs from `before`, at most maxMs, returns used ms */
function advUntil(before, maxMs) {
  const t0 = sims.O.T;
  for (let k = 0; k < maxMs; k += 10) { adv(10); if (txt(sims.O) !== before) break; }
  return sims.O.T - t0;
}
const PRESS = +(process.env.PRESS_MS || 200);   /* one menu iteration is 166.7 ms */
const key = (k) => { for (const s of [sims.O, sims.C]) s.pressKey(k, PRESS); };
adv(12000);
key('OK'); adv(600);
console.log('menu entry  O', txt(sims.O));
console.log('            C', txt(sims.C));
for (let i = 0; i < row; i++) {
  const before = txt(sims.O);
  let used = 0;
  for (let tryn = 0; tryn < 3; tryn++) { key('DOWN'); used += advUntil(before, 1200); if (txt(sims.O) !== before) break; adv(300); }
  adv(300);
  console.log(` DOWN${i + 1} (${used} ms) O`, JSON.stringify(sims.O.lcd.grid[1].join('')));
}
const beforeR = txt(sims.O);
for (let i = 0; i < presses; i++) {
  const b = txt(sims.O);
  key('RIGHT'); const used = advUntil(b, 2000); adv(200);
  console.log(` RIGHT${i + 1} (${used} ms) O`, JSON.stringify(txt(sims.O)), '\n                    C', JSON.stringify(txt(sims.C)));
}
const b4 = txt(sims.O);
key('OK'); advUntil(b4, 2000); adv(1200);
console.log('exit        O', JSON.stringify(txt(sims.O)));
console.log('            C', JSON.stringify(txt(sims.C)));
console.log('O EE writes:', sims.O.log.length, sims.O.log.slice(3).join(' | '));
console.log('C EE writes:', sims.C.log.length, sims.C.log.slice(3).join(' | '));
const a = sims.O.eepromBackend.memory, b = sims.C.eepromBackend.memory, d = [];
for (let i = 0; i < 1024; i++) if ((a[i] | 0) !== (b[i] | 0)) d.push(i + ':O=' + (a[i] | 0).toString(16) + '/C=' + (b[i] | 0).toString(16));
console.log('EEPROM diffs:', d.length, d.slice(0, 10).join(' '));
console.log('O[0..15]', Array.from(a.slice(0, 16)).map(x => (x | 0).toString(16)).join(' '));
console.log('C[0..15]', Array.from(b.slice(0, 16)).map(x => (x | 0).toString(16)).join(' '));
