#!/usr/bin/env node
/* =====================================================================
 * sim_lift.js — آزمون رگرسیون «بلند کردن کویل / بالانس خودکار» (v16.20 GND_GUARD)
 *
 * سناریو (طبق گزارش کاربر از دستگاه اورجینال مهندس حمید):
 *   1. دستگاه بالا می‌آید و به حالت جستجو می‌رسد (خاک = 0)
 *   2. کویل از زمین بلند می‌شود: جفت‌شدن زمین طی 200ms از 0 به +50 count می‌رود
 *      (رویداد مشترک: هر ۴ تپ با هم جابجا می‌شوند) و ۳ ثانیه نگه داشته می‌شود
 *   3. کویل دوباره پایین آورده می‌شود: +50 -> 0 طی 200ms
 *
 * انتظارات (رفتار اورجینال):
 *   - میتر/نمایشگر اول انحراف را (منفی) نشان می‌دهد — «اول منفی می‌شود»
 *   - هیچ کلاسی (cls) تثبیت نمی‌شود و هیچ صدای الکی تولید نمی‌شود — «بی‌دلیل بوق نزند»
 *   - خط مبنا خودکار انحراف را دنبال می‌کند و دستگاه دوباره متعادل می‌شود — «خودش را بالانس می‌کند»
 *   - هیچ watchdog/reset/overflow رخ نمی‌دهد
 *
 * روی firmware v16.19 این آزمون FAIL می‌شود (بوق الکی + کلاس NONFE هنگام پایین آوردن)
 * و روی v16.20 (GND_GUARD) باید PASS شود.
 *
 * اجرا:
 *   node tools/sim_lift.js [--hex PATH] [--symbols PATH]
 *   پیش‌فرض: build/FelezJoo_v16.20_Full.hex + build/symbols_v16_20.json
 *           (در ریپوی مستقل v16.20: firmware/v16.20/build/...)
 * ===================================================================== */
'use strict';
const path = require('path');
const fs = require('fs');
const { FelezSim } = require('./sim_v16_19.js');

function arg(name, dflt) {
  const i = process.argv.indexOf(name);
  return (i > 0 && process.argv[i + 1]) ? process.argv[i + 1] : dflt;
}
const ROOT = path.join(__dirname, '..');
const CAND = [
  ['build/FelezJoo_v16.20_Full.hex', 'build/symbols_v16_20.json'],
  ['firmware/v16.20/build/FelezJoo_v16.20_Full.hex', 'firmware/v16.20/build/symbols_v16_20.json'],
];
let hex = arg('--hex', null), sym = arg('--symbols', null);
if (!hex || !sym) {
  for (const [h, s] of CAND) {
    if (fs.existsSync(path.join(ROOT, h))) { hex = hex || path.join(ROOT, h); sym = sym || path.join(ROOT, s); break; }
  }
}
if (!hex || !sym || !fs.existsSync(hex) || !fs.existsSync(sym)) {
  console.error('sim_lift: hex/symbols not found. Use --hex PATH --symbols PATH');
  process.exit(2);
}

const sim = new FelezSim({ hex, symbols: sym });
sim.stim.noise = 1.2;                    // نویز واقع‌گرایانه
const dv = sim.cpu.dataView;
const sDs = sim.g('s_ds');
const OFF = { gnd: 106, hold: 107 };     // dspst_t در v16.20: bp_noise@104(2) gnd@106 hold@107

let failures = 0;
function check(name, ok, info) {
  console.log(`${ok ? 'PASS' : 'FAIL'}: ${name}${info ? ' — ' + info : ''}`);
  if (!ok) failures++;
}

sim.bootToSearch();
console.log(`search reached (hex=${path.basename(hex)}). soil=${sim.stim.soil}`);

function snap(tag, edges0) {
  const base = [], med = [];
  for (let k = 0; k < 4; k++) base.push(dv.getInt32(sDs + k * 4, true) >> 12);
  for (let k = 0; k < 4; k++) med.push(dv.getInt16(sDs + 60 + k * 2, true));
  console.log(`${tag}: active=${sim.g8('s_active')} cls=${sim.g8('s_cls_stable')} gnd=${dv.getUint8(sDs + OFF.gnd)}/${dv.getUint8(sDs + OFF.hold)} ` +
    `base16=[${base}] med=[${med}] edges+${sim.audioEdges - edges0} lcd1='${sim.lcd.grid[1].join('')}'`);
}

/* ---- 1) LIFT: ramp soil 0 -> +50 over 200ms, hold 3s ---- */
let edges0 = sim.audioEdges;
let liftEdges = 0, liftClsMax = 0, minStrengthShown = 9999;
const STEP = 50, RAMP_MS = 200;
for (let t = 0; t <= RAMP_MS; t += 20) {
  sim.stim.soil = (STEP * t) / RAMP_MS;
  sim.advance(20);
}
sim.stim.soil = STEP;
for (let i = 0; i < 15; i++) {
  sim.advance(200);
  snap(`LIFT+${(i + 1) * 200}`, edges0);
  liftEdges = Math.max(liftEdges, sim.audioEdges - edges0);
  liftClsMax = Math.max(liftClsMax, sim.g8('s_cls_stable'));
  const m = sim.lcd.grid[1].join('').match(/(-?\d+)/);
  if (m) minStrengthShown = Math.min(minStrengthShown, parseInt(m[1], 10));
}
check('no audio during lift (no false beep)', liftEdges === 0, `edges=${liftEdges}`);
check('no class stabilizes during lift', liftClsMax === 0, `clsMax=${liftClsMax}`);
check('meter goes negative first (like original)', minStrengthShown < 0, `minShown=${minStrengthShown}`);

/* ---- 2) LOWER back: ramp soil +50 -> 0 over 200ms, watch 1.6s ---- */
edges0 = sim.audioEdges;
for (let t = RAMP_MS; t >= 0; t -= 20) {
  sim.stim.soil = (STEP * t) / RAMP_MS;
  sim.advance(20);
}
sim.stim.soil = 0;
let downEdges = 0;
for (let i = 0; i < 8; i++) {
  sim.advance(200);
  snap(`DOWN+${(i + 1) * 200}`, edges0);
  downEdges = Math.max(downEdges, sim.audioEdges - edges0);
}
check('no audio during re-balance/lowering', downEdges === 0, `edges=${downEdges}`);
check('no watchdog/reset/LCD overflow', sim.wdtTimeouts === 0 && sim.restartHits === 0 && sim.lcdOverflows === 0,
  `wdt=${sim.wdtTimeouts} restarts=${sim.restartHits} lcdOvf=${sim.lcdOverflows}`);

console.log(failures === 0 ? '\nLIFT RESULT: PASS' : `\nLIFT RESULT: FAIL (${failures})`);
process.exit(failures === 0 ? 0 : 1);