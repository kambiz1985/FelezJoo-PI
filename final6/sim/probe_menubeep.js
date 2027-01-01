/* Does the original make a sound while the menu is used?
 *
 * The item-9 hypothesis was that every menu handler jumps to 0x1BFE after
 * playing a per-row tone through the tone block at 0x1F50.  The listing says
 * otherwise: 0x1BFE..0x1C76 contains nothing but PIN reads and 0x4D34 delays,
 * and the only caller of the tone block is 0x43BC (search loop).  This probe
 * measures it: it walks the whole menu (12 rows, one RIGHT step each, then a
 * LEFT step back) and counts every write to the four sound registers and to
 * the LED port that the tone block touches:
 *     0xB3 OCR2A, 0xB0 TCCR2A, 0xB1 TCCR2B, 0x47 OCR0A, 0x48 OCR0B, 0x27 DDRC
 * Writes during the menu-open press and during the exit press are skipped, so
 * only the navigation itself is counted.
 *
 *   node probe_menubeep.js [pressMs=200]
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const PRESS = +(process.argv[2] || 200);

const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const NAME = { 0xb0: 'TCCR2A', 0xb1: 'TCCR2B', 0xb3: 'OCR2A', 0x47: 'OCR0A', 0x48: 'OCR0B', 0x27: 'DDRC' };
const sims = {};
for (const [tag, hex, sym] of [
  ['O', X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json'],
  ['C', path.join(__dirname, '../hex/x3_335_clone_final.hex'), path.join(__dirname, 'symbols_fw.json')]]) {
  const s = new FelezSim({ hex, symbols: sym, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  s.armed = false; s.w = []; s.T = 0;
  for (const a of Object.keys(NAME)) {
    const io = +a, ow = s.cpu.writeHooks[io];
    s.cpu.writeHooks[io] = (v, old, addr, mask) => {
      if (s.armed && (v & 0xff) !== (old & 0xff))
        s.w.push(`${NAME[a]}=0x${(v & 0xff).toString(16)} pc=0x${((s.cpu.pc * 2) & 0xffff).toString(16)}`);
      if (ow) return ow(v, old, addr, mask);
    };
  }
  sims[tag] = s;
}
const txt = (s) => s.lcd.grid.map((r) => r.join('')).join('|');
const adv = (ms) => { for (let i = 0; i < ms; i += 10) for (const t of ['O', 'C']) { sims[t].advance(10); sims[t].T += 10; } };
const press = (k, ms) => { for (const t of ['O', 'C']) sims[t].key(k, true); adv(ms); for (const t of ['O', 'C']) sims[t].key(k, false); adv(80); };

adv(13000);
press('OK', 150); adv(800);          /* open the menu (not counted) */
const open = txt(sims.O);
for (const t of ['O', 'C']) { sims[t].w = []; sims[t].armed = true; sims[t].T0 = sims[t].T; }
/* rows 0..10 only: row 11 is the password editor and row 12 About, which open
 * their own screens (the oracle ends on " New Password : " if they are touched) */
const perRow = [];
for (let r = 0; r <= 10; r++) {
  for (const t of ['O', 'C']) sims[t].n0 = sims[t].w.length;
  press('RIGHT', PRESS); adv(150);
  perRow.push(['O', 'C'].map((t) => sims[t].w.slice(sims[t].n0)));
  if (r < 10) { press('DOWN', PRESS); adv(150); }
}
perRow.forEach((v, r) => {
  const f = (w) => (w.length ? w.join(',') : '-');
  console.log(`row ${String(r).padStart(2)} RIGHT: O [${f(v[0])}]  C [${f(v[1])}]`);
});
for (const t of ['O', 'C']) sims[t].armed = false;
for (const tag of ['O', 'C']) {
  const s = sims[tag];
  console.log(`${tag}: menu navigation of ${(s.T - s.T0)} ms, ${s.w.length} sound/light register writes`);
  if (s.w.length) console.log('   ' + s.w.slice(0, 20).join('\n   '));
  console.log('   LCD now', JSON.stringify(s.lcd.grid[0].join('')), JSON.stringify(s.lcd.grid[1].join('')));
}
console.log('menu screen when navigation started:', JSON.stringify(open));
