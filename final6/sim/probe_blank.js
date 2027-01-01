/* Blank-EEPROM boot of the ORACLE, step by step:
 *   node probe_blank.js <eeprom.hex> [pressOKatMs] [ms]
 * Logs every LCD text change, every OCR0B/OCR0A/OCR2A write and every EEPROM write.
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const ef = process.argv[2] || '/tmp/eep_blank.hex';
const okAt = +(process.argv[3] || 0), ms = +(process.argv[4] || 20000);
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(ef, 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const s = new FelezSim({ hex: X + '/x3_reference/x3_335_firmware_full.hex',
                         symbols: X + '/sim/symbols_x3.json', eeprom: eep, skipDataSeed: true });
Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
const T = () => (s.cpu.cycles / 20000).toFixed(0);
const eb = s.eepromBackend, orig = eb.writeMemory.bind(eb);
eb.writeMemory = (a, v) => { if (eb.memory[a] !== (v & 0xff))
  console.log(T() + 'ms  EE[' + a + '] = ' + (v & 0xff).toString(16) + '  pc=0x' + ((s.cpu.pc * 2) & 0xffff).toString(16)); return orig(a, v); };
for (const [a, nm] of [[0x47, 'OCR0A'], [0x2c, 'OCR0B'], [0x44, 'TCCR0A'], [0x45, 'TCCR0B'], [0xb3, 'OCR2A'], [0xb0, 'TCCR2A']])
  s.cpu.writeHooks[a] = (v, old) => console.log(T() + 'ms  ' + nm + ' ' + old + '->' + v);
const txt = () => s.lcd.grid.map(r => r.join('')).join('|');
let last = '';
let pressed = false;
for (let t = 0; t < ms; t += 10) {
  s.advance(10);
  const a = txt();
  if (a !== last) { last = a; console.log(T() + 'ms  LCD ' + JSON.stringify(a)); }
  if (okAt && !pressed && t >= okAt) { pressed = true; s.pressKey('OK', 120); console.log(T() + 'ms  >>> OK pressed'); }
}
console.log('final LCD', JSON.stringify(txt()));
console.log('RAM 549/54a', s.cpu.data[0x549].toString(16), s.cpu.data[0x54a].toString(16),
            ' win', s.cpu.data[0x62c] + ':' + s.cpu.data[0x62d], ' thr', s.cpu.data[10] | (s.cpu.data[11] << 8));
console.log('EEPROM[0..15]', Array.from(eb.memory.slice(0, 16)).map(x => (x | 0).toString(16)).join(' '));
