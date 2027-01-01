/* What the ORACLE has in the audio registers right after power-up. */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const which = process.argv[2] === 'new' ? 'new' : 'orig';
const hex = which === 'orig' ? X + '/x3_reference/x3_335_firmware_full.hex'
                             : path.join(__dirname, '../hex/x3_335_clone_final.hex');
const sym = which === 'orig' ? X + '/sim/symbols_x3.json' : path.join(__dirname, 'symbols_fw.json');
const s = new FelezSim({ hex, symbols: sym, eeprom: eep.slice(), skipDataSeed: true });
Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
const d = s.cpu.data;
for (let t = 0; t < (+process.argv[3] || 0); t += 200) { s.advance(200); }
for (let t = 0; t <= (+process.argv[4] || 1200); t += 50) {
  console.log(String(t).padStart(5),
    'TCCR2A=' + d[0xb0], 'TCCR2B=' + d[0xb1], 'OCR2A=' + d[0xb3], 'OCR0A=' + d[0x47],
    'ram0625=' + d[0x625], 'vol063F=' + d[0x63f], 'tone0654=' + d[0x654]);
  s.advance(50);
}
