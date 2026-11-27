# FelezJoo PI — فریمور فلزیاب پالسی فلزجو (طرح مهندس حمید)

میکرو: **ATmega328P** با کریستال خارجی **20MHz** (بدون بوتلودر، استفاده از تمام 32KB فلش) — فیوزها: `Low=0xF7  High=0xD9  Ext=0xFC`.  
توضیح فیوز Low: برای **ATmega328P/ATmega328 (non-PB)** و کریستال خارجی، مقدار درست `0xF7` است (CKSEL=0111، مطابق MiniCore `avr/boards.txt`). مقدار `0xFF` مخصوص واریانت **ATmega328PB** است و در `firmware/v16.19/README_FA.txt` قدیمی به اشتباه برای این برد ذکر شده بود. برای **Demo100** علاوه بر فیوزها، قفل `Lock=0xFC` (LB2/LB1=0) هم ببندید. طبق همان README قدیمی، `EFUSE=0xFD` هم برای BOD 2.7V قابل استفاده است.

## ساختار مخزن
| مسیر | توضیح |
|---|---|
| `firmware/v17.0/` | **معماری جدید v17.1: BlackPill STM32F411 + ESP32-C6 LCD 1.47"** — نمونهبرداری ۱MHz، فیلترهای پیشرفته (AutoNotch/AutoSens/Boxcar2/IAV)، اسکن ۳۶۰° سهبعدی و اپ وب اندروید؛ هسته مشترک `common/` روی PC تست میشود (`make test-v17` و `make -f firmware/v17.0/tests/Makefile.v17_1`) |
| `docs/FelezJoo_v17_1_Bugfix_FA.md` | **گزارش v17.1**: ۱۶ باگ پنهان یافته‌شده (پنجره‌های هم‌پوشان، سرریز ۱۶بیتی، median فضایی، ترتیب گیت آهن/طلا، عمق فیکسی ۹۹۹cm، pps=0 و…) با فیکس و تست هر مورد |
| `pcb/v17-lite/` | **PCB تک‌لایه v17-Lite برای چاپ خانگی با اتو (toner transfer)** — ترک ۰٫۸/۱٫۰mm، فاصله ۰٫۵mm، ویاها به سیم‌جامپر؛ راهنمای گام‌به‌گام فارسی در `README_FA.md` |
| `pcb/v17-revB/` | PCB دو-لایه Rev.B تمام THT (۱۴۰×۱۰۰mm) با شماتیک رنگی، Gerber و شیت چاپ ۱:۱ |
| `pcb/v17/` | PCB اولیه تمام THT (100×70mm) با Gerber/Drill/KiCad |
| `docs/FelezJoo_v17_Upgrade_FA.md` | مقایسه و نقشه مهاجرت از AVR به معماری v17 |
| `firmware/v16.19-Opt/` | **نسخهٔ بهینه v16.19P**: سورس `FelezJoo_v16.19_Opt.ino`، HEX فول، HEX دمو100، فایل `.eep` مجوز، ELFها و خروجی شبیهساز. گزارش کامل: `docs/FelezJoo_v16.19_Opt_Report_FA.md` |
| `firmware/v16.19/` | **نسخهٔ اورجینال/مرجع v16.19**: اصلاح Auto Delay در اشباع فلایبک، شمارش مستقل هر تپ، نمایش/صدای طلا، اصلاح تایمر2 و ولوم. بیلد Full آن ۳۲۸۶۴ بایت است (۹۶ بایت بیشتر از فلش) و `make hex` قدیمی روی آن قرمز میشد |
| `firmware/v16.18/` | آخرین نسخه قدیمی دارای فایل HEX کامپایلشده آماده (Full 18.5V، 12V و Demo) |
| `firmware/pico-v1/` | پورت تجربی برای برد Waveshare RP2040-LCD-0.96 |
| `firmware/v15.2_original/` … `v16.17/` | آرشیو نسخههای قبلی |
| `tests/` | تستهای واحد میزبان: `test_v16_19.cpp` (اورجینال)، `test_v16_19_opt.cpp` (v16.19P فول/دمو)، Pico و v17 |
| `tools/` | `gen_demo_eep.py`، `gen_symbols.py`، `gen_size_summary.py`، `sim_v16_19_opt.js` و بیلد CommonJS vendored شبیهساز Avr8js در `tools/vendor/avr8js/runtime/` |
| `Makefile` | ساخت HEX نسخههای فول/۱۲V/دمو/عیبیابی، تستها، بازتولید فایلهای دائمی v16.19P و شبیهسازی دستورالعملی |
| `diag/` | HEX تست سختافزار: مقدار خام ADC در ۵، ۱۵، ۳۰ و ۶۰ میکروثانیه + وضعیت کلیدها |
| `docs/` | کاتالوگها، راهنمای اپراتوری، شماتیک PCB و گزارش بهینهسازی v16.19P |

## کامپایل و ساخت HEX (ATmega328P)

### ۱. با `Makefile` (پیشنهادی؛ نیازمند `gcc-avr` / `avr-libc` و `python3`)
```bash
make hex           # build/FelezJoo_v16.19P_Full.hex      فول 18.5V
make hex-12v       # build/FelezJoo_v16.19P_12V.hex       باتری 12V
make demo          # build/FelezJoo_v16.19P_Demo100.hex   دمو 100 روشن/100 ساعت
make diag          # build/FelezJoo_v16.19P_Diag.hex      عیبیابی سختافزار
make all-hex       # هر چهار نسخه + بررسی خودکار سقف 32,768 بایت فلش
make test          # تستهای اورجینال + v16.19P فول/دمو + Pico
make test-v17      # تستهای هسته و اپ وب v17 (جدای از make test)
make test-opt      # فقط تستهای v16.19P فول و دمو100
make opt-artifacts # بازتولید HEX/ELF/.eep/نمادها/اندازهها در firmware/v16.19-Opt/
make sim-opt       # شبیهسازی دستورالعملی avr8js + مقایسه کارایی با اورجینال
make -f firmware/v17.0/tests/Makefile.v17_1   # تستهای باگفیکس/فیلترهای v17.1
```

فایلهای آماده و دائمی (بدون نیاز به کامپایل مجدد) در `firmware/v16.19-Opt/` هستند:

| فایل | کاربرد |
|---|---|
| `FelezJoo_v16.19P_Full.hex` | پروگرام نسخهٔ فول |
| `FelezJoo_v16.19P_Demo100.hex` | پروگرام نسخهٔ دمو100 |
| `FelezJoo_v16.19P_Demo100.eep` | **حتماً همراه دمو** نوشته شود؛ نشانگر نصب تازه در EEPROM آدرس ۹۵۰ |
| `baseline_v16.19_Full.hex/.elf` | بیلد اورجینال صرفاً برای مقایسه در شبیهساز (بیش از حد فلش است) |
| `sim_results.json`, `size_summary.json`, `symbols_*.json` | نتایج تست و نقشهٔ نمادها برای شبیهساز |

### ۲. دستور مستقیم `avr-g++`
```bash
avr-g++ -mmcu=atmega328p -DF_CPU=20000000UL -Os -std=gnu++11 -flto \
  -ffunction-sections -fdata-sections -mcall-prologues -mrelax -fshort-enums \
  -fno-inline-small-functions -fno-split-wide-types -fno-exceptions -fno-rtti \
  -fno-threadsafe-statics -Wall -Wextra -Wno-unused-function -x c++ \
  firmware/v16.19-Opt/FelezJoo_v16.19_Opt.ino \
  -mmcu=atmega328p -Os -flto -mcall-prologues -mrelax \
  -Wl,--gc-sections -Wl,--relax -o FelezJoo_v16.19P_Full.elf
avr-objcopy -O ihex -R .eeprom FelezJoo_v16.19P_Full.elf FelezJoo_v16.19P_Full.hex
avr-size -B FelezJoo_v16.19P_Full.elf
```
برای دمو، فلگهای `-DPOWER_LIMIT=100 -DDBG_SCREEN=0 -DDEMO_MIN_UI=1` را اضافه کنید. `DBG_SCREEN` دیگر وجود ندارد و `DEMO_MIN_UI=1` فقط صفحههای صرفاً نمایشی میتر/عمق/پینپوینت را حذف میکند؛ DSP، تفکیک، کالیبره و عمق واقعی دستنخورده میمانند.

- انتخاب برد: `-DBOARD_VARIANT=1` برای **FLEZJOO5** (پیشفرض: LCD D7=PB0، VO=PD5) یا `-DBOARD_VARIANT=2` برای **PI 77x70** (LCD D7=PD5، VO=PB0).
- باتری ۱۲ ولت: `-DFELEZJOO_12V` (هشدار باتری روی 10.0V).
- نسخهٔ عیبیابی: `-DDIAG_BUILD`.

### ۳. Arduino IDE (با هسته MiniCore)
1. برد `ATmega328` (نه PB)، کلاک `External 20 MHz` و `Bootloader: No bootloader` را انتخاب کنید.
2. فایل `firmware/v16.19-Opt/FelezJoo_v16.19_Opt.ino` را باز کنید و `Sketch -> Export Compiled Binary` بگیرید.
3. برای Demo100 حتماً فلگهای بالا را در `platform.local.txt`/build flags اضافه کرده و فایل `.eep` را هم پروگرام کنید؛ otherwise دستگاه fail-closed قفل میشود. استفاده از `Makefile` مطمئنتر است.

## پروگرام و فیوزها

### نسخهٔ فول
```bash
avrdude -c usbasp -p m328p \
  -U flash:w:firmware/v16.19-Opt/FelezJoo_v16.19P_Full.hex:i \
  -U lfuse:w:0xF7:m -U hfuse:w:0xD9:m -U efuse:w:0xFC:m
```

### نسخهٔ Demo100 (حتماً به ترتیب زیر)
```bash
avrdude -c usbasp -p m328p -e \
  -U flash:w:firmware/v16.19-Opt/FelezJoo_v16.19P_Demo100.hex:i \
  -U eeprom:w:firmware/v16.19-Opt/FelezJoo_v16.19P_Demo100.eep:i \
  -U lfuse:w:0xF7:m -U hfuse:w:0xD9:m -U efuse:w:0xFC:m \
  -U lock:w:0xFC:m
```
- `-e` (Chip Erase) چون `EESAVE` خاموش است (`HFUSE=0xD9`) EEPROM را هم پاک میکند.
- فایل `.eep` فقط یک نشانگر ۲ بایتی `0x5A3C` در آدرس ۹۵۰ مینویسد؛ فیرمور بعد از اولین بوت آن را مصرف میکند و دیگر هرگز مجوز تازهای نمیسازد.
- `Lock=0xFC` باعث میشود تغییر/خواندن EEPROM توسط پروگرامر خارجی بدون Chip Erase ممکن نباشد؛ ولی نوشتن داخلی EEPROM توسط خود فیرمور آزاد است. بنابراین بعد از ۱۰۰ بار روشن شدن یا ۱۰۰ ساعت، نه منو، نه Factory Reset و نه پاک کردن صرف EEPROM نمیتواند قفل را دور بزند؛ فقط Chip Erase + پروگرام مجدد فلش و `.eep` (یعنی درآوردن آیسی و پروگرام دوباره) دستگاه را آزاد میکند.
- جزئیات مجوز، anti-rollback، تستها و نتایج عددی: `docs/FelezJoo_v16.19_Opt_Report_FA.md`.

## مسیر v17 (BlackPill + ESP32-C6)

```bash
make test-v17                      # تست پروتکل/DSP/اسکن روی PC
make -f firmware/v17.0/tests/Makefile.v17_1   # تستهای باگفیکس v17.1
python3 pcb/v17/generate_pcb.py    # ساخت Gerber + KiCad + نقشهها
python3 pcb/v17-lite/generate_v17_lite_pcb.py # برد تک‌لایه چاپ خانگی
pio run -e blackpill_f411          # firmware STM32
pio run -e esp32c6_lcd             # firmware ESP32 + اپ وب
python3 firmware/v17.0/tools/gen_webheader.py   # بعد از ویرایش اپ HTML
```

- جزئیات نرمافزاری: `firmware/v17.0/README_FA.md`
- **باگفیکسها و فیلترهای v17.1**: `docs/FelezJoo_v17_1_Bugfix_FA.md`
- ارتقاء و مقایسه: `docs/FelezJoo_v17_Upgrade_FA.md`
- ساخت PCB با اتو داغ: `pcb/v17/README_FA.md`
- **PCB تک‌لایه خانگی v17-Lite**: `pcb/v17-lite/README_FA.md`
- اپ اندروید: `firmware/v17.0/app/index.html` (با مرورگر باز کنید، دکمه شبیهسازی)
- سیمکشی مستقیم بدون PCB: `firmware/v17.0/docs/wiring_v17_direct.png` و تصویر دقیق breadboard: `firmware/v17.0/docs/wiring_v17_breadboard.png`
- برد رتروفیت روی نقشه قدیمی (ATmega328 → BlackPill + ESP32-C6-LCD-1.47): `firmware/v17.0/docs/wiring_v17_retrofit.png` — نقد نقشه و جزئیات: `firmware/v17.0/docs/wiring_v17_retrofit.md`

## خلاصه v17.1 (بازبینی کد + فیلترها + PCB)

بازبینی ریزبینانه کد v17.0 چهار باگ بحرانی عملکرد و ۱۲ باگ ثبات را آشکار کرد که همه در v17.1 رفع شدند — مهم‌ترین‌ها:

| باگ | اثر | وضعیت |
|---|---|---|
| پنجره‌های نمونهبرداری هم‌پوشان (تا ۳× شمارش مضاعف) | Integration و ID/FE غلط | ✅ فیکس |
| سرریز uint16 جمع تپ‌ها | خرابی فریم | ✅ فیکس |
| median/EMA مشترک بین ۴ تپ (median فضایی!) | تخریب تفکیک ID/FE | ✅ فیلتر مستقل هر تپ |
| زمان نمونه ADC 1.29µs > 1µs | از دست رفتن نمونه در 1MSPS | ✅ SMPR=3 |
| پنجره طلا قبل از گیت آهن (iron_reject پایین) | آهن = طلا! | ✅ ترتیب اصلاح شد |
| عمق ۹۹۹cm در سکوت | عمق فیکسی | ✅ عمق = -1 زیر آستانه |
| pps=0 → قفل کامل دستگاه | قطع تلمتری | ✅ کلمپ |
| مقیاس باتری +۲۱٪ | هشدار اشتباه | ✅ ضریب 4.58 |

فیلترهای جدید (سازگار با پروتکل موجود، بیت‌های ۱۱ تا ۱۴): **F_AUTOSENS** (آستانه تطبیقی)، **F_BOXCAR2** (+۳dB عمق)، **F_AUTO_NOTCH** (ناچ خودکار ۵۰/۶۰Hz)، **F_IAV** (حذف تداخل EMI/RF).
