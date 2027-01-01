/* Operating counter (flash 0x4686..0x470A) -- read the divide result directly.
 *
 * The block divides a 32-bit counter (Y+0x14) by a 16-bit limit and increments
 * EEPROM word 4 when the quotient reaches 3.  Which value ends up in the limit
 * is not written down anywhere, so this probe stops the oracle right after the
 * divide (pc = 0x46C6, i.e. word address 0x2363) and dumps the register values:
 *   r30:r31:r22:r23 = quotient, r4:r5 = the value used as the limit,
 *   Y+0x14..Y+0x17 = the counter, 0x0628 = the loop-mode flag.
 *
 *   node probe_cnt.js [ms=40000]
 */
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');
const ms = +(process.argv[2] || 40000);

const eep = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const s = new FelezSim({ hex: X + '/x3_reference/x3_335_firmware_full.hex',
                         symbols: X + '/sim/symbols_x3.json', eeprom: eep.slice(), skipDataSeed: true });
Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 });
const D = s.cpu.data;
s.hits = [];
s.pcWatch = new Map();
s.pass = 0; s.c0 = 0; s.costs = [];
s.pcWatch.set(0x4686 >> 1, (cpu) => { s.c0 = cpu.cycles; });
s.pcWatch.set(0x470a >> 1, (cpu) => { if (s.c0 && s.costs.length < 400) s.costs.push(cpu.cycles - s.c0); });
s.pcWatch.set(0x46d6 >> 1, () => { s.pass++; });   /* reached the increment */
s.pcWatch.set(0x46c6 >> 1, (cpu) => {                 /* right after call 0x5170 */
  const y = D[28] | (D[29] << 8);
  s.hits.push({
    t: (cpu.cycles / 20000).toFixed(0),
    q: (D[30] | (D[31] << 8) | (D[22] << 16) | (D[23] << 24)) >>> 0,
    r4: D[4] | (D[5] << 8), m628: D[0x28 + 0x600] | 0, mem628: D[0x0628],
    cnt: (D[y + 0x14] | (D[y + 0x15] << 8) | (D[y + 0x16] << 16) | (D[y + 0x17] << 24)) >>> 0,
  });
});
for (let t = 0; t < ms; t += 100) s.advance(100);
console.log('times the increment block was entered:', s.pass, ' EEPROM[4..5] =',
            s.eepromBackend.memory[4] | 0, s.eepromBackend.memory[5] | 0);
console.log(`hits: ${s.hits.length}`);
for (const h of s.hits.slice(0, 3)) console.log(' first', JSON.stringify(h));
for (const h of s.hits.slice(-3)) console.log(' last ', JSON.stringify(h));
const q = s.hits.map((h) => h.q), lim = s.hits.map((h) => h.r4);
console.log('quotient min/max:', Math.min(...q), Math.max(...q),
            ' limit values seen:', [...new Set(lim)].join(','),
            ' 0x0628:', [...new Set(s.hits.map((h) => h.mem628))].join(','));
if (s.costs.length) {
  const c = s.costs.slice(10);
  console.log('counter block cost (cycles): min', Math.min(...c), 'max', Math.max(...c),
              'mean', (c.reduce((a,b)=>a+b,0)/c.length).toFixed(1), 'n', c.length);
}
console.log('counter at end:', s.hits.length ? s.hits[s.hits.length - 1].cnt : 'n/a');
