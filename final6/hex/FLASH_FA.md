# فایل‌های این پوشه

| فایل | چیست | وضعیت |
|---|---|---|
| `x3_335_clone_final.hex` | **تصویر ساخته‌شدهٔ این تحویل** (کد C قابل خواندن) | ساخته شد، در شبیه‌ساز اجرا شد |
| `x3_335_clone_final.elf` | همان با جدول نمادها (برای دیباگ/شبیه‌سازی) | — |
| `x3_335_firmware_full_ORACLE_REFERENCE.hex` | اوراکل: x3 3.35 FULL اصل | **مرجع**، دست‌نخورده — روی دستگاه خود نریزید |
| `x3_335_eeprom_full_REFERENCE.hex` | تصویر EEPROM پیش‌فرض FULL اصل | **مرجع** تنظیمات (Volume=2, Delay=20, Integ.W=44, Sens=15 …) |

## مشخصات تصویر کلون

```
flash  14482 / 32768 bytes   (44.2%)
.text  14006   .data 376   .bss 937        → RAM 1313 / 2048 bytes
sha256 f8e3c282a1d8611bb0f462d1039762546f2b8ca626b15f5c455692b0e5c236a4
built  2027-01-01 (step 1 of the fidelity plan: glide + audio gate in asm)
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
