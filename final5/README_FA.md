# final5 — فریمور بازنویسی‌شده FelezJoo PI x3 3.35 FULL

این پوشه، خروجی قدم **۹.۳a** پروژه بازنویسی است: سورس خوانا با avr-gcc (بدون
Arduino) برای ATmega328P @ 20 MHz، هگز ساخته‌شده از همان سورس، همه گزارش‌ها و
یک PDF مقایسه با فریمور اورجینال.

## شناسنامه

| مورد | مقدار |
|---|---|
| هگز نهایی | `fw.hex` — sha256 `7c7e5a621730d6c58d95c4f799280ed5b2b91b205e0cf6fad4f016b20cb51bd5` |
| مرجع (oracle) | `firmware/x3clone/x3_reference/x3_335_firmware_full.hex` — sha256 `f22364bcb6f7f451d64d36317189b986741b2fde609277f09da679d5beaccffc` |
| EEPROM مرجع | `x3_335_eeprom_full.hex` — sha256 `e3e10185e502ed1d2b0768d1a17a537f7c648de09bc5b35de2160e1b89a2df90` |
| حجم کد | text 10178 / data 202 / bss 912 بایت |
| بازسازی | `src/build.sh` همان `fw.hex` را بیت‌به‌بیت تولید می‌کند (sha256 یکسان) |

## محتوا

```
final5/
  fw.hex                     هگز نهایی
  FINAL5_COMPARE_FA.pdf      گزارش مقایسه با اورجینال (۳ صفحه، فارسی)
  README_FA.md               همین فایل
  reports/                   همه گزارش‌های قدم‌ها (ITEM1..ITEM8, ITEM9, ITEM9_3A,
                             TODO_FA, SIM_REPORT_FA, README_FA)
  src/                       fj_main.c fj_boot.c fj_hw.c fj_lcd_hw.c fj_search.c
                             + هدرها + build.sh
  c/                         هدرهای کتابخانه‌ای (fj_acq, fj_base, fj_echo, fj_fe,
                             fj_inputs, fj_audio, fj_screens, fj_lcd, fj_keys,
                             fj_balance, fj_menu, fj_power, fj_id)
  tools/make_compare_pdf.py  سازنده PDF از داده‌های اندازه‌گیری
```

## این هگز چه کار می‌کند و چه کار نمی‌کند

کار می‌کند (و در شبیه‌ساز avr8js با اورجینال مقایسه شده):

- راه‌اندازی، مقداردهی اولیه، اسپلش، بالانس (۱۴ پالس، یکسان با اصل).
- حلقه اصلی جستجو: فریم ۱۴ پالس، جمع پنجره، میانگین دو فریم، پرچم تشخیص،
  مسیر بدون هدف، خط idle، به‌روزرسانی بیس‌لاین، فاصله‌گذاری فریم، باتری.
- صفحه‌های `Balancing` و `_` با همان متن و همان ردیف.

هنوز پیاده نشده (به همین دلیل این هگز **جایگزین کامل اورجینال نیست**):

- مسیر هدف/صدا/نوار (0x2D8A، 0x3564، 0x37C0)، مرجع/ID/FE (0x3F38)،
  کلیدها و منو (0x4450)، شمارنده زمان کار و ذخیره EEPROM (0x4686).
- رمز عبور: به درخواست کارفرما حذف شده؛ ردیف منو `OFF` است و کاری نمی‌کند.

## آزمون

در شبیه‌ساز (avr8js)، هفت ترکیب فرکانس/عرض پالس/Delay/Integ.W/Sensitivity با
EEPROM یکسان: **صفر اختلاف** در قطار پالس (TX/ADC)، مقادیر RAM و متن LCD.
تنها اختلاف، دوره فریم ‎−۳۰۰ µs (۰.۲–۰.۴٪) است که از دو بلوک پیاده‌نشده
(مرجع ۲۶۰ µs و شمارنده ۳۹ µs) می‌آید. جزئیات در `FINAL5_COMPARE_FA.pdf`.

بازتولید (نیازمند مخزن کامل، چون اورجینال در `firmware/x3clone/x3_reference/` است):

```
cd final5/src && ./build.sh
cd agent2/sim && node cmp_search.js 200 160 6
cd agent2/fw  && node cmp_boot.js
```

## هشدار

هیچ‌کدام از این نتایج روی برد و کویل واقعی آزمایش نشده است. همه اعداد از
شبیه‌ساز و دیس‌اسمبل هگز مرجع می‌آیند.
