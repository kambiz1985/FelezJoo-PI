#!/usr/bin/env node
/* =====================================================================
 * sim_gold_sweep.js — جاروب حساسیت «طلای کوچک» روی هر HEX فلزجو
 *
 * هدف: پیدا کردن کوچک‌ترین هدف طلا (حلقه‌های ریز با ثابت زمانی کوتاه)
 * که هر فریم‌ور هنوز آن را تشخیص می‌دهد، و مقایسهٔ نسخه‌ها با هم:
 *   - baseline v16.19 (معماری اورجینال/مشتق سری ۳)
 *   - v16.20 رسمی (firmware/v16.19-Opt/FelezJoo_v16.19P_Full.hex)
 *   - HEXهای سری ۳ (در صورت فراهم شدن جدول نماد — فقط HEX خام کافی نیست)
 *
 * روش (مشابه sim_lift.js): بوت کامل تا حالت جستجو، سپس تزریق هدف
 * نمایی  sig(t) = amp * exp(-t / tau)  روی منحنی فلایبک با نویز واقع‌گرایانه،
 * و کاهش گام‌ای amp تا آخرین دامنه‌ای که دستگاه «فعال» می‌شود (s_active=1)
 * یا کلاس پایدار می‌گیرد (s_cls_stable != 0).
 *
 * اجرا:
 *   node tools/sim_gold_sweep.js --hex <hex> --symbols <json> [--json out.json]
 *   make sim-gold          # جاروب روی baseline و v16.20 رسمی و خروجی جدولی
 *
 * خروجی: برای هر tau، کوچک‌ترین دامنهٔ قابل سنس (counts) + کلاس تثبیت‌شده.
 * کد خروج: 0 = اجرا کامل؛ 1 = خطا (مثلاً نمادهای ناقص).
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
const hex = arg('--hex', path.join(ROOT, 'firmware/v16.19-Opt/FelezJoo_v16.19P_Full.hex'));
const sym = arg('--symbols', path.join(ROOT, 'firmware/v16.19-Opt/symbols_Full.json'));
const jsonOut = arg('--json', null);

if (!fs.existsSync(hex) || !fs.existsSync(sym)) {
  console.error('gold-sweep: hex/symbols not found. Use --hex PATH --symbols PATH');
  process.exit(2);
}

const sim = new FelezSim({ hex, symbols: sym });

/* ثابت‌های آزمون — حلقه‌های طلای کوچک روی کویل معمول ۸..۱۰ اینچ:
 * tau پایین (۸..۱۲us) = سکه/حلقهٔ خیلی ریز؛ ۲۵..۴۰us = حلقهٔ بزرگ‌تر/شمش ریز.
 * دامنه‌ها بر حسب count ADC خام روی تپ اول (همان مقیاس محرک sim_lift). */
const TAUS_US = [8, 12, 18, 25, 40];
const AMP_START = 40;      /* شروع از سیگنال واضح، بعد کاهش تا حد سکوت */
const AMP_MIN = 1;         /* کف مطلق */
const NOISE = 0.4;         /* همان نویز سناریوهای target در sim_v16_19.js */
const SETTLE_MS = 1200;    /* زمان نشست پایه پس از هر تغییر سیگنال */
const PROBE_MS = 800;      /* پنجرهٔ مشاهده برای هر دامنه */

let failures = 0;
function fail(msg) { console.log('FAIL: ' + msg); failures++; }

/* — بوت تا حالت جستجو — */
sim.bootToSearch();
console.log(`boot ok (hex=${path.basename(hex)})`);
if (sim.g('s_active') === null || sim.g('s_cls_stable') === null) {
  fail('required symbols (s_active/s_cls_stable) missing from symbol map');
}

function probe(amp, tau) {
  /* تزریق هدف و بررسی فعال شدن/تثبیت کلاس در پنجرهٔ PROBE_MS */
  sim.stim.tgt = { amp, tau, sign: 1 };
  sim.advance(PROBE_MS);
  const active = sim.g8('s_active');
  const cls = sim.g8('s_cls_stable');
  const edges = sim.audioEdges;        /* فقط برای گزارش */
  sim.stim.tgt = null;
  return { active, cls, edges };
}

function settle() {
  sim.stim.tgt = null;
  sim.advance(SETTLE_MS);
}

const results = [];
sim.stim.noise = NOISE;
settle();

for (const tau of TAUS_US) {
  let amp = AMP_START;
  let lastDetected = null;
  let prevActive = null;
  while (amp >= AMP_MIN) {
    const r = probe(amp, tau);
    if (r.active || r.cls !== 0) {
      lastDetected = { amp, tau, cls: r.cls };
      if (prevActive === true) break;   /* قبلاً در این دامنه هم دیده — کف است */
      prevActive = true;
      amp = Math.max(AMP_MIN, amp - 1); /* کاهش تک‌قدمی نزدیک کف */
    } else {
      if (prevActive === true) break;   /* اولین گم‌شدگی بعد از سنس — قبلی کف است */
      prevActive = false;
      amp = amp > 4 ? Math.floor(amp / 2) : amp - 1;
    }
    settle();
  }
  if (!lastDetected) {
    fail(`tau=${tau}us: even amp=${AMP_START} never detected — symbol map or scenario mismatch`);
  } else {
    console.log(`tau=${tau}us: min detectable amp = ${lastDetected.amp} counts ` +
      `(cls=${lastDetected.cls})`);
  }
  results.push({ tau_us: tau, min_amp: lastDetected ? lastDetected.amp : null,
                 cls: lastDetected ? lastDetected.cls : null });
}

if (jsonOut) {
  fs.writeFileSync(jsonOut, JSON.stringify({
    meta: {
      date: new Date().toISOString().slice(0, 10),
      hex: path.basename(hex),
      harness: 'tools/sim_v16_19.js (avr8js 0.21.1, full-system boot)',
      noise: NOISE, amp_start: AMP_START,
      method: 'binary/descent sweep of exponential target amplitude per tau',
    },
    results,
  }, null, 2) + '\n');
  console.log('wrote ' + jsonOut);
}

process.exit(failures === 0 ? 0 : 1);
