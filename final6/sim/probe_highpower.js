/* " High Power !" guard -- accept / refuse table over both images.
 *
 * The guard runs when OK is held in the menu (flash 0x1C76..0x1CE6):
 *     refuse  <=>  1.4142 * ln(Pulse) + ln(Frequency) > 14.5
 * (0x1C76 pulse -> log, 0x1C88 constant 0x3FB50481, 0x1C9C frequency -> log,
 *  0x1CB6 add, 0x1CBE 14.5 = 0x41680000, 0x1CCA/0x1CCC compare).
 *
 * The pair is planted in the EEPROM image (bytes 0..1 frequency, 2..3 pulse,
 * both little endian) so both images boot with it, then the menu is opened and
 * OK is pressed.  The verdict is read off the LCD: the oracle clears the screen
 * and prints the string at flash 0x0446 = "  High Power !" (0x1CD0..0x1CDC).
 *
 *   node probe_highpower.js "freq,pulse" "freq,pulse" ...
 *   node probe_highpower.js            (built-in boundary table)
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');

const base = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) base[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}

/* boundary frequency for a given pulse:  ln(f) = 14.5 - 1.4142 * ln(p) */
const bnd = (p) => Math.exp(14.5 - 1.4142 * Math.log(p));
const TABLE = [
  ['414,400', 'accept (just below)'], ['415,400', 'refuse (just above)'],
  ['302,500', 'accept'], ['303,500', 'refuse'],
  ['623,300', 'accept'], ['624,300', 'refuse'],
  ['350,450', 'accept'], ['351,450', 'refuse'],
  ['501,350', 'accept'], ['502,350', 'refuse'],
  ['806,250', 'accept'], ['807,250', 'refuse'],
  ['999,160', 'accept (boundary above the 999 limit)'],
  ['999,200', 'accept'],
  ['999,100', 'accept'],
  ['35,500', 'accept (x = 12.34)'],
  ['900,500', 'refuse (x = 15.59)'],
  ['200,400', 'accept (x = 14.28)'],
  ['700,400', 'refuse (x = 14.89)'],
  ['500,300', 'accept (x = 14.35)'],
  ['560,300', 'refuse (x = 14.47 ... borderline)'],
];
const pts = process.argv.length > 2 ? process.argv.slice(2).map((s) => [s, '']) : TABLE;

function mk(hex, sym, eeprom) {
  const s = new FelezSim({ hex, symbols: sym, eeprom: eeprom.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  return s;
}
const txt = (s) => s.lcd.grid.map((r) => r.join('')).join('|');

let bad = 0, n = 0;
console.log(' freq pulse      x   expected                          oracle             clone');
for (const [pt, note] of pts) {
  const [f, p] = pt.split(',').map(Number);
  const eep = base.slice();
  eep[0] = f & 0xff; eep[1] = f >> 8;
  eep[2] = p & 0xff; eep[3] = p >> 8;
  const o = mk(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json', eep);
  const c = mk(path.join(__dirname, '../hex/x3_335_clone_final.hex'), path.join(__dirname, 'symbols_fw.json'), eep);
  const adv = (ms) => { for (let i = 0; i < ms; i += 10) { o.advance(10); c.advance(10); } };
  adv(13000);
  o.pressKey('OK', 150); c.pressKey('OK', 150);
  adv(800);
  const inMenu = txt(o).indexOf('Pulse Width') >= 0;
  o.key('OK', true); c.key('OK', true);
  let vo = '?', vc = '?';
  for (let i = 0; i < 80; i++) {                    /* 800 ms, 10 ms grid */
    adv(10);
    if (i === 20) { o.key('OK', false); c.key('OK', false); }
    if (vo === '?' && txt(o).indexOf('High Power') >= 0) vo = 'refuse';
    if (vc === '?' && txt(c).indexOf('High Power') >= 0) vc = 'refuse';
    if (vo === '?' && i === 30 && txt(o).indexOf('High Power') < 0) vo = 'accept';
    if (vc === '?' && i === 30 && txt(c).indexOf('High Power') < 0) vc = 'accept';
  }
  o.key('OK', false); c.key('OK', false);
  /* float32, exactly like the firmware: 1.4142f * logf(pulse) + logf(freq) */
  const x = Math.fround(Math.fround(Math.fround(1.4142) * Math.fround(Math.log(p))) + Math.fround(Math.log(f)));
  const want = x > 14.5 ? 'refuse' : 'accept';
  n++;
  if (vo !== vc || vo !== want) bad++;
  const flag = vo === vc ? (vo === want ? '  ok ' : ' FORMULA') : '  DIFF';
  console.log(`${String(f).padStart(5)}${String(p).padStart(6)}${x.toFixed(4).padStart(8)}   ` +
    `${(note || '').padEnd(34)}${vo.padEnd(8)}${vc.padEnd(8)}${flag}${inMenu ? '' : '  [MENU NOT OPEN]'}`);
}
console.log(`\n${n} points, ${bad} mismatches between the two images (or vs the formula).`);
console.log(`boundary frequencies: pulse 300 -> ${bnd(300).toFixed(1)}, 350 -> ${bnd(350).toFixed(1)}, ` +
  `400 -> ${bnd(400).toFixed(1)}, 450 -> ${bnd(450).toFixed(1)}, 500 -> ${bnd(500).toFixed(1)}`);
process.exitCode = bad ? 1 : 0;
