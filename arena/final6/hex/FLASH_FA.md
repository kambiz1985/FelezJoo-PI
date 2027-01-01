# فایل‌های این پوشه

| فایل | چیست | وضعیت |
|---|---|---|
| `x3_335_clone_final.hex` | **تصویر ساخته‌شدهٔ این تحویل** (کد C قابل خواندن) | ساخته شد، در شبیه‌ساز اجرا شد |
| `x3_335_clone_final.elf` | همان با جدول نمادها (برای دیباگ/شبیه‌سازی) | — |
| `x3_335_firmware_full_ORACLE_REFERENCE.hex` | اوراکل: x3 3.35 FULL اصل | **مرجع**، دست‌نخورده — روی دستگاه خود نریزید |
| `x3_335_eeprom_full_REFERENCE.hex` | تصویر EEPROM پیش‌فرض FULL اصل | **مرجع** تنظیمات (Volume=2, Delay=20, Integ.W=44, Sens=15 …) |

## مشخصات تصویر کلون

```
flash  17626 / 32768 bytes   (53.8%)
.text  17074   .data 552   .bss 961        → RAM 1513 / 2048 bytes
sha256 36ae44b58f3542d6ba84f2094787d675a8b8f55b8b0b0c46b26644a0aad48a4d
built  2027-01-01 (final: item 9.3a-16 project close; symbols in symbols_fw.json)
```

## فیوزبیت‌ها (تأییدشده)

مقادیر از PDF آموزشی فِlezجو و همچنین `docs/FelezJoo_v16.19_Opt_Report_FA.md`
و `firmware/v16.19-Opt/README_FA.txt` همین مخزن:

```
lfuse = 0xF7   hfuse = 0xD9   efuse = 0xFC
avrdude -c usbasp -p m328p -U lfuse:w:0xF7:m -U hfuse:w:0xD9:m -U efuse:w:0xFC:m
```

## نحوهٔ ریختن روی ATmega328P (فقط برای آزمایش)

```
avrdude -c usbasp -p m328p -U flash:w:x3_335_clone_final.hex:i
```

- **فیوزبیت‌ها:** `F7 / D9 / FC` (بخش بالا). بعد از پروگرام با
  `avrdude -U lfuse:r:-:h -U hfuse:r:-:h -U efuse:r:-:h` بخوانید و مقایسه کنید.
- **EEPROM:** با تصویر مرجع (`x3_335_eeprom_full_REFERENCE.hex`) پر شود.
  رفتار بوت با EEPROM کاملاً خالی (نوشتن مقادیر پیش‌فرض) در این تحویل
  پیاده‌سازی/آزمون نشده است — `UNVERIFIED`.
- **هشدار:** این تصویر در شبیه‌ساز avr8js با اوراکل مقایسه شده، ولی روی برد
  واقعی آزمایش نشده است (آیتم ۱۱ صورت مسئله). برای کار میدانی از هگز اصل
  استفاده کنید.
