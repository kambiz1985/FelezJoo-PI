# بازتولید نتایج (شبیه‌سازی) و ساخت هگز

## ۱) ساخت تصویر

این محیط `avr-gcc` ندارد (نه در apt، نه قابل دانلود). بنابراین ساخت با زنجیرهٔ
WASM انجام می‌شود: پکیج `@horang-corp/avr-gcc-wasm` که `cc1plus` + `avr-as` +
`avr-ld` + `avr-objcopy` + `avr-libc` را به صورت WebAssembly دارد.

```sh
mkdir -p /tmp/avrw && cd /tmp/avrw && npm install @horang-corp/avr-gcc-wasm && cd -

node final6/tools/build_wasm.mjs final6/src final6/hex/x3_335_clone_final \
     final6/src/fj_main.c final6/src/fj_boot.c final6/src/fj_hw.c \
     final6/src/fj_lcd_hw.c final6/src/fj_search.c final6/src/fj_eeprom.c

python3 final6/tools/gen_symbols.py        # final6/sim/symbols_fw.json
```

خروجی این محیط:

```
OK final6/hex/x3_335_clone_final.hex  flash=14234 bytes (43.4% of 32k)
.text 0x3622 (13858) | .data 0x0178 (376) | .bss 0x03AB (939)  → RAM 1315/2048
sha256(hex) = e4b81109e7c92b35186942b17fe8ab1a71422b92cabda71c178103c4f666c8d8
```

تفاوت با ساخت قبلی (`agent2/fw/fw.hex` = ۱۴۰۲۶ بایت): ۲۰۸ بایت بیشتر، به دلیل
`fj_eeprom.c` و تفاوت جزئی کدگَن فرانت‌اند C++ در برابر C.

### دو نکتهٔ فنی که برای این ساخت لازم بود

1. فرانت‌اند پکیج فقط `cc1plus` است، پس کد به صورت **C++** کامپایل می‌شود
   (کدها C99 ساده‌اند و معتبر C++ هم هستند). در نتیجه نام‌های سراسری mangled
   می‌شوند؛ برای همین در `final6/src/*.h` بلوک `extern "C"` اضافه شد و در
   `fj_search.c` چند متغیر state با `__asm__("name")` قفل شدند تا اسکریپت‌های
   مقایسه بتوانند آن‌ها را از SRAM بخوانند. برای `avr-gcc` واقعی این‌ها no-op است.
2. `libc.a` این پکیج `eeprom_read_byte` و هم‌خانواده‌هایش را ندارد؛
   `final6/src/fj_eeprom.c` همان توالی ثبات‌ها را مثل `avr-libc` (انتظار برای
   EEPE، سپس EERE/EEMPE+EEPE) پیاده می‌کند. زمان‌بندی چند سیکل با کتابخانهٔ
   اصلی تفاوت دارد — در گزارش‌ها به عنوان محدودیت ثبت شده است.

## ۲) آزمون‌ها (از پوشهٔ `final6/sim`)

```sh
node cmp_boot.js                       # بوت، بالانس، صفحه‌ها
node cmp_search.js 200 160 7           # [freq] [pulse_us] [frames] [Delay] [Integ] [Sens]
node cmp_search.js 500 160 7
node cmp_search.js 100 160 7
node cmp_search.js 200 160 7 30 30 5
node cmp_keys.js                       # فشار ۶۰ ms (یک گام عقب می‌ماند: رقابت نمونه‌برداری)
node cmp_keys_120ms.js                 # همان با فشار ۱۲۰ ms: همه یکسان
node cmp_menu.js                       # منو، DOWN×۳، RIGHT، خروج با OK
node cmp_target.js                     # هدف + صدا + نوار (پس از ۱۴ s بالانس)
```

لاگ‌های اجراشده در این تحویل: `final6/reports/logs/`.

## ۳) ابزارها

| فایل | کار |
|---|---|
| `final6/tools/build_wasm.mjs` | ساخت چندفایلی با زنجیرهٔ WASM + تولید `.elf/.hex` |
| `final6/tools/gen_symbols.py` | استخراج نقشهٔ نمادها از ELF با `readelf` (جای `avr-nm`) |
| `final6/src/build.sh` | همان ساخت با `avr-gcc` واقعی (روی ماشین با تول‌چین) |
