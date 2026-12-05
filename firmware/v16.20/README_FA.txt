FelezJoo PI — v16.20 (سورس مستقل firmware/v16.20)
==================================================

سورس: FelezJoo_v16.20.ino  (FW_VERSION_STR "v16.20" ، EEPROM_VERSION=34)
سخت‌افزار: ATmega328P @ 20MHz ، بدون بوتلودر ، نمایشگر 16x2

فایل‌های HEX (ساخته‌شده با avr-g++ در GitHub Actions — make v16.20-artifacts)
------------------------------------------------------------------------------
  FelezJoo_v16.20_Full.hex       نسخهٔ کامل v16.20 (بدون محدودیت)
  FelezJoo_v16.20_Full.elf       ELF متناظر (برای avr-nm / شبیه‌ساز)
  FelezJoo_v16.20_Demo100.hex    نسخهٔ دمو100 (100 بار روشن شدن یا 100 ساعت کار)
  FelezJoo_v16.20_Demo100.elf    ELF متناظر
  FelezJoo_v16.20_Demo100.eep    نشانگر نصب EEPROM (0x5A3C @ 950)؛ همراه HEX دمو پروگرام شود
  symbols_v16_20.json            نقشهٔ آدرس توابع/متغیرها برای avr8js (Full)
  symbols_v16_20_Demo100.json    نقشهٔ آدرس برای avr8js (Demo100)
  size_summary.json              خلاصهٔ avr-size و تعداد بایت‌های HEX

ساخت محلی (نیازمند avr-gcc / gcc-avr + binutils-avr + avr-libc)
----------------------------------------------------------------
  make v16.20-artifacts     # بازتولید همهٔ فایل‌های بالا در همین پوشه
  make hex FW_VER=v16.20 FW_SRC=firmware/v16.20/FelezJoo_v16.20.ino
                            # خروجی موقت در build/FelezJoo_v16.20_Full.hex
  make demo FW_VER=v16.20 FW_SRC=firmware/v16.20/FelezJoo_v16.20.ino
                            # خروجی موقت در build/FelezJoo_v16.20_Demo100.hex

پروگرام ATmega328P @20MHz (بدون بوتلودر)
------------------------------------------
فول:
  avrdude -c usbasp -p m328p \
    -U flash:w:FelezJoo_v16.20_Full.hex:i \
    -U lfuse:w:0xF7:m -U hfuse:w:0xD9:m -U efuse:w:0xFC:m

دمو100 (ترتیب مهم است):
  avrdude -c usbasp -p m328p -e \
    -U flash:w:FelezJoo_v16.20_Demo100.hex:i \
    -U eeprom:w:FelezJoo_v16.20_Demo100.eep:i \
    -U lfuse:w:0xF7:m -U hfuse:w:0xD9:m -U efuse:w:0xFC:m \
    -U lock:w:0xFC:m

  Low=0xF7 مخصوص ATmega328P/328 non-PB با کریستال خارجی است؛ 0xFF فقط برای ATmega328PB.
  HFUSE=0xD9 یعنی EESAVE خاموش: Chip Erase هنگام پروگرام مجدد EEPROM را هم پاک می‌کند.

نکتهٔ مهم — دو سورس v16.20 در این مخزن
----------------------------------------
  * firmware/v16.20/FelezJoo_v16.20.ino — سورس مستقل v16.20 (همین پوشه).
  * firmware/v16.19-Opt/FelezJoo_v16.19_Opt.ino — سورس v16.19P که در CI به‌عنوان
    v16.20 (FW_VERSION_STR "v16.20") بیلد می‌شود و HEX آن در
    firmware/v16.19-Opt/FelezJoo_v16.19P_Full.hex قرار دارد.
  هر دو سورس در 4 نقطه تفاوت دارند (تشخیص lift روی s_raw در برابر s_lp، حلقهٔ
  LMS روی TAP_COUNT-1، جذب خط مبنا با >>2 و نگه‌داشتن metal_sign). پیش از
  پروگرام روی دستگاه واقعی، هر دو HEX را با تست میدانی مقایسه کنید؛ گزارش کامل
  در docs/FelezJoo_v16.19_Opt_Report_FA.md و
  docs/FelezJoo_v16.20_GroundBalance_Report_FA.md آمده است.
