/* Every EEPROM byte write of each image: time, address, value, pc.
 *   node probe_eew.js <eeprom.hex> [ms]
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const eef = process.argv[2] || (X + '/x3_reference/x3_335_eeprom_full.hex');
const ms = +(process.argv[3] || 12000);
const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(eef, 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
for (const a of process.argv.slice(4)) {          /* addr=value overrides */
  const [k, v] = a.split('=');
  eep[+k] = +v;
}
const symf = path.join(__dirname, 'symbols_fw.json');
function mk(hex, symbols, tag) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
  s.log = [];
  const eb = s.eepromBackend;
  const orig = eb.writeMemory.bind(eb);
  eb.writeMemory = (addr, value) => {
    if (eb.memory[addr] !== (value & 0xff))
      s.log.push(tag + ' t=' + (s.cpu.cycles / 20000).toFixed(0) + 'ms [' + addr + '] ' +
                 (eb.memory[addr] | 0).toString(16) + '->' + (value & 0xff).toString(16) +
                 ' pc=0x' + ((s.cpu.pc * 2) & 0xffff).toString(16) +
                 ' sp=0x' + (s.cpu.data[0x5d] | (s.cpu.data[0x5e] << 8)).toString(16) +
                 ' stack=' + (() => { const sp = s.cpu.data[0x5d] | (s.cpu.data[0x5e] << 8);
                   const out = []; for (let k = 1; k <= 8; k += 2) out.push(((s.cpu.data[sp + k + 1] << 8) | s.cpu.data[sp + k]).toString(16));
                   return out.join(','); })());
    return orig(addr, value);
  };
  return s;
}
const o = mk(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json', 'O');
const c = mk(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symf, 'C');
for (let t = 0; t < ms; t += 10) { o.advance(10); c.advance(10); }
console.log('ORACLE EEPROM writes:', o.log.length);
console.log(o.log.slice(0, 12).join('\n'));
console.log('CLONE  EEPROM writes:', c.log.length);
console.log(c.log.slice(0, 12).join('\n'));
