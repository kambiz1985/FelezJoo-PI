/* Menu-exit timeline probe, both images in lockstep.
 *
 * Opens the menu, walks to <row>, applies <presses> RIGHT steps and then presses
 * OK.  From the OK press on, it records every event of the oracle and of the
 * clone on one shared millisecond axis:
 *   LCD   - the 2-line text changed (merged: changes closer than 20 ms grouped)
 *   EE    - an EEPROM cell really changed (address, old->new, writing PC)
 *   TI    - a write to a timer/LED register: 0xB3 OCR2A, 0xB0 TCCR2A,
 *           0xB1 TCCR2B, 0x47 OCR0A, 0x48 OCR0B, 0x27 DDRC
 *
 *   node probe_menuexit.js [row=2] [presses=1] [watchMs=3000]
 *
 * Flash references: menu entry 0x127A, shared key/delay block 0x1BFE, OK test
 * 0x1C72, High-Power guard 0x1C76..0x1CE6, EEPROM write-back 0x1CE8..0x1E0E,
 * re-balance screens 0x1E10..0x1F42, tone block 0x1F50..0x1FF0.
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');

const row = +(process.argv[2] || 2), presses = +(process.argv[3] || 1), watch = +(process.argv[4] || 3000);

const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}

const REGS = { 0xb0: 'TCCR2A', 0xb1: 'TCCR2B', 0xb3: 'OCR2A', 0x47: 'OCR0A', 0x48: 'OCR0B', 0x27: 'DDRC' };
const sims = {};
for (const [tag, hex, sym] of [
  ['O', X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json'],
  ['C', path.join(__dirname, '../hex/x3_335_clone_final.hex'), path.join(__dirname, 'symbols_fw.json')]]) {
  const s = new FelezSim({ hex, symbols: sym, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  s.T = 0; s.ev = []; s.armed = false; s.lastTxt = '';
  const eb = s.eepromBackend, ow = eb.writeMemory.bind(eb);
  eb.writeMemory = (a, v) => {
    if (s.armed && (eb.memory[a] | 0) !== (v & 0xff))
      s.ev.push(`${s.T - s.t0} EE [${a}] ${(eb.memory[a] | 0).toString(16)}->${(v & 0xff).toString(16)} pc=0x${((s.cpu.pc * 2) & 0xffff).toString(16)}`);
    return ow(a, v);
  };
  for (const a of Object.keys(REGS)) {
    const io = +a, ow2 = s.cpu.writeHooks[io];
    s.cpu.writeHooks[io] = (v, old, addr, mask) => {
      if (s.armed && (v & 0xff) !== (old & 0xff))
        s.ev.push(`${s.T - s.t0} TI ${REGS[a]}=0x${(v & 0xff).toString(16)} (was 0x${(old & 0xff).toString(16)}) pc=0x${((s.cpu.pc * 2) & 0xffff).toString(16)}`);
      if (ow2) return ow2(v, old, addr, mask);
    };
  }
  sims[tag] = s;
}
const txt = (s) => s.lcd.grid.map((r) => r.join('')).join('|');
const adv = (ms) => { for (let i = 0; i < ms; i += 5) for (const t of ['O', 'C']) { sims[t].advance(5); sims[t].T += 5; } };
const press = (k, ms) => { for (const t of ['O', 'C']) sims[t].key(k, true); adv(ms); for (const t of ['O', 'C']) sims[t].key(k, false); adv(80); };

adv(12000);
press('OK', 150); adv(700);
for (let i = 0; i < row; i++) { press('DOWN', 200); adv(250); }
for (let i = 0; i < presses; i++) press('RIGHT', 200);
adv(300);
console.log('before OK   O', JSON.stringify(txt(sims.O)));
console.log('            C', JSON.stringify(txt(sims.C)));
for (const t of ['O', 'C']) { sims[t].ev = []; sims[t].t0 = sims[t].T; sims[t].armed = true; sims[t].lastTxt = txt(sims[t]); }
for (const t of ['O', 'C']) sims[t].key('OK', true);
/* sample the LCD on a 5 ms grid and log text changes, merged over 20 ms */
let lastLog = { O: -1e9, C: -1e9 };
for (let t = 0; t < watch; t += 5) {
  adv(5);
  for (const tag of ['O', 'C']) {
    const s = sims[tag], cur = txt(s);
    if (cur !== s.lastTxt && s.T - lastLog[tag] >= 20) {
      s.ev.push(`${s.T - s.t0} LCD ${JSON.stringify(s.lcd.grid[0].join(''))} / ${JSON.stringify(s.lcd.grid[1].join(''))}`);
      lastLog[tag] = s.T;
    }
    s.lastTxt = cur;
  }
  if (t === 150) for (const t2 of ['O', 'C']) sims[t2].key('OK', false);
}
for (const t of ['O', 'C']) sims[t].armed = false;
for (const tag of ['O', 'C']) {
  const s = sims[tag];
  console.log(`\n=== ${tag}: ${s.ev.length} events after OK ===`);
  console.log('  ' + s.ev.join('\n  '));
}
const a = sims.O.eepromBackend.memory, b = sims.C.eepromBackend.memory, d = [];
for (let i = 0; i < 1024; i++) if ((a[i] | 0) !== (b[i] | 0)) d.push(i);
console.log('\nEEPROM diffs after exit:', d.length, d.slice(0, 12).join(' '));
