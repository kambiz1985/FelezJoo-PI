/* Hold DOWN (or any key) for holdms and log every menu step, both images in lockstep.
 *   node probe_hold.js [holdms] [KEY]
 * pressKey() advances the simulator itself, so the key is driven by hand here:
 * both images must see exactly the same stimulus timeline.
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const hold = +(process.argv[2] || 600), KEY = process.argv[3] || 'DOWN';
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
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
  s.T = 0; s.ev = []; sims[tag] = s;
}
const txt = (s) => s.lcd.grid.map(r => r.join('')).join('|');
const adv = (ms) => { for (let i = 0; i < ms; i += 10) { for (const tag of ['O', 'C']) { const s = sims[tag]; s.advance(10); s.T += 10; } } };
adv(12000);
for (const tag of ['O', 'C']) { sims[tag].key('OK', true); }
adv(120); for (const tag of ['O', 'C']) sims[tag].key('OK', false);
adv(800);
for (const tag of ['O', 'C']) { sims[tag].prev = txt(sims[tag]); sims[tag].t0 = sims[tag].T; sims[tag].key(KEY, true); }
/* The LCD is written character by character, so a 10 ms grid sees every
 * intermediate state.  Count a step only when the text differs from the last
 * *logged* state and at least 60 ms have passed, which merges the transients. */
for (let t = 0; t < hold; t += 10) {
  adv(10);
  for (const tag of ['O', 'C']) {
    const s = sims[tag], cur = txt(s);
    if (cur !== s.prev && s.T - (s.lastT || -1e9) >= 60) {
      s.ev.push((s.T - s.t0) + 'ms ' + JSON.stringify(s.lcd.grid[0].join('') + '/' + s.lcd.grid[1].join('')));
      s.lastT = s.T;
    }
    s.prev = cur;
  }
}
for (const tag of ['O', 'C']) sims[tag].key(KEY, false);
adv(800);
for (const tag of ['O', 'C']) {
  console.log(tag, KEY, 'held', hold, 'ms -> steps:', sims[tag].ev.length);
  console.log('  ' + sims[tag].ev.join('\n  '));
}
