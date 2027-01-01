# final6 — تحویل قدم بعدی فریم‌ور C فِlezجو PI x3 (۳٫۳۵ FULL)

پوشه به نام `final6` ساخته شد (بدون فاصله، چون در مسیرها و اسکریپت‌ها فاصله
مشکل‌ساز است). هیچ فایل موجودی تغییر نکرد؛ همه چیز نو و در همین پوشه است
(`git status`: تنها `final6/`).

## ۱) چه چیزی در این قدم انجام شد

| کار | نتیجه |
|---|---|
| ساخت زنجیرهٔ کامل ساخت در این محیط (بدون avr-gcc) | ✅ `final6/tools/build_wasm.mjs` → هگز واقعی ATmega328P |
| تصویر نهایی | `hex/x3_335_clone_final.hex` — ۱۴۲۳۴ بایت، RAM ۱۳۱۵/۲۰۴۸ |
| اجرای دوبارهٔ همهٔ آزمون‌های شبیه‌سازی روی همین تصویر | ✅ بوت/بالانس ۱۴/۱۴، جستجو ۰ اختلاف پالس/state/LCD، منو ۰ اختلاف |
| **رفع یک باگ واقعی ۹.۴** | پنجرهٔ `0x062C/0x062D` نباید در منو حساب شود (فقط در بالانس) |
| رمزگشایی شمارندهٔ زمان کارکرد `0x4686..0x470A` | ✅ رمزگشایی شد، ❌ پیاده نشد (تناقض آدرس EEPROM) |
| سند انتقال به MCU جدید (آیتم ۱۰) | ✅ `reports/ITEM10_PORTING_FA.md` |

## ۲) اعدادی که پاس شدند (avr8js، همان ورودی به اوراکل و کلون)

| آزمون | نتیجه |
|---|---|
| بوت + بالانس (`cmp_boot.js`) | پالس‌های بالانس **۱۴ از ۱۴** یکسان، صفحه‌ها **۸/۸**، حداکثر اختلاف زمان **۲۰ ms** |
| جستجو 200/160 (`cmp_search.js`) | قطار پالس **۰**، state **۰**، LCD **۰** اختلاف؛ دوره ۶۹۶۲۷ در برابر ۶۹۶۰۲ µs |
| جستجو 500/160 و 100/160 و 200 (D30 I30 S5) | همان: ۰ / ۰ / ۰ |
| کلیدها، سه view، Sensitivity، بازبالانس DOWN (`cmp_keys_120ms.js`) | ۸ گام، **همه یکسان** |
| منو: باز شدن، DOWN×۳، RIGHT، خروج با OK (`cmp_menu.js`) | **۰ اختلاف** (قبلاً ۱ اختلاف: `!      -150` بعد از خروج) |
| هدف + صدا + نوار (`cmp_target.js`) | LCD ۲۴، صدا ۶۰ اختلاف — **باز** |

جزئیات و علت هر اختلاف: `reports/ITEM9_5_FA.md`.

## ۳) آنچه آزمون نشد یا انجام نشد (صادقانه)

1. **بوق بوت** (`0x1F50`/`0x2460`) → `OCR2A` اولیهٔ اصل ۶ است و کلون ۰، پس یک
   اختلاف ثابت ۱ واحدی در `OCR2A` مانده.
2. **گِلاید پالس‌به‌پالس** `0x2A6E..0x2ABC` با مخرج `0x061F+1` — پیاده نشد
   (نسخهٔ آزمایشی با مخرج ۱۴ بدتر شد و برگردانده شد).
3. **tail فریم**: ۷ رخداد ADC بعد از آخرین `TXoff` چند سیکل اختلاف دارد.
4. **نمایش ID/FE روی LCD** (`0x3156..0x3436`): در شبیه‌ساز هیچ محرکی به آن
   مسیر نمی‌رسد (پنجرهٔ دوم ADC روی ۵۱۲ اشباع می‌شود) → آزمون‌نشده.
5. **شمارندهٔ زمان کارکرد و ذخیرهٔ دوره‌ای EEPROM**: رمزگشایی شد اما پیاده نشد،
   چون `claud/ITEM8_POWER_FA.md` آدرس EEPROM آن را `4` می‌داند و
   `EEPROM_MAP.md` همان کلمه را «settings marker = 0x0909» می‌شناسد. تا حل این
   تناقض، نوشتن در آن آدرس می‌تواند اعتبارسنجی بوت را خراب کند.
6. **About animation، بوق منو، حالت آهن/FERRO، کم‌باتری، صداهای ۱..۱۲**: نیست/آزمون‌نشده.
7. **آزمون روی برد واقعی و کویل**: انجام نشده (آیتم ۱۱ کار شماست).
8. **فروم فِlezجو خوانده نشد**: در این محیط فقط دسترسی به github/npm/pypi هست و
   `felezjoo.com` و `felezjoo.blogspot.com` باز نمی‌شوند. طبق صورت مسئله
   ادعا نمی‌کنم خوانده‌ام؛ اگر متن‌شان را بفرستید، با رمزگشایی فعلی تطبیق می‌دهم.

## ۴) دو نکتهٔ ساخت که باید بدانید

- این محیط `avr-gcc` ندارد؛ ساخت با زنجیرهٔ WASM
  (`@horang-corp/avr-gcc-wasm`) انجام می‌شود. فرانت‌اندش `cc1plus` است، پس کد
  به‌صورت C++ کامپایل می‌شود: در هدرها `extern "C"` و در `fj_search.c` چند
  `__asm__("name")` اضافه شد (برای `avr-gcc` واقعی no-op است).
- `libc.a` آن پکیج `eeprom_read_byte` ندارد؛ `src/fj_eeprom.c` همان توالی
  `avr-libc` را دارد اما چند سیکل تفاوت زمان‌بندی دارد.

## ۵) ساخت و آزمون

```sh
mkdir -p /tmp/avrw && cd /tmp/avrw && npm install @horang-corp/avr-gcc-wasm && cd -
node final6/tools/build_wasm.mjs final6/src final6/hex/x3_335_clone_final \
     final6/src/fj_main.c final6/src/fj_boot.c final6/src/fj_hw.c \
     final6/src/fj_lcd_hw.c final6/src/fj_search.c final6/src/fj_eeprom.c
python3 final6/tools/gen_symbols.py
cd final6/sim && node cmp_boot.js && node cmp_search.js 200 160 7 && node cmp_menu.js
```

روی ماشینی که `avr-gcc` دارد: `sh final6/src/build.sh`.

## ۶) فهرست پوشه

```
final6/
├── README_FA.md                  ← همین فایل (گزارش جواب)
├── hex/  x3_335_clone_final.hex (+ .elf), FLASH_FA.md,
│         x3_335_firmware_full_ORACLE_REFERENCE.hex, x3_335_eeprom_full_REFERENCE.hex
├── src/  fj_main.c fj_boot.c fj_hw.c fj_lcd_hw.c fj_search.c fj_eeprom.c
│         + هدرهای ماژول (c/*.h)، build.sh
├── sim/  cmp_boot.js cmp_search.js cmp_keys.js cmp_keys_120ms.js cmp_menu.js
│         cmp_target.js + symbols_fw.json + probe_*.js
├── tools/ build_wasm.mjs  gen_symbols.py
└── reports/ ITEM9_3A, 9_3B, 9_3B2 (منتقل‌شده از agent2)، ITEM9_4، ITEM9_5،
            ITEM10_PORTING، SIM_REPORT + logs/
```

## ۷) قدم بعدی پیشنهادی

۱) آزمون تفاضلی EEPROM (۱۰۲۴ بایت) و رفع تناقض آدرس شمارنده ← ۲) بوق بوت و
گِلاید پالس‌به‌پالس (بستن اختلاف صدا) ← ۳) About/بوق منو ← ۴) مقایسهٔ کامل و
سپس آیتم ۱۱ روی برد.
