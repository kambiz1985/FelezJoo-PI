# FelezJoo PI v16.21

این نسخه از firmware تأییدشدهٔ `v16.20` ساخته شده است. تنها تغییر این release، شناسهٔ نمایش نسخه از `v16.20` به `v16.21` است؛ هیچ تغییر حدسی در نگاشت پایه‌ها، ADC، زمان‌بندی TX یا الگوریتم تشخیص اعمال نشده است.

## فایل‌ها

- `FelezJoo_v16.21.ino`: سورس کامل firmware
- `FelezJoo_v16.21_Full.hex`: فایل قابل پروگرام برای ATmega328P با کریستال خارجی 20MHz و بدون bootloader

## Build و بررسی

```text
Flash: 31614 / 32768 bytes (96.5%)
Static RAM: 925 / 2048 bytes (45.2%)
Host tests: 64 passed, 0 failed
```

SHA-256 فایل HEX:

```text
546d9aaf57d436857ec70400103250b2ac8a88b6c03a3926b6bfc97f4bcbc0c9
```

نمونهٔ build از ریشهٔ مخزن:

```bash
make hex FW_VER=v16.21 FW_SRC=firmware/v16.21/FelezJoo_v16.21.ino
```
