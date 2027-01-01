/* Dump the 70-word sample table (oracle RAM 0x046F, clone fj_tbl) at a frame
 * boundary and compare two images.
 *   node probe_tbl.js orig|clone <hexfile> <amp> [tbladdr]
 * Both runs use the same stimulus timeline, so identical tables mean identical
 * sampling; a small constant difference points at a timing offset.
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
const kind = process.argv[2] || 'orig';
const hex = process.argv[3] || (kind === 'clone' ? path.join(__dirname, '../hex/x3_335_clone_final.hex')
                                                 : X + '/x3_reference/x3_335_firmware_full.hex');
const amp = +(process.argv[4] || 400);
const TBL = +(process.argv[5] || (kind === 'clone' ? 0x0360 : 0x046F));
const sym = kind === 'clone' ? path.join(__dirname, 'symbols_fw.json') : X + '/sim/symbols_x3.json';
const s = new FelezSim({ hex, symbols: sym, eeprom: eep, skipDataSeed: true });
Object.assign(s.stim, { fbSatUs: 10, fbAmp: amp, fbDecay: 8, fbSign: -1, noise: 0, batVolts: 16.5 });
for (let t = 0; t < 14000; t += 200) s.advance(200);
s.advance(120);                                  /* land inside a frame */
const w = [];
for (let i = 0; i < 70; i++) w.push(s.cpu.data[TBL + 2 * i] | (s.cpu.data[TBL + 2 * i + 1] << 8));
console.log(kind + ' ' + JSON.stringify(w));
