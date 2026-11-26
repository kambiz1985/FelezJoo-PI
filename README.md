# FelezJoo PI — فریمور فلزیاب پالسی فلزجو (طرح مهندس حمید)

میکرو: **ATmega328P** با کریستال خارجی **20MHz** (بدون بوت‌لودر، استفاده از تمام 32KB فلش) — فیوزها: `Low=0xF7  High=0xD9  Ext=0xFC`

## ساختار مخزن
| مسیر | توضیح |
|---|---|
| `firmware/v17.0/` | **معماری جدید: BlackPill STM32F411 + ESP32-C6 LCD 1.47"** — نمونهبرداری ۱MHz، فیلترهای پیشرفته، اسکن ۳۶۰° سهبعدی و اپ وب اندروید؛ هسته مشترک `common/` روی PC تست میشود (`make test-v17`) |
| `pcb/v17/` | **PCB جدید تمام THT (100×70mm)** همراه Gerber/Drill/KiCad مناسب ساخت خانگی با اتو داغ |
| `docs/FelezJoo_v17_Upgrade_FA.md` | مقایسه و نقشه مهاجرت از AVR به معماری v17 |
| `firmware/v16.19/` | **آخرین نسخه سورس ATmega328P (آماده کامپایلر)**: اصلاح Auto Delay در اشباع فلایبک، شمارش مستقل هر تپ، نمایش/صدای طلا، جلوگیری از سرریز بافر LCD، اصلاح تایمر2 و ولوم، پشتیبانی `-DFELEZJOO_12V` |
| `firmware/v16.18/` | آخرین نسخه دارای فایل HEX کامپایل‌شده آماده (Full 18.5V، 12V و Demo) |
| `firmware/pico-v1/` | پورت تجربی برای برد Waveshare RP2040-LCD-0.96 (سورس اصلاح‌شده در `FelezJoo_Pico/FelezJoo_Pico.h`) |
| `firmware/v15.2_original/` … `v16.17/` | آرشیو نسخه‌های قبلی |
| `tests/` | تست‌های واحد میزبان (با شبیه‌ساز رجیسترهای AVR و Pico) برای بررسی الگوریتم‌ها و رگرسیون‌ها |
| `Makefile` | ساخت تک‌دستوره فایل‌های HEX (18.5V، 12V، Demo، Diag)، بررسی سقف 32KB فلش و اجرای تست‌ها |
| `diag/` | HEX تست سخت‌افزار: مقدار خام ADC در 5، 15، 30 و 60 میکروثانیه + وضعیت کلیدها |
| `docs/` | کاتالوگ‌ها، راهنمای اپراتوری و شماتیک PCB (`docs/PCB_Project1_schematic.pdf`) |

## کامپایل و ساخت HEX (ATmega328P)

### ۱. با `Makefile` (پیشنهادی، نیازمند `avr-gcc` / `avr-libc`)
```bash
make hex       # ساخت نسخه کامل 18.5V -> build/FelezJoo_v16.19_Full.hex
make hex-12v   # ساخت نسخه 12V       -> build/FelezJoo_v16.19_12V.hex
make demo      # ساخت نسخه دمو       -> build/FelezJoo_v16.19_Demo.hex
make diag      # ساخت نسخه عیب‌یابی  -> build/FelezJoo_v16.19_Diag.hex
make all-hex   # ساخت هر چهار نسخه + بررسی خودکار سقف 32,768 بایت فلش
make test      # اجرای تست‌های واحد روی سیستم میزبان (با g++)
```

### ۲. دستور مستقیم `avr-g++`
```bash
avr-g++ -mmcu=atmega328p -DF_CPU=20000000UL -Os -std=gnu++11 -flto -ffunction-sections -fdata-sections \
  -mcall-prologues -mrelax -fshort-enums -fno-inline-small-functions -fno-split-wide-types \
  -fno-exceptions -fno-rtti -fno-threadsafe-statics -x c++ firmware/v16.19/FelezJoo_v16.19.ino \
  -Wl,--gc-sections -Wl,--relax -o FelezJoo_v16.19_Full.elf
avr-objcopy -O ihex -R .eeprom FelezJoo_v16.19_Full.elf FelezJoo_v16.19_Full.hex
avr-size -B FelezJoo_v16.19_Full.elf
```
- انتخاب برد با `-DBOARD_VARIANT=0` برای **FLEZJOO5** (پیش‌فرض: LCD D7=PB0، VO=PD5) یا `-DBOARD_VARIANT=1` برای **PI 77x70** (LCD D7=PD5، VO=PB0).
- برای باتری 12 ولت، فلگ `-DFELEZJOO_12V` را اضافه کنید (هشدار باتری روی 10.0V).

### ۳. Arduino IDE (با هسته MiniCore)
1. برد `ATmega328`، کلاک `External 20 MHz` و `Bootloader: No bootloader` را انتخاب کنید.
2. فایل `firmware/v16.19/FelezJoo_v16.19.ino` را باز کرده و از منوی `Sketch -> Export Compiled Binary` فایل `.hex` بگیرید.

## مسیر v17 (BlackPill + ESP32-C6)

```bash
make test-v17                      # تست پروتکل/DSP/اسکن روی PC
python3 pcb/v17/generate_pcb.py    # ساخت Gerber + KiCad + نقشهها
pio run -e blackpill_f411          # firmware STM32
pio run -e esp32c6_lcd             # firmware ESP32 + اپ وب
python3 firmware/v17.0/tools/gen_webheader.py   # بعد از ویرایش اپ HTML
```

- جزئیات نرمافزاری: `firmware/v17.0/README_FA.md`
- ارتقاء و مقایسه: `docs/FelezJoo_v17_Upgrade_FA.md`
- ساخت PCB با اتو داغ: `pcb/v17/README_FA.md`
- اپ اندروید: `firmware/v17.0/app/index.html` (با مرورگر باز کنید، دکمه شبیهسازی)
- سیمکشی مستقیم بدون PCB: `firmware/v17.0/docs/wiring_v17_direct.png` و تصویر دقیقbreadboard: `firmware/v17.0/docs/wiring_v17_breadboard.png`
- برد رتروfit روی نقشه قدیمی (ATmega328 → BlackPill + ESP32-C6-LCD-1.47): `firmware/v17.0/docs/wiring_v17_retrofit.png` — نقد نقشه و جزئیات: `firmware/v17.0/docs/wiring_v17_retrofit.md`
