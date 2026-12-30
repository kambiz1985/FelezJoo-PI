#!/usr/bin/env python3
"""Build final5/FINAL5_COMPARE_FA.pdf from the measured comparison data.

Data source: agent2/sim/cmp_search.js and agent2/fw/cmp_boot.js (avr8js),
agent2/sim/probe_seg.js (block timings), all run against
firmware/x3clone/x3_reference/x3_335_firmware_full.hex.
"""
import os
import subprocess
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, '..', 'FINAL5_COMPARE_FA.pdf')

ORACLE_SHA = 'f22364bcb6f7f451d64d36317189b986741b2fde609277f09da679d5beaccffc'
EEPROM_SHA = 'e3e10185e502ed1d2b0768d1a17a537f7c648de09bc5b35de2160e1b89a2df90'
HEX_SHA = '1c24330e77d4a08a18a6e91147e12c4ebbcd37c7a43a0d7bf59a0995501e8c44'

CASES = [
    ('200 / 160', '20 / 44 / 15', 7, '69621', '69313', '-308'),
    ('200 / 100', '20 / 44 / 15', 7, '69621', '69313', '-308'),
    ('500 / 160', '20 / 44 / 15', 7, '29096', '28788', '-308'),
    ('100 / 160', '20 / 44 / 15', 7, '139621', '139313', '-308'),
    ('200 / 160', '30 / 30 / 5', 7, '69604', '69307', '-297'),
    ('200 / 160', '40 / 20 / 20', 7, '69591', '69304', '-287'),
    ('100 / 100', '25 / 50 / 15', 7, '139626', '139315', '-311'),
]

BLOCKS = [
    ('حلقه جمع پنجره (0x2AEA)', 57.2, 20.8),
    ('تشخیص + بدون هدف + صدا + نوار + idle', 1421.1, 1561.7),
    ('به‌روزرسانی بیس‌لاین (0x3DE2)', 72.5, 42.2),
    ('مرجع + سنس + فاصله‌گذاری (0x3F38/0x4170)', 1789.6, 1527.4),
    ('باتری (0x44C4)', 619.1, 524.3),
    ('شمارنده زمان کار (0x4686)', 39.0, 0.0),
]

CONSTANTS = [
    ('0x0FC0..0x1032', 'پنجره: <code>0x062C=trunc(0.625·Delay+0.5)</code>، '
     '<code>0x062D=0x062C+trunc(0.625·Integ.W+0.5)</code>', 'fj_search_init()'),
    ('0x004D', 'جدول آستانه بر حسب Sensitivity (r17)', 'fj_search.c'),
    ('0x0F4C', '<code>0x061D = freq·(10−Tone)/70</code> برای Tone 6..10', 'fj_search_init()'),
    ('0x2AEA..0x2B54', 'جمع پنجره و میانگین دو فریم', 'fj_search()'),
    ('0x2CBC..0x2D42', 'پرچم تشخیص <code>0x062B</code> و شرط ثبت سیگنال', 'fj_search()'),
    ('0x3464..0x3562', 'مسیر بدون هدف: صفر کردن سه پنجره مرجع', 'no_target()'),
    ('0x3A16..0x3BB4', 'خط idle: سه آستانه، شمارنده‌ها، دو delay', 'idle_line()'),
    ('0x3DE2..0x3F30', 'به‌روزرسانی بیس‌لاین و حلقه ۱۰×Integ.W', 'baseline_update()'),
    ('0x43C0..0x442E', 'فاصله‌گذاری فریم <code>delay(period−0x0CFE−31·mode+6)</code>', 'fj_search()'),
    ('0x44C4..0x4686', 'باتری از <b>Y+0x16C</b> (نه Y−0x16C) و LCD ستون ۱۲', 'fj_search()'),
    ('0x4716 / 0x4760', 'آهنگ LCD: ۸۲ µs بر کاراکتر', 'fj_lcd_hw.c'),
]


def bar(orig, new):
    m = max(orig, new) or 1
    w1 = 220.0 * orig / m
    w2 = 220.0 * new / m
    return (f'<span class="b o" style="width:{w1:.1f}px"></span>'
            f'<span class="b n" style="width:{w2:.1f}px"></span>')


def main():
    rows_cases = ''.join(
        f'<tr><td class="num">{c}</td><td class="num">{p}</td><td class="num">{n}</td>'
        f'<td class="ok">0</td><td class="ok">0</td><td class="ok">0</td>'
        f'<td class="num">{o}</td><td class="num">{w}</td><td class="num">{d}</td></tr>'
        for c, p, n, o, w, d in CASES)

    tot_o = sum(b[1] for b in BLOCKS)
    tot_n = sum(b[2] for b in BLOCKS)
    rows_blocks = ''.join(
        f'<tr><td>{name}</td><td class="num">{o:.1f}</td><td class="num">{n:.1f}</td>'
        f'<td class="num">{n - o:+.1f}</td><td class="chart">{bar(o, n)}</td></tr>'
        for name, o, n in BLOCKS)
    rows_blocks += (f'<tr class="tot"><td>مجموع پردازش</td><td class="num">{tot_o:.1f}</td>'
                    f'<td class="num">{tot_n:.1f}</td><td class="num">{tot_n - tot_o:+.1f}</td><td></td></tr>')

    rows_const = ''.join(
        f'<tr><td class="num">{a}</td><td>{b}</td><td class="num">{c}</td></tr>'
        for a, b, c in CONSTANTS)

    html = f"""<!DOCTYPE html>
<html lang="fa" dir="rtl"><head><meta charset="utf-8">
<style>
  @page {{ size: A4; margin: 14mm 12mm; }}
  body {{ font-family: "DejaVu Sans", sans-serif; font-size: 9.6pt; color: #16202b; line-height: 1.55; }}
  h1 {{ font-size: 19pt; margin: 0 0 2mm; color: #0b3a63; }}
  h2 {{ font-size: 12.5pt; margin: 7mm 0 2mm; color: #0b3a63;
        border-bottom: 1.4px solid #0b3a63; padding-bottom: 1mm; }}
  .sub {{ font-size: 10pt; color: #4a5a6a; margin-bottom: 5mm; }}
  table {{ width: 100%; border-collapse: collapse; margin: 2mm 0 3mm; }}
  th {{ background: #0b3a63; color: #fff; font-weight: normal; padding: 1.4mm 1.6mm; font-size: 9pt; }}
  td {{ border-bottom: 1px solid #d5dde5; padding: 1.3mm 1.6mm; vertical-align: middle; }}
  tr.tot td {{ font-weight: bold; background: #eef3f8; }}
  .num {{ font-family: "DejaVu Sans Mono", monospace; direction: ltr; text-align: left; font-size: 8.8pt; }}
  .ok {{ text-align: center; color: #14683c; font-weight: bold; }}
  code {{ font-family: "DejaVu Sans Mono", monospace; direction: ltr; font-size: 8.6pt;
          background: #f1f4f7; padding: 0 1px; }}
  .id {{ width: 100%; font-size: 8.6pt; }}
  .id td {{ border: none; padding: 0.7mm 1.5mm 0.7mm 0; }}
  .id td:first-child {{ color: #4a5a6a; width: 34mm; }}
  .id td.num {{ text-align: right; }}
  h2 {{ break-after: avoid; }}
  tr {{ break-inside: avoid; }}
  .box {{ break-inside: avoid; }}
  .box {{ border: 1px solid #c9d4de; border-right: 4px solid #0b3a63; background: #f7f9fb;
          padding: 2.5mm 3mm; margin: 3mm 0; }}
  .warn {{ border-right-color: #a3421a; background: #fdf6f2; }}
  .chart {{ width: 240px; }}
  .b {{ display: inline-block; height: 7px; border-radius: 2px; vertical-align: middle; margin-left: 2px; }}
  .b.o {{ background: #7b8ea3; }}
  .b.n {{ background: #0b3a63; }}
  ul {{ margin: 1mm 0 2mm; padding-right: 5mm; }}
  li {{ margin-bottom: 0.8mm; }}
  .pre {{ font-family: "DejaVu Sans Mono", monospace; direction: ltr; text-align: left; font-size: 8.4pt;
          background: #f1f4f7; border: 1px solid #d5dde5; padding: 2mm 3mm; white-space: pre; }}
  .pb {{ page-break-before: always; }}
</style></head><body>

<h1>final5 — بازنویسی خوانا از FelezJoo PI x3 3.35 FULL</h1>
<div class="sub">گزارش مقایسه با فریمور اورجینال — ۲۰۲۶-۱۲-۳۰ — ATmega328P @ 20 MHz، avr-gcc، بدون Arduino</div>

<table class="id">
  <tr><td>مرجع (oracle)</td><td class="num">x3_335_firmware_full.hex &nbsp; sha256 {ORACLE_SHA[:32]}…</td></tr>
  <tr><td>EEPROM مرجع</td><td class="num">x3_335_eeprom_full.hex &nbsp; sha256 {EEPROM_SHA[:32]}…</td></tr>
  <tr><td>هگز نهایی</td><td class="num">final5/fw.hex &nbsp; sha256 {HEX_SHA[:32]}…</td></tr>
  <tr><td>حجم</td><td class="num">text 8082 / data 202 / bss 595 bytes</td></tr>
  <tr><td>ابزار تست</td><td class="num">avr8js (firmware/x3clone/sim/felezsim.js) + agent2/sim/cmp_search.js</td></tr>
  <tr><td>بازسازی</td><td class="num">final5/src/build.sh -&gt; همان sha256 (تأیید شد)</td></tr>
</table>
<p style="margin-top:-1mm;color:#4a5a6a">یعنی حدود ۸ کیلوبایت از ۳۲ کیلوبایت فلش ATmega328P.</p>

<div class="box warn">
<b>محدوده این نسخه.</b> این هگز شامل راه‌اندازی، اسپلش، بالانس و حلقه اصلی جستجو
(تا قدم ۹.۳a) است. مسیر هدف/صدا/نوار (0x2D8A)، مرجع (0x3F38)، کلیدها و منو
(0x4450)، شمارنده و EEPROM (0x4686) هنوز پیاده نشده‌اند؛ پس این هگز
<b>جایگزین کامل فریمور اورجینال نیست</b>. هر عدد این گزارش از اجرای شبیه‌ساز
روی همان دو فایل هگز گرفته شده و روی برد واقعی آزمایش نشده است.
</div>

<h2>۱) روش مقایسه</h2>
<ul>
  <li>هر دو فریمور با یک EEPROM (نسخه FULL) و یک محرک یکسان اجرا می‌شوند:
      <code>fbSatUs 10، fbAmp 400، fbDecay 10، batVolts 16.5</code>.</li>
  <li>در هر فریم مقایسه می‌شود: زمان هر گذار <code>TXon/TXoff/ADC</code> نسبت به
      اولین <code>TXon</code> (قطار ۱۴ پالس)، مقادیر RAM
      (<code>sum، avg، thr، idx، ring، window، iron، battery</code>) و متن هر دو
      ردیف LCD.</li>
  <li>تحمل ۰.۲۶ µs فقط برای پیش‌آمد پالس اول اعمال می‌شود، چون فاز prescaler ADC
      آزاد است و <b>خود اورجینال</b> بین ‎−392.55‎ و ‎−392.80 µs جابه‌جا می‌شود.</li>
  <li>شمارش فریم از اولین فریمی که آستانه غیرصفر می‌شود؛ در هر دو
      <b>۵ فریم</b> اول با آستانه صفر (صفحه <code>Balancing</code>) طی می‌شود.</li>
</ul>

<h2>۲) نتیجه مقایسه حلقه جستجو</h2>
<table>
  <tr><th>Freq / Pulse</th><th>Delay/Integ/Sens</th><th>فریم</th>
      <th>اختلاف قطار پالس</th><th>اختلاف state</th><th>اختلاف LCD</th>
      <th>دوره اصل (µs)</th><th>دوره جدید (µs)</th><th>اختلاف</th></tr>
  {rows_cases}
</table>
<p>در همه هفت حالت: <b>صفر اختلاف</b> در قطار پالس، مقادیر RAM و متن LCD.
نمونه (۲۰۰/۱۶۰): <code>sum=avg=thr=13072</code>، <code>idx 5..11</code>،
پنجره <code>[13,41)</code>، <code>iron=0</code>، LCD
<code>"S15 D20F200 P160"</code> و <code>"Balancing   16.8"</code> سپس
<code>"_           16.8"</code>.</p>

<h2>۳) بوت و بالانس (cmp_boot)</h2>
<table>
  <tr><th>آزمون</th><th>نتیجه</th></tr>
  <tr><td>پالس‌های بالانس (freq 200، pulse 160، fb 10/10/400)</td>
      <td class="ok">۱۴ از ۱۴ یکسان</td></tr>
  <tr><td>صفحه‌های بوت/اسپلش</td><td class="ok">۸ از ۸ متن یکسان، حداکثر اختلاف زمان ۲۰ ms</td></tr>
</table>

<h2>۴) دوره فریم</h2>
<p>اختلاف ثابت و کوچک است (‎−۰.۲٪ تا ‎−۰.۴٪) و منبع آن دقیقاً مشخص است.
تفکیک بلوک‌های پردازش در حالت ۲۰۰/۱۶۰ (میکروثانیه، از اندازه‌گیری روی شبیه‌ساز):</p>
<table>
  <tr><th>بخش</th><th>اصل</th><th>جدید</th><th>اختلاف</th><th>نمودار (خاکستری=اصل، آبی=جدید)</th></tr>
  {rows_blocks}
</table>
<p>اختلاف ‎−۲۶۲ µs در ردیف «مرجع + سنس» تقریباً تماماً بلوک مرجع
(<code>0x3F38..0x4170</code>، ۲۶۰.۳ µs) است که هنوز پیاده نشده؛ خود فاصله‌گذاری
فریم مطابق است (۱۵۲۹.۰ در برابر ۱۵۲۷.۴). ردیف شمارنده هم در قدم ۹.۴ اضافه
می‌شود. پس با تکمیل این دو بلوک، دوره فریم باید به صفر اختلاف برسد.</p>

<h2>۵) ثابت‌های کشف‌شده از هگز مرجع</h2>
<table>
  <tr><th>آدرس فلش</th><th>معنی</th><th>محل پیاده‌سازی</th></tr>
  {rows_const}
</table>

<h2>۶) تفاوت‌های شناخته‌شده و آزمون‌نشده</h2>
<ul>
  <li><b>پیاده‌نشده:</b> مرجع/ID/FE (0x3F38)، سیگنال و صدا (0x2D8A، 0x3564)،
      نوار (0x37C0)، کلیدها و منو (0x4450)، شمارنده و EEPROM (0x4686).</li>
  <li><b>ویژگی حذف‌شده به درخواست کارفرما:</b> رمز عبور — ردیف منو
      <code>OFF</code> نمایش داده می‌شود و هیچ عملکردی ندارد.</li>
  <li><b>آزمون‌نشده:</b> هدف نزدیک (iron&gt;0)، کم‌باتری (dv&lt;145)،
      حالت‌های view، منو، ذخیره EEPROM، و آزمون روی برد و کویل واقعی.</li>
  <li><b>UNVERIFIED:</b> <code>fj_id.h</code> یک فرض دارد (<code>b == 0</code>)؛
      ID اصلی از نسبت شناور می‌آید و باید در قدم ۹.۳b بررسی شود.</li>
</ul>

<h2>۷) بازتولید</h2>
<div class="pre">cd final5/src &amp;&amp; ./build.sh            # avr-gcc -Os -&gt; fw.hex + fw.sym
cd agent2/sim &amp;&amp; node cmp_search.js 200 160 6
cd agent2/sim &amp;&amp; node cmp_search.js 200 160 6 30 30 5   # Delay/Integ/Sens
cd agent2/fw  &amp;&amp; node cmp_boot.js</div>

<h2>۸) محتویات پوشه final5</h2>
<table>
  <tr><th>مسیر</th><th>محتوا</th></tr>
  <tr><td class="num">fw.hex</td><td>هگز نهایی همین گزارش (sha256 بالا)</td></tr>
  <tr><td class="num">FINAL5_COMPARE_FA.pdf</td><td>همین سند</td></tr>
  <tr><td class="num">README_FA.md</td><td>فهرست و توضیح پوشه</td></tr>
  <tr><td class="num">reports/</td><td>همه گزارش‌های قدم‌ها: ITEM1..ITEM8، ITEM9، ITEM9_3A،
      TODO_FA، SIM_REPORT_FA، README_FA (claud)</td></tr>
  <tr><td class="num">src/</td><td>سورس قابل کامپایل: fj_main، fj_boot، fj_hw، fj_lcd_hw،
      fj_search + build.sh (بازسازی بیت‌به‌بیت همان fw.hex)</td></tr>
  <tr><td class="num">c/</td><td>هدرهای کتابخانه‌ای fj_acq، fj_base، fj_echo، fj_fe، fj_inputs،
      fj_audio، fj_screens، fj_lcd، fj_keys، fj_balance، fj_menu، fj_power، fj_id</td></tr>
  <tr><td class="num">tools/make_compare_pdf.py</td><td>سازنده همین PDF از داده‌های اندازه‌گیری</td></tr>
</table>

</body></html>"""

    with tempfile.TemporaryDirectory() as td:
        html_path = os.path.join(td, 'r.html')
        with open(html_path, 'w', encoding='utf-8') as f:
            f.write(html)
        subprocess.run(['chromium', '--headless', '--disable-gpu', '--no-sandbox',
                        '--no-pdf-header-footer', f'--print-to-pdf={OUT}', html_path],
                       check=True, capture_output=True)
    print('wrote', os.path.abspath(OUT), os.path.getsize(OUT), 'bytes')


if __name__ == '__main__':
    main()
