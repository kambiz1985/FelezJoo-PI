# مستند استقرار نهایی FelezJoo PI x3.35

## مشخصات Release

| مورد | مقدار |
|---|---|
| مخزن | `kambiz1985/FelezJoo-PI` |
| شاخه | `main` |
| Commit | پس از commit نهایی با `git rev-parse HEAD` ثبت می‌شود |
| تراشه هدف | ATmega328P |
| فرکانس CPU | 20MHz |
| خروجی Firmware | `manus/x3clone_final_audited.hex` |
| خروجی EEPROM | `manus/x3_335_eeprom_full.hex` |
| هش Firmware | `87da9bdba473c541f791e32924742cb82796cfbb58b04cda80ed58fd895abcad` |
| هش EEPROM | `e3e10185e502ed1d2b0768d1a17a537f7c648de09bc5b35de2160e1b89a2df90` |

این سند برای جلسه‌ی مستندسازی و اجرای کنترل‌شده‌ی Release تهیه شده است. فایل قدیمی `manus/FelezJoo_x3clone_FINAL.hex` هش متفاوتی دارد و در این Release استفاده نمی‌شود.

## ۱. دریافت نسخه‌ی دقیق

```bash
git clone https://github.com/kambiz1985/FelezJoo-PI.git
cd FelezJoo-PI
git checkout main
git status
```

وضعیت مخزن باید clean باشد.

## ۲. نصب ابزارها

روی Ubuntu یا Debian:

```bash
sudo apt update
sudo apt install -y gcc-avr avr-libc binutils-avr avrdude nodejs python3
```

## ۳. بررسی اصالت فایل‌ها

```bash
sha256sum \
  manus/x3clone_final_audited.hex \
  manus/x3clone_build_from_source.hex \
  manus/x3_335_eeprom_full.hex
```

مقادیر مورد انتظار:

```text
87da9bdba473c541f791e32924742cb82796cfbb58b04cda80ed58fd895abcad  manus/x3clone_final_audited.hex
87da9bdba473c541f791e32924742cb82796cfbb58b04cda80ed58fd895abcad  manus/x3clone_build_from_source.hex
e3e10185e502ed1d2b0768d1a17a537f7c648de09bc5b35de2160e1b89a2df90  manus/x3_335_eeprom_full.hex
```

## ۴. اجرای تست‌ها

### تست مدل مرجع

```bash
node firmware/x3clone/sim/refmodel.test.js 2>&1 | tee /tmp/felezjoo-refmodel.log
grep -nEi 'PASS|FAIL|error|exception' /tmp/felezjoo-refmodel.log
```

نتیجه‌ی مورد انتظار:

```text
refmodel: 25 assertions passed
```

### تست acceptance

```bash
cd firmware/x3clone/x3_reference
bash ./acceptance.sh 2>&1 | tee /tmp/felezjoo-acceptance.log
cd ../../..
```

نتیجه‌ی مورد انتظار:

```text
ACCEPTANCE: PASS (0 failing rows)
```

اسکریپت `acceptance.sh` فایل‌های EEPROM Intel HEX مربوط به حالت‌های `full` و `demo` را به فایل باینری موقت `.eep` تبدیل می‌کند و پس از پایان اجرا آن‌ها را حذف می‌کند.

### Build مستقل و بررسی reproducibility

```bash
cd firmware/x3clone
make clean 2>&1 | tee /tmp/felezjoo-clean.log
make hex 2>&1 | tee /tmp/felezjoo-build.log
sha256sum build/x3clone.hex
```

هش خروجی باید برابر زیر باشد:

```text
87da9bdba473c541f791e32924742cb82796cfbb58b04cda80ed58fd895abcad
```

بررسی هشدار و خطا:

```bash
grep -nEi 'error|warning|failed|undefined|overflow|region.*overflow' \
  /tmp/felezjoo-clean.log \
  /tmp/felezjoo-build.log
```

### اعتبارسنجی Intel HEX

```bash
cd ../..
python3 - <<'PY'
from pathlib import Path

path = Path('manus/x3clone_final_audited.hex')
rows = path.read_text().splitlines()
assert rows[-1] == ':00000001FF'
for number, line in enumerate(rows, 1):
    record = bytes.fromhex(line[1:])
    assert len(record) >= 5, number
    assert sum(record) & 0xFF == 0, number
print(f'Intel HEX validation: PASS; records={len(rows)}')
PY
```

## ۵. Regression شبیه‌ساز و دامنه‌ی اعتبار

نتایج `firmware/x3clone/sim/gold_depth_results.json` یک artifact قابل تکرار از شبیه‌ساز `avr8js` هستند و با عنوان `SIM-MEASURED` ثبت شده‌اند. در این sweep، نسخه‌ی `x3 FULL` با EEPROM رسمی و نسخه‌ی `x3 clone audited` با build فعلی، تحت یک stimulus مصنوعی شبیه هدف طلای کوچک در عمق‌های ۰، ۵، ۱۰، ۱۵ و ۲۰ سانتی‌متر مقایسه شدند. حاشیه‌های clone به‌ترتیب حدود `131.84`، `70.57`، `37.77`، `20.22` و `10.82` و برای original حدود `136.03`، `72.81`، `38.97`، `20.86` و `11.17` به‌دست آمد.

این اعداد اندازه‌گیری واقعی طلا، کالیبراسیون عمق، یا capture اسیلوسکوپ نیستند؛ مدل از `tau=8us`، دامنه‌ی `40` شمارش ADC در صفر سانتی‌متر، `L=8cm`، نویز `0.4` و ۱۴۰ پالس استفاده می‌کند. بنابراین فقط برای regression نرم‌افزاری و مقایسه‌ی نسبی معتبرند. در سناریوی منفی/آهنی، اختلاف ID/FE همچنان باقی است؛ FE transformation، شاخه‌ی FERRO و نگاشت ADC به `0x053D` بدون شاهد runtime قطعی حدس زده نشده‌اند و unresolved هستند.

نتیجه‌ی آخرین اجرای تست‌ها: `make test-all` برابر ۴۲۲۸ موفق و صفر ناموفق، `refmodel.test.js` برابر ۲۵ assertion موفق، acceptance مرجع با صفر ردیف ناموفق، و چهار سناریوی مثبت acceptance شبیه‌ساز از نظر صفحه `MATCH` بودند.

## ۵. بررسی لاگ‌ها

### لاگ‌های ممیزی

```bash
grep -nEi 'OPEN|UNVERIFIED|FAIL|warning|error|not proven' \
  manus/AUDIT_REPORT.md \
  manus/audit_logs/*.log
```

مشاهده‌ی لاگ‌های اصلی:

```bash
less manus/audit_logs/A2_print_chain.log
less manus/audit_logs/A3_A4_tables_baseline.log
less manus/audit_logs/A5_A7_shared_fe_class.log
less manus/audit_logs/B1_t25_53d.log
```

### لاگ‌های Build و Acceptance

```bash
find firmware/x3clone manus -type f \
  \( -name '*.log' -o -name '*.txt' \) -print0 | \
  xargs -0 grep -nEi 'error|fail|exception|timeout|watchdog|unverified|open'
```

### ثبت وضعیت Release

```bash
mkdir -p release-logs
{
  date -Is
  git rev-parse HEAD
  git status --short --branch
  sha256sum manus/x3clone_final_audited.hex manus/x3_335_eeprom_full.hex
} 2>&1 | tee release-logs/release-identity.log
```

## ۶. پشتیبان‌گیری از برد

قبل از Flash، شناسه‌ی تراشه را بررسی کنید:

```bash
avrdude -v -c usbasp -p m328p
```

سپس از Firmware و EEPROM فعلی نسخه‌ی پشتیبان بگیرید:

```bash
avrdude -c usbasp -p m328p \
  -U flash:r:backup_flash.hex:i \
  -U eeprom:r:backup_eeprom.hex:r \
  2>&1 | tee /tmp/felezjoo-backup.log
```

## ۷. بررسی Fuseها

ابتدا فقط مقادیر فعلی را بخوانید:

```bash
avrdude -c usbasp -p m328p \
  -U signature:r:-:h \
  -U lfuse:r:-:h \
  -U hfuse:r:-:h \
  -U efuse:r:-:h \
  2>&1 | tee /tmp/felezjoo-fuses.log
```

مقادیر مورد انتظار برای برد ۲۰MHz:

```text
lfuse = 0xFF
hfuse = 0xDE
efuse = 0xFD
```

Fuseها را فقط پس از تأیید کریستال و مدار واقعی تغییر دهید. مقدار اشتباه می‌تواند ارتباط پروگرامر را قطع کند.

## ۸. Flash و Verify

```bash
avrdude -v -c usbasp -p m328p \
  -U flash:w:manus/x3clone_final_audited.hex:i \
  -U eeprom:w:manus/x3_335_eeprom_full.hex:i \
  2>&1 | tee /tmp/felezjoo-avrdude-flash.log
```

بررسی نتیجه:

```bash
grep -nEi 'error|warning|verification|avrdude done|bytes of flash|bytes of eeprom' \
  /tmp/felezjoo-avrdude-flash.log
```

Verify جداگانه:

```bash
avrdude -v -c usbasp -p m328p \
  -U flash:v:manus/x3clone_final_audited.hex:i \
  -U eeprom:v:manus/x3_335_eeprom_full.hex:i \
  2>&1 | tee /tmp/felezjoo-avrdude-verify.log
```

نتیجه‌ی موفق باید شامل این عبارت باشد:

```text
avrdude done.  Thank you.
```

## ۹. مانیتورینگ سریال و محدودیت آن

Firmware فعلی UART یا USART فعال ندارد و در سورس از `UCSR`, `UBRR`, `UDR` یا `Serial` استفاده نشده است. بنابراین از HEX فعلی خروجی متنی روی پورت سریال انتظار نمی‌رود.

شناسایی پورت‌های احتمالی:

```bash
ls -l /dev/ttyUSB* /dev/ttyACM* 2>/dev/null
lsusb
dmesg --follow
```

دستورهای زیر فقط برای نسخه‌ای معتبرند که با Debug UART ساخته شده باشد:

```bash
screen /dev/ttyUSB0 115200
```

```bash
picocom \
  --baud 115200 \
  --databits 8 \
  --parity n \
  --stopbits 1 \
  --flow n \
  /dev/ttyUSB0
```

```bash
python3 -m serial.tools.miniterm /dev/ttyUSB0 115200 \
  2>&1 | tee /tmp/felezjoo-serial.log
```

بررسی لاگ سریال Debug:

```bash
grep -nEi 'error|fault|reset|watchdog|adc|coil|overflow|brown|timeout' \
  /tmp/felezjoo-serial.log
```

برای نسخه‌ی فعلی، بررسی عملی با LCD، اسیلوسکوپ و لاجیک آنالایزر انجام می‌شود.

## ۱۰. چک‌لیست تست سخت‌افزاری

- دستگاه ابتدا بدون هدف فلزی روشن شود.
- مرحله‌ی startup و auto-delay کامل شود.
- LCD، بک‌لایت، کلیدها و buzzer بررسی شوند.
- پیام‌های `Coil Error` و `Low Battery` بررسی شوند.
- شکل موج MOSFET و coil با اسیلوسکوپ مشاهده شود.
- پایه‌ی PB2 به‌دلیل اشتراک بین LCD و MOSFET بررسی شود.
- ولتاژ تغذیه هنگام پالس اندازه‌گیری شود.
- رفتار دستگاه با هدف فلزی ضعیف و هدف آهنی بررسی شود.
- ریست ناخواسته و افت ولتاژ ثبت شود.

## ۱۱. نکات امنیتی و محدودیت‌های Release

### اصالت فایل

HEX فایل امضاشده‌ی دیجیتال نیست. پیش از Flash، هش SHA-256 را با مقدار رسمی مقایسه کنید. نام فایل و مسیر دانلود به‌تنهایی معیار اصالت نیستند.

### EEPROM و رمز عبور

رمز عبور در EEPROM به‌صورت خام ذخیره می‌شود. هر فرد دارای دسترسی فیزیکی به EEPROM یا پروگرامر می‌تواند آن را استخراج کند. این سازوکار برای حفاظت در برابر دسترسی فیزیکی مناسب نیست.

### جدایی Flash و EEPROM

فایل Firmware و EEPROM جدا هستند. Flash کردن فقط فایل برنامه باعث می‌شود تنظیمات پیش‌فرض و layout رمز عبور کامل نباشند.

### Watchdog

Watchdog در سورس نهایی فعال نشده است. شبیه‌ساز آن را پایش می‌کند، اما reset خودکار سخت‌افزاری در firmware تضمین نشده است.

### اشتراک PB2

PB2 هم در مسیر LCD و هم درایو MOSFET استفاده می‌شود. پیش از استفاده‌ی میدانی، تحریک ناخواسته‌ی MOSFET هنگام فعالیت LCD بررسی شود.

### منطق تشخیص

FE، FERRO و اتصال ADC به `0x053D` به‌صورت کامل اثبات نشده‌اند. این بخش‌ها باید در گزارش Release به‌عنوان محدودیت شناخته‌شده ثبت شوند.

### زنجیره‌ی تأمین

Workflowهای GitHub دارای مجوز نوشتن هستند. برای Releaseهای آینده، actionها به commit ثابت pin شوند و workflow تولید Firmware از workflow تولید اسناد جدا شود.

## ۱۲. معیار پذیرش نهایی

Release زمانی پذیرفته می‌شود که همه‌ی موارد زیر برقرار باشند:

- شاخه‌ی `main` روی commit نهایی Release قرار داشته باشد و `git status` وضعیت مورد انتظار را نشان دهد.
- هش Firmware و EEPROM با مقادیر رسمی یکسان باشد.
- تست مدل مرجع ۲۵ assertion موفق داشته باشد.
- acceptance با صفر ردیف ناموفق پایان یابد.
- build بدون warning و error انجام شود.
- Verify مربوط به Flash و EEPROM موفق باشد.
- Fuseها با سخت‌افزار ۲۰MHz سازگار باشند.
- تست LCD، coil، MOSFET، تغذیه و کلیدها روی برد موفق باشد.
- گزارش تست سخت‌افزار در `release-logs/` ذخیره شود.

## ۱۳. Rollback

در صورت شکست تست سخت‌افزاری، برق برد را قطع کنید و Backup قبلی را برگردانید:

```bash
avrdude -c usbasp -p m328p \
  -U flash:w:backup_flash.hex:i \
  -U eeprom:w:backup_eeprom.hex:r
```

پس از Rollback، Verify را اجرا کنید و نتیجه را در لاگ Release ثبت کنید.
