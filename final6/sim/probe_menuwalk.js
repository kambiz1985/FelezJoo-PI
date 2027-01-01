/* Step through every menu row on both images and compare the LCD.
 *   node probe_menuwalk.js [eeprom.hex]
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const ef = process.argv[2] || (X + '/x3_reference/x3_335_eeprom_full.hex');
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(ef, 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const symf = path.join(__dirname, 'symbols_fw.json');
function mk(hex, symbols) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const o = mk(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json');
const c = mk(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf);
const txt = (s) => s.lcd.grid.map(r => r.join('')).join('|');
for (let t = 0; t < 12000; t += 10) { o.advance(10); c.advance(10); }   /* to the search screen */
o.pressKey('OK', 120); c.pressKey('OK', 120);
for (let t = 0; t < 600; t += 10) { o.advance(10); c.advance(10); }
console.log('menu entry  O', JSON.stringify(txt(o)));
console.log('            C', JSON.stringify(txt(c)));
/* The idle menu loop waits 166.7 ms, so a 120 ms press is missed by either image
 * at random and the two walk out of step.  Press 220 ms and wait until the oracle
 * LCD really changed: what is compared here is the rendering of each row. */
let diffs = 0;
for (let row = 0; row < 12; row++) {
  const a = txt(o), b = txt(c);
  console.log((a === b ? '  = ' : '  ! ') + 'row ' + row + ' O ' + JSON.stringify(a));
  if (a !== b) { diffs++; console.log('              C ' + JSON.stringify(b)); }
  o.key('DOWN', true); c.key('DOWN', true);
  /* hold until *both* images reacted, otherwise the faster one releases the key
   * before the slower one has sampled it and only one of them steps */
  let oMoved = false, cMoved = false;
  for (let k = 0; k < 60; k++) {
    o.advance(10); c.advance(10);
    if (txt(o) !== a) oMoved = true;
    if (txt(c) !== b) cMoved = true;
    if (oMoved && cMoved) break;
  }
  o.key('DOWN', false); c.key('DOWN', false);
  for (let t = 0; t < 250; t += 10) { o.advance(10); c.advance(10); }
}
console.log('row diffs:', diffs);
