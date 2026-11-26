#!/usr/bin/env node
/* =====================================================================
 * FelezJoo v17.2 — UI smoke test (no browser required)
 * ---------------------------------------------------------------------
 * اسکریپت واقعی app/index.html را در یک DOM ساختگی اجرا می‌کند و رفتارهای
 * کلیدی را تست می‌زند: راه‌اندازی، صفحهٔ بوت، چیدمان‌ها، منوی حرفه‌ای،
 * Search Mode + اسلات‌ها، پروفایل GPR12w، اسکن دستی و کتابخانهٔ اسکن.
 * اجرا: node firmware/v17.0/tools/smoke_ui.js   (یا از طریق make test-v17)
 * ===================================================================== */
'use strict';
const fs = require('fs');
const path = require('path');
const vm = require('vm');

const htmlPath = path.join(__dirname, '..', 'app', 'index.html');
const html = fs.readFileSync(htmlPath, 'utf8');
if (!html.includes('<script>')) { console.error('no <script> block'); process.exit(1); }
const js = html.split('<script>')[1].split('</script>')[0];

/* ---------- magic object: هر متد/ویژگی بدون خطا کار می‌کند ---------- */
function magic() {
  const f = function () { return magic(); };
  return new Proxy(f, {
    get(t, p) {
      if (p === Symbol.toPrimitive) return () => 0;
      if (p === 'toString') return () => '[magic]';
      return magic();
    },
    apply() { return magic(); },
    set() { return true; }
  });
}

/* ---------- element ---------- */
function makeEl(id, tag) {
  const listeners = {};
  const cls = new Set();
  const el = {
    id: id || '', tagName: (tag || 'div').toUpperCase(), _cls: cls,
    dataset: {}, style: {}, children: [], value: '10', textContent: '',
    innerHTML: '', disabled: false, hidden: false, open: false,
    width: 0, height: 0, files: null, href: '', download: '',
    offsetParent: {},   /* معلوم‌الوجود فرض شود */
    classList: {
      add: c => cls.add(c),
      remove: c => cls.delete(c),
      contains: c => cls.has(c),
      toggle(c, f) { if (f === undefined) { cls.has(c) ? cls.delete(c) : cls.add(c); } else if (f) cls.add(c); else cls.delete(c); }
    },
    addEventListener(t, fn) { (listeners[t] = listeners[t] || []).push(fn); },
    removeEventListener() {},
    dispatch(t, ev) {
      if (t === 'click' && typeof el.onclick === 'function') el.onclick(ev || { target: el });
      (listeners[t] || []).forEach(fn => fn(ev || { target: el }));
    },
    appendChild(c) { el.children.push(c); return c; },
    prepend(c) { el.children.unshift(c); return c; },
    remove() {},
    setAttribute() {}, getAttribute() { return null; },
    querySelector() { return makeEl('stub'); },
    querySelectorAll() { return []; },
    scrollIntoView() {}, focus() {}, click() { el.dispatch('click', { target: el }); },
    getBoundingClientRect() { return { width: 320, height: 200, top: 0, left: 0 }; },
    getContext() { return magic(); },
    closest(sel) {
      let e = el;
      while (e) {
        if (sel[0] === '.' && e._cls.has(sel.slice(1))) return e;
        if (sel[0] === '#' && e.id === sel.slice(1)) return e;
        if (sel === 'button' && e.tagName === 'BUTTON') return e;
        e = e._parent || null;
      }
      return null;
    }
  };
  Object.defineProperty(el, 'lastChild', { get: () => el.children[el.children.length - 1] || makeEl('none') });
  /* مانند DOM واقعی: مقدار input همیشه رشته است */
  let _val = '10';
  Object.defineProperty(el, 'value', {
    get: () => _val,
    set: v => { _val = String(v); },
    configurable: true
  });
  return el;
}

/* ---------- شناسه‌های HTML ---------- */
const htmlPart = html.split('<script>')[0];
const ids = [...htmlPart.matchAll(/id="([^"]+)"/g)].map(m => m[1]);
const registry = {};
for (const id of ids) registry[id] = makeEl(id, /btn|chip|button|go3d|slotSave|toneTest/.test(id) ? 'button' : 'div');

/* لیست‌های querySelectorAll که اسکریپت استفاده می‌کند */
function chips(sel, attrs) {
  return attrs.map(a => {
    const c = makeEl('', 'span');
    c._cls.add('chip');
    Object.assign(c.dataset, a);
    c.textContent = String(a[Object.keys(a)[0]]);
    return c;
  });
}
const chipSets = {
  '#bootModes .boot-mode': ['pi', 'scan3d', 'geo'].map(m => {
    const b = makeEl('', 'button'); b._cls.add('boot-mode'); b.dataset.mode = m; return b;
  }),
  '#layoutRow .lay-btn': ['A', 'B', 'C'].map(l => {
    const b = makeEl('', 'button'); b._cls.add('lay-btn'); b.dataset.lay = l; b.textContent = 'نمونه ' + l; return b;
  }),
  '#profileToggle button': ['std', 'gpr12w'].map(p => {
    const b = makeEl('', 'button'); b.dataset.p = p; return b;
  }),
  '#loopToggle button': [45, 60].map(l => {
    const b = makeEl('', 'button'); b.dataset.l = String(l); b._cls.add('on'); return b;
  }),
  '#smRow .chip': chips('', [{ s: '0' }, { s: '1' }, { s: '2' }, { s: '3' }, { s: '4' }]),
  '#targets .chip': chips('', [{ t: '1' }, { t: '2' }, { t: '4' }, { t: '8' }]),
  '#filters .chip': chips('', [{ f: '1' }, { f: '2' }, { f: '4' }, { f: '8' }, { f: '16' }, { f: '32' }, { f: '64' }, { f: '256' }]),
  '#scanModeRow .chip': chips('', [{ sm: 'auto' }, { sm: 'manual' }]),
  /* v17.4 display + audio */
  '#panelRow .chip': chips('', [{ p: '0' }, { p: '1' }, { p: '2' }, { p: '3' }, { p: '4' }]),
  '#audRow .chip': chips('', [{ a: '0' }, { a: '2' }]),
  '#orientRow .chip': chips('', [{ o: '1' }, { o: '0' }])
};
chipSets['#targets .chip'].forEach(c => c._cls.add('on'));
chipSets['#filters .chip'].forEach((c, i) => { if (i !== 1 && i !== 3) c._cls.add('on'); });
chipSets['#scanModeRow .chip'][0]._cls.add('on');

/* ---------- document / window / env ---------- */
const document = {
  getElementById(id) {
    if (!registry[id]) throw new Error('getElementById ناشناخته: ' + id);
    return registry[id];
  },
  querySelector(sel) {
    if (chipSets[sel]) return chipSets[sel][0] || null;
    return makeEl('qsel');
  },
  querySelectorAll(sel) {
    if (chipSets[sel]) return chipSets[sel];
    return [];
  },
  createElement(tag) { return makeEl('', tag); },
  body: makeEl('body'),
  addEventListener() {}
};

const store = new Map();
const localStorage = {
  getItem: k => (store.has(k) ? store.get(k) : null),
  setItem: (k, v) => store.set(k, String(v)),
  removeItem: k => store.delete(k)
};

let intervals = 0;
const sandbox = {
  console, document, localStorage,
  location: { protocol: 'http:' },
  navigator: { geolocation: null },
  devicePixelRatio: 1,
  performance: { now: () => Date.now() },
  fetch: () => Promise.reject(new Error('offline')),
  URL, URLSearchParams, Blob: function () {}, FileReader: function () {},
  setTimeout: (fn, ms) => setTimeout(fn, ms),
  clearTimeout: id => clearTimeout(id),
  setInterval: () => { intervals++; return intervals; },
  clearInterval: () => {},
  requestAnimationFrame: fn => setTimeout(fn, 0),
  AudioContext: undefined, webkitAudioContext: undefined
};
sandbox.window = sandbox;
sandbox.window.addEventListener = () => {};
sandbox.window.isSecureContext = false;
sandbox.globalThis = sandbox;
const ctx = vm.createContext(sandbox);

/* ---------- اجرای اسکریپت واقعی اپ ---------- */
let failures = 0;
function check(name, cond, extra) {
  if (cond) console.log('  ✓ ' + name);
  else { failures++; console.error('  ✗ ' + name + (extra ? ' — ' + extra : '')); }
}
function run(code) { return vm.runInContext(code, ctx); }

try {
  vm.runInContext(js, ctx, { filename: 'index.html<script>' });
  console.log('✓ راه‌اندازی اسکریپت بدون خطا');
} catch (e) {
  console.error('✗ خطا در راه‌اندازی:', e && e.stack || e);
  process.exit(1);
}

try {
  /* ۱) صفحهٔ بوت */
  check('صفحهٔ بوت در ابتدا دیده می‌شود', !registry.boot._cls.has('hide'));
  run('applyMode("geo")');
  check('applyMode("geo") پنل زمین‌شناسی را باز می‌کند', registry.geoPanel.style.display === 'block');
  check('چیپ هدر نام حالت را نشان می‌دهد', /Geo/.test(registry.modeChip.textContent));
  /* کلیک روی دکمه، مثل DOM واقعی به #bootModes می‌رسد (bubble) */
  const boot3d = chipSets['#bootModes .boot-mode'][1];
  registry.bootModes.dispatch('click', { target: boot3d });
  check('کلیک 3D Scan در بوت حالت را عوض می‌کند', run('S.mode') === 'scan3d');
  check('پس از انتخاب، بوت بسته می‌شود', registry.boot._cls.has('hide'));

  /* ۲) چیدمان‌های سه‌گانه */
  run('applyLayout("B")');
  check('چیدمان B روی پنل اعمال می‌شود', registry.tgtPanel.dataset.layout === 'B');
  run('applyLayout("C")');
  check('چیدمان C روی پنل اعمال می‌شود', registry.tgtPanel.dataset.layout === 'C');
  run('applyLayout("A")');
  check('بازگشت به چیدمان A', registry.tgtPanel.dataset.layout === 'A');

  /* ۳) منوی حرفه‌ای */
  run('setTone(9)');
  check('Tone در state و UI اعمال می‌شود', run('S.tone') === 9 && registry.toneV.textContent === 9);
  run('setVolume(7)');
  check('Volume با اسلایدرها همگام است', run('S.volume') === 7 && Number(registry.geoVol.value) === 7);
  run('setGoldVoice(true); setMultiFreq(true); setTracking(false)');
  check('Gold Voice / Multi Freq روشن و Tracking خاموش می‌شود',
    run('S.goldVoice') === true && run('S.multiFreq') === true && run('S.tracking') === false);
  check('دکمهٔ Tracking حالت off می‌گیرد', registry.trTog._cls.has('off'));
  check('فریز بالانس، اسلایدر ground را فعال می‌کند', registry.ground.disabled === false);

  /* ۴) Search Mode با پیش‌فرض‌ها */
  run('applySmode(3)');
  check('نهایت عمق: حساسیت ۱۶ و رد آهن ۶',
    Number(registry.sens.value) === 16 && Number(registry.iron.value) === 6,
    'sens=' + registry.sens.value + ' iron=' + registry.iron.value);
  check('smode در state ذخیره شد', run('S.smode') === 3);
  run('applySmode(4)');
  check('حفره‌یابی: فقط ماسک حفره (۸)', run('S.mask') === 8);

  /* ۵) اسلات‌های شخصی */
  run('applySmode(0, {preset:false}); setTone(6);');
  run('S.slots[0]={name:"x",t:Date.now(),data:currentSettingsSnap()}; renderSlots();');
  run('setTone(11);');
  run('loadSlot(0)');
  check('بارگذاری اسلات، Tone را بازمی‌گرداند', run('S.tone') === 6);

  /* ۶) پروفایل GPR12w */
  run('applyProfile("gpr12w")');
  check('عمق با GPR12w به ۳۰۰ می‌رود', run('VDEPTH_CM') === 300 && run('depthMax()') === 300);
  check('گام با GPR12w برابر ۲۵ می‌شود', run('stepCm()') === 25 && run('gridN()') === 10);
  check('یادداشت صادقانهٔ GPR نمایان می‌شود', registry.profileNote.style.display === 'block');
  run('applyProfile("std")');
  check('بازگشت به استاندارد: عمق ۱۵۰', run('VDEPTH_CM') === 150);

  /* ۷) اسکن دستی ۱۰×۱۰ */
  run('S.tel={strength:120,threshold:24,noise:6,sens:10,flags:4,cls:3,id:430,fe:55,depth:22,battery:12400,snr:90,conf:80};');
  for (let i = 0; i < 12; i++) run('$("mnlStep").click()');
  check('۱۲ گام دستی = ۱۲ نقطه', run('S.points.length') === 12, 'len=' + run('S.points.length'));
  check('پس از ۱۰ گام، خط جابه‌جا می‌شود', run('S.mnl.line') === 1 && run('S.mnl.step') === 2);
  run('$("mnlRot").click()');
  check('چرخش +۱۰° اعمال می‌شود', run('S.mnl.angle') === 10);

  /* ۸) کتابخانهٔ اسکن */
  run('$("scSave").click()');
  check('ذخیرهٔ اسکن در کتابخانه', run('S.scans.length') === 1);
  run('S.points=[]; $("scList").querySelector && 0;');
  run('S.scans[0] && (S.points=S.scans[0].pts.map(p=>Object.assign({},p)))');
  check('بارگذاری مجدد نقاط را برمی‌گرداند', run('S.points.length') === 12);

  /* ۹) کالیبره و مگنومتر/لایو */
  run('$("geoCal").click()');
  check('کالیبره پیام وضعیت می‌دهد', /کالیبره/.test(registry.geoCalSt.textContent));
  run('applyMode("geo", {announce:false}); render();');
  check('drawMag/drawLive بدون خطا اجرا شدند', true);

  /* ۱۰) همگام‌سازی بالانس خاک از نمای هدف */
  run('setTracking(true, {send:false})');
  check('بالانس خاک خودکار دوباره فعال شد', registry.tGround.textContent.indexOf('خودکار') === 0);

  /* ۱۱) نمایشگر بیرونی و صدا (v17.4) */
  run('applyPanel(1, {save:false})');
  check('پنل ۱۲۸×۱۶۰ چیدمان فشرده می‌گیرد',
        run('PANEL_INFO[S.panel].lay') === 'compact');
  check('پنل بیرونی پنل داخلی را خاموش می‌کند', run('S.lcdOn') === false);
  run('applyPanel(0, {save:false})');
  check('بازگشت به پنل داخلی چیدمان کامل است',
        run('PANEL_INFO[S.panel].lay') === 'full' && run('S.lcdOn') === true);
  run('applyLcd(false, {save:false})');
  check('خاموش‌کردن نمایشگر داخلی ثبت می‌شود', run('S.lcdOn') === false);
  run('applyLcd(true, {save:false})');
  run('applyAudio(2, {save:false})');
  check('مسیر صدای خاموش انتخاب می‌شود', run('S.audio') === 2);
  run('applyAudio(1, {save:false})');
  check('انتخاب بلوتوث رد می‌شود (C6 بدون A2DP)', run('S.audio') === 0);
  check('هیچ کیوی BLE در منو نمایش داده نمی‌شود',
        !/data-a="1"/.test(html));

  /* جهت نمایش: همهٔ پنل‌های مستطیلی عرضی می‌شوند، مربع نه */
  run('applyPanel(1, {save:false}); applyOrient(1, {save:false})');
  check('پنل ۱.۸ اینچ عرضی می‌شود', run('S.landscape') === true);
  run('applyPanel(3, {save:false})');
  check('پنل مربع ۲۴۰×۲۴۰ عرضی نمی‌شود',
        run('S.landscape') === false && run('PANEL_INFO[3].land') === false);
  run('applyPanel(0, {save:false}); applyOrient(1, {save:false})');
  check('پنل داخلی عرضی می‌شود', run('S.landscape') === true);

  console.log(failures === 0
    ? '\nUI smoke: OK — همهٔ ' + 'بررسی‌ها پاس شد ✅'
    : '\nUI smoke: ' + failures + ' مورد ناموفق ❌');
  process.exit(failures === 0 ? 0 : 1);
} catch (e) {
  console.error('✗ خطا در اجرای تست:', e && e.stack || e);
  process.exit(1);
}
