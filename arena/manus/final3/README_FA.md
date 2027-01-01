# Release final3

این پوشه artifactهای release نسخه‌ی pure timing/acquisition clone را نگه می‌دارد.

- `FelezJoo_x3clone_final3.hex`: خروجی build تازه از `firmware/x3clone/x3clone.ino`
- `x3_335_eeprom_full.hex`: EEPROM مرجع x3
- `SHA256SUMS`: هش SHA-256 فایل‌های این پوشه

مشخصات build:

```text
MCU: ATmega328P
F_CPU: 20MHz
Compiler target: avr-gcc
Scope: pure timing/acquisition/menu clone
Classifier additions: excluded
```

این HEX شامل اصلاح مدل شبیه‌سازی ADC نیست؛ مدل ADC در harness شبیه‌ساز قرار دارد و firmware سخت‌افزاری با کد AVR اصلی build شده است. تست regression شبیه‌ساز در `manus/timing_acquisition/` و مسیر `firmware/x3clone/sim/` قرار دارد.
