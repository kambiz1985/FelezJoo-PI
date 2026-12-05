FelezJoo PI — v16.20 (سورس مستقل firmware/v16.20)
==================================================

سورس: FelezJoo_v16.20.ino  (FW_VERSION_STR "v16.20" ، EEPROM_VERSION=34)
سخت‌افزار: ATmega328P @ 20MHz ، بدون بوتلودر ، نمایشگر 16x2

HEX آمادهٔ v16.20 — از کجا بگیرم؟
-----------------------------------
نسخهٔ v16.20ِ تست‌شده و آمادهٔ پروگرام در این مخزن از قبل موجود است و از سورس
firmware/v16.19-Opt/FelezJoo_v16.19_Opt.ino (که FW_VERSION_STR آن هم "v16.20"
است) با avr-g++ ساخته شده است:

  firmware/v16.19-Opt/FelezJoo_v16.19P_Full.hex       نسخهٔ کامل v16.20
  firmware/v16.19-Opt/FelezJoo_v16.19P_Demo100.hex    نسخهٔ دمو100 v16.20
  firmware/v16.19-Opt/FelezJoo_v16.19P_Demo100.eep    نشانگر نصب EEPROM دمو

برای پروگرام روی دستگاه واقعی از همین فایل‌ها استفاده کنید (دستورها پایین).

چرا از سورس همین پوشه (FelezJoo_v16.20.ino) HEX ساخته نشد؟
------------------------------------------------------------
  * بیلد Full این سورس با avr-g++ 14.3 در GitHub Actions با خطای
    «region text overflowed by 38 bytes» شکست خورد: حجم Full حدود 32806 بایت
    است و از سقف 32768 بایت ATmega328P بزرگ‌تر است. فقط بیلد Demo100 آن
    (حدود 31.2KB) جا می‌شود.
  * این سورس در 4 نقطه با سورس v16.19-Opt تفاوت دارد (تشخیص lift روی s_raw
    در برابر s_lp، حلقهٔ LMS روی TAP_COUNT-1، جذب خط مبنا با >>2 و نگه‌داشتن
    metal_sign). در تست هاست tests/test_v16_19_opt.cpp نسخهٔ Full آن 54/57
    می‌گیرد (3 تست lift/settle مردود) در حالی که سورس v16.19-Opt فول 57/57 و
    دمو 262/262 پاس می‌کند.
  * بنابراین HEX مرجع و توصیه‌شده همان فایل‌های firmware/v16.19-Opt/ است.
    اگر روزی سورس همین پوشه به زیر 32768 بایت کم و تست‌هایش سبز شد، می‌توان
    با دستور زیر HEX ساخت:
      make hex FW_VER=v16.20 FW_SRC=firmware/v16.20/FelezJoo_v16.20.ino
      make demo FW_VER=v16.20 FW_SRC=firmware/v16.20/FelezJoo_v16.20.ino

پروگرام ATmega328P @20MHz (بدون بوتلودر) — با HEX آمادهٔ v16.19-Opt
---------------------------------------------------------------------
فول:
  avrdude -c usbasp -p m328p \
    -U flash:w:firmware/v16.19-Opt/FelezJoo_v16.19P_Full.hex:i \
    -U lfuse:w:0xF7:m -U hfuse:w:0xD9:m -U efuse:w:0xFC:m

دمو100 (ترتیب مهم است):
  avrdude -c usbasp -p m328p -e \
    -U flash:w:firmware/v16.19-Opt/FelezJoo_v16.19P_Demo100.hex:i \
    -U eeprom:w:firmware/v16.19-Opt/FelezJoo_v16.19P_Demo100.eep:i \
    -U lfuse:w:0xF7:m -U hfuse:w:0xD9:m -U efuse:w:0xFC:m \
    -U lock:w:0xFC:m

  Low=0xF7 مخصوص ATmega328P/328 non-PB با کریستال خارجی است؛ 0xFF فقط برای ATmega328PB.
  HFUSE=0xD9 یعنی EESAVE خاموش: Chip Erase هنگام پروگرام مجدد EEPROM را هم پاک می‌کند.

گزارش‌های کامل:
  docs/FelezJoo_v16.19_Opt_Report_FA.md
  docs/FelezJoo_v16.20_GroundBalance_Report_FA.md
