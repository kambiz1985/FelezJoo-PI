// Step 9.3a comparison: ORIGINAL x3 3.35 FULL vs agent2/fw (search loop).
//   node cmp_search.js [freq] [pulse_us] [frames]
// Frame k of each side is the k-th search frame after the baseline threshold
// becomes non-zero (the first frame that can show the idle screen).
// Compared per frame: the 14-pulse TX/ADC event list (relative to the first
// TX-on), window sum, 2-frame average, baseline thr/idx/ring, iron counter,
// window, battery and both LCD rows.
const fs = require('fs'), path = require('path');
const X = path.join(__dirname, '../../firmware/x3clone');
const { FelezSim } = require(X + '/sim/felezsim.js');

const eep0 = new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X + '/x3_reference/x3_335_eeprom_full.hex', 'utf8').split(/\r?\n/)) {
  if (l[0] !== ':' || l.substr(7, 2) !== '00') continue;
  const n = parseInt(l.substr(1, 2), 16), a = parseInt(l.substr(3, 4), 16);
  for (let i = 0; i < n; i++) eep0[a + i] = parseInt(l.substr(9 + 2 * i, 2), 16);
}
const freq = +(process.argv[2] || 200), pw = +(process.argv[3] || 160), NF = +(process.argv[4] || 10);
const eep = eep0.slice(); eep[0] = freq & 255; eep[1] = freq >> 8; eep[2] = pw & 255; eep[3] = pw >> 8;
if (process.argv[5]) eep[9] = +process.argv[5];    // Delay
if (process.argv[6]) eep[11] = +process.argv[6];   // Integ.W samples
if (process.argv[7]) eep[15] = +process.argv[7];   // Sensitivity

const symFile = path.join(__dirname, 'symbols_fw.json');
const sym = JSON.parse(fs.readFileSync(symFile, 'utf8')).addr;  // from agent2/fw/build.sh

function run(hex, symbols, isOrig, stim) {
  const s = new FelezSim({ hex, symbols, eeprom: eep.slice(), skipDataSeed: true });
  Object.assign(s.stim, { fbSatUs: 10, fbAmp: 400, fbDecay: 10, fbSign: -1, noise: 0, batVolts: 16.5 }, stim || {});
  const cpu = s.cpu, dv = cpu.dataView;
  const u16 = a => dv.getUint16(a, true);
  const ev = [];
  for (const [addr, name] of [[0x7a, 'ADC'], [0x25, 'PORTB']]) {
    const h = cpu.writeHooks[addr];
    cpu.writeHooks[addr] = (v, old, a, m) => {
      const o = cpu.data[addr];
      if (name === 'PORTB') { if ((v ^ o) & 4) ev.push([cpu.cycles, (v & 4) ? 'TXoff' : 'TXon']); }
      else ev.push([cpu.cycles, 'ADC=' + v.toString(16)]);
      return h ? h(v, old, a, m) : undefined;
    };
  }
  const state = (c) => {
    const d = c.data;
    if (isOrig) {
      const Y = d[28] | (d[29] << 8);
      return { sum: u16(Y + 42), prev: u16(Y + 44), thr: d[10] | (d[11] << 8), idx: d[0x62a],
        ring: [1, 2, 3, 4, 5].map(i => u16(0x54d + 2 * i)), win0: d[0x62c], win1: d[0x62d],
        iron: u16(0x61b), batt: u16(0x3f5) };
    }
    return { sum: u16(sym.sum), prev: u16(sym.prev), thr: u16(sym.thr), idx: d[sym.idx],
      ring: [1, 2, 3, 4, 5].map(i => u16(sym.ring + 2 * i)), win0: d[sym.win0], win1: d[sym.win1],
      iron: u16(sym.iron), batt: u16(sym.batt) };
  };
  const marks = [];
  s.pcWatch = new Map([[isOrig ? (0x2854 >> 1) : (sym.fj_frame >> 1), (c) => {
    marks.push({ cyc: c.cycles, st: state(c), lcd: s.lcd.grid.map(r => r.join('')) });
  }]]);
  for (let t = 0; t < 22000; t += 50) {
    s.advance(50);
    if (marks.length > 2 && s.lcd.grid[1].join('').startsWith('_')) break;
  }
  for (let t = 0; t < 60000 && marks.length < NF + 12; t += 100) s.advance(100);
  const i0 = marks.findIndex(m => m.st.thr !== 0);
  const keep = marks.slice(i0, i0 + NF + 1);
  const frames = keep.map((m, i) => {
    const a = m.cyc, b = keep[i + 1] ? keep[i + 1].cyc : null;
    const evs = b ? ev.filter(e => e[0] >= a && e[0] < b) : [];
    const t0 = evs.find(e => e[1] === 'TXon');
    return {
      st: m.st, lcd: m.lcd, period: b ? (b - a) / 20 : null,
      list: t0 ? evs.map(e => ((e[0] - t0[0]) / 20).toFixed(2) + ':' + e[1]) : [],
      tail: t0 ? (() => { const i = evs.map(e => e[1]).lastIndexOf('TXoff');
        return evs.slice(i + 1).map(e => ((e[0] - t0[0]) / 20).toFixed(2) + ':' + e[1]); })() : [],
    };
  });
  return { frames, initFrames: i0 };
}

const O = run(X + '/x3_reference/x3_335_firmware_full.hex', X + '/sim/symbols_x3.json', true);
const N = run(path.join(__dirname, '../hex/x3_335_clone_final.hex'), symFile, false);
const pad = (v, n) => String(v).padStart(n);
// pulse-train part of an event list: everything up to and including the last TXoff
const names = (l) => l.map(x => x.split(':')[1]);
// pulse train = first TXon .. last TXoff ; preamble = everything before the first TXon
const cut = (l) => { const a = names(l).indexOf('TXon'), b = names(l).lastIndexOf('TXoff');
  return l.slice(a, b + 1); };
const pre = (l) => l.slice(0, names(l).indexOf('TXon'));
// preamble offsets may differ by up to 5 cycles (0.25 us): the ADC prescaler phase is
// free running, so the original itself jitters between -392.55 and -392.80 us.
const preOk = (a, b) => a.length === b.length && a.every((x, i) => x.split(':')[1] === b[i].split(':')[1] &&
  Math.abs(parseFloat(x) - parseFloat(b[i])) <= 0.26);
let bad = 0;
console.log(`search frames before thr!=0: original ${O.initFrames}, new ${N.initFrames}`);
console.log('frame   sum  orig/new    thr  orig/new  idx o/n    win      iron o/n   period us o/n   events   lcd');
for (let i = 0; i < Math.min(O.frames.length, N.frames.length); i++) {
  const o = O.frames[i], n = N.frames[i];
  const stSame = o.st.sum === n.st.sum && o.st.prev === n.st.prev && o.st.thr === n.st.thr &&
    o.st.idx === n.st.idx && JSON.stringify(o.st.ring) === JSON.stringify(n.st.ring) &&
    o.st.iron === n.st.iron && o.st.win0 === n.st.win0 && o.st.win1 === n.st.win1 &&
    o.st.batt === n.st.batt;
  const evSame = JSON.stringify(cut(o.list)) === JSON.stringify(cut(n.list)) && preOk(pre(o.list), pre(n.list));
  const lcdSame = JSON.stringify(o.lcd) === JSON.stringify(n.lcd);
  if (!stSame || !evSame || !lcdSame) bad++;
  console.log(pad(i, 4), pad(o.st.sum, 7) + '/' + pad(n.st.sum, 7), pad(o.st.thr, 6) + '/' + pad(n.st.thr, 6),
    pad(o.st.idx, 3) + '/' + pad(n.st.idx, 3), '[' + o.st.win0 + ',' + o.st.win1 + ')',
    pad(o.st.iron, 4) + '/' + pad(n.st.iron, 4),
    pad(o.period == null ? '-' : o.period.toFixed(0), 7) + '/' + pad(n.period == null ? '-' : n.period.toFixed(0), 7),
    (evSame ? '  same' : ' DIFF ') + ' ' + o.list.length + '/' + n.list.length,
    lcdSame ? 'same' : JSON.stringify(o.lcd) + ' vs ' + JSON.stringify(n.lcd),
    stSame ? '' : ' STATE-DIFF' + JSON.stringify([o.st,n.st]));
  if (!evSame) {
    const L = Math.max(o.list.length, n.list.length);
    for (let k = 0; k < L; k++) if (o.list[k] !== n.list[k]) { console.log('   event diff at', k, o.list[k], n.list[k]); break; }
  }
}
console.log('LCD frame 0  original', JSON.stringify(O.frames[0].lcd), '\n              new     ', JSON.stringify(N.frames[0].lcd));
const n = Math.min(O.frames.length, N.frames.length);
let trainBad = 0, tailBad = 0, stBad = 0, lcdBad = 0;
for (let i = 0; i < n; i++) {
  const o = O.frames[i], nf = N.frames[i];
  if (JSON.stringify(cut(o.list)) !== JSON.stringify(cut(nf.list))) trainBad++;
  if (!preOk(pre(o.list), pre(nf.list))) trainBad++;
  if (JSON.stringify(o.tail) !== JSON.stringify(nf.tail)) tailBad++;
  if (JSON.stringify(o.st) !== JSON.stringify(nf.st)) stBad++;
  if (JSON.stringify(o.lcd) !== JSON.stringify(nf.lcd)) lcdBad++;
}
const avg = a => (a.reduce((x, y) => x + y, 0) / a.length).toFixed(0);
console.log(`frames ${n} (preamble tolerance 0.26us): pulse-train diffs ${trainBad}, state diffs ${stBad}, LCD diffs ${lcdBad}, ` +
  `post-pulse-tail diffs ${tailBad}`);
console.log(`frame period us: original ${avg(O.frames.slice(0, -1).map(f => f.period))}, ` +
  `new ${avg(N.frames.slice(0, -1).map(f => f.period))}`);
