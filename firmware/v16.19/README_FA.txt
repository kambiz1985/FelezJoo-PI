FelezJoo PI - نسخه v16.19 (ATmega328P @ 20MHz, LCD 16x2)
================================================================

اصلاحات نسخه v16.19 (بر پایه v16.18):
1. اصلاح Auto Delay در حضور اشباع فلایبک:
   - قبلاً اگر نقاط ابتدایی پنجره 4us اشباع می‌شدند (`ET_SAT`), تابع `et_get()` کل منحنی را رد می‌کرد و Auto Delay نمی‌توانست نقطه خروج از اشباع را پیدا کند.
   - اکنون `ET_SAT_BIT` (بیت 15) جدا از 10 بیت مقدار خام ADC ذخیره می‌شود؛ `et_get()` همچنان منحنی اشباع‌شده را برای محاسبه ID رد می‌کند، اما `auto_delay_run()` با `et_get_ex(..., 1)` مقدار خام را می‌خواند و زمان دقیق خروج از اشباع را پیدا می‌کند (و حالت تمام‌اشباع را از بدون کویل تفکیک می‌کند).
2. شمارش مستقل نمونه‌های معتبر هر تپ (`frame_t.n[TAP_COUNT]`):
   - اشباع یک نمونه منفرد دیگر باعث صفر شدن کل فریم و خطای کاذب `OVERLOAD` نمی‌شود؛ `OVERLOAD` فقط وقتی رخ می‌دهد که یک تپ هیچ نمونه معتبری نداشته باشد یا بیش از 25% نقاط اشباع شوند.
3. جلوگیری از سرریز بافرهای 16 کاراکتری LCD (`char l[17]`):
   - صفحه دیباگ 2 وقتی مقادیر کانال‌ها 4 رقمی (1000..1023) باشند فضای بین کانال‌ها را حذف می‌کند.
   - پیام `depth_sweep()` به `Sig:<mx> T:<thr>` کوتاه شد (حداکثر 15 کاراکتر).
   - عدد `fr` در صفحه جستجو به بازه [-99, +99] محدود شد تا `ID:xx NON-FE:-99` از 16 کاراکتر فراتر نرود.
4. اصلاح نمایش و صدای طلا (`CLS_GOLD` و `Gold Sense`):
   - نمایش `CLS_GOLD` روی خط اول با فرمت `ID:xx GOLD +xx` (قبلاً به اشتباه `NON-FE:` چاپ می‌شد).
   - تفاوت واقعی بین `Gold Sense = ON` (صدای بم 450Hz برای غیرآهنی و صدای دوصدایی مشخص برای طلا حتی روی Tone 8) و `Gold Sense = ALL`.
   - اعمال دوصدایی طلا پس از فیلتر هموارساز VCO (در Tone 11/12) تا توسط فیلتر محو نشود.
5. اصلاحات ایمنی سخت‌افزار و تایمرها:
   - رفع باگ سرریز `uint8_t` در `ISR(TIMER2_COMPA_vect)` وقتی `TCNT2 == 255`.
   - اعمال فوری تغییر ولوم (`s_audio_vol`) حتی اگر فرکانس صدا تغییر نکرده باشد.
   - صفر کردن `ADCSRB = 0` در `adc_init()` و خواندن یک نمونه dummy پس از بازگشت مالتی‌پلکسر ADC از کانال باتری به کانال سیگنال.
   - ریست کامل حالت‌های DSP و تفکیک در `dsp_reset()` و `detect_reset()`.
   - امکان ساخت نسخه 12 ولت با `-DFELEZJOO_12V` بدون ویرایش دستی کد (`#ifndef BAT_LOW_DV`).
   - جلوگیری از کامپایل تصادفی حالت ناقص `MF_ENABLE=1` با `#error`.

روش کامپایل و ساخت فایل HEX (آماده کامپایلر):
---------------------------------------------
روش 1 - با Makefile (روی Linux/macOS/MSYS2 دارای avr-gcc):
  make hex        # ساخت نسخه کامل 18.5V -> build/FelezJoo_v16.19_Full.hex
  make hex-12v    # ساخت نسخه 12V       -> build/FelezJoo_v16.19_12V.hex
  make demo       # ساخت نسخه دمو       -> build/FelezJoo_v16.19_Demo.hex
  make test       # اجرای تست‌های واحد روی سیستم میزبان (با g++)

روش 2 - دستور مستقیم avr-gcc:
  avr-g++ -mmcu=atmega328p -DF_CPU=20000000UL -Os -std=gnu++11 -flto -ffunction-sections \
    -fdata-sections -mcall-prologues -mrelax -fshort-enums -fno-inline-small-functions \
    -fno-split-wide-types -fno-exceptions -fno-rtti -fno-threadsafe-statics -x c++ \
    firmware/v16.19/FelezJoo_v16.19.ino \
    -Wl,--gc-sections -Wl,--relax -o FelezJoo_v16.19_Full.elf
  avr-objcopy -O ihex -R .eeprom FelezJoo_v16.19_Full.elf FelezJoo_v16.19_Full.hex
  avr-size --mcu=atmega328p -C FelezJoo_v16.19_Full.elf

روش 3 - Arduino IDE (با هسته MiniCore):
  - برد: ATmega328 / External 20 MHz / Bootloader: No bootloader (برای استفاده از تمام 32KB فلش)
  - فایل firmware/v16.19/FelezJoo_v16.19.ino را باز کرده و Sketch -> Export Compiled Binary بزنید.

تنظیمات فیوزبیت ATmega328P (کریستال خارجی 20MHz، بدون بوت‌لودر):
  LFUSE=0xFF  HFUSE=0xD9  EFUSE=0xFC (یا 0xFD برای BOD 2.7V)
