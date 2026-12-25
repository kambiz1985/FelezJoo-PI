# گزارش فنی مقایسه‌ی timing نسخه‌ی clone با FelezJoo x3

**نسخه‌ی بررسی‌شده:** pure timing/acquisition clone پس از commit `706625d`
**مرجع:** firmware رسمی `x3_335_firmware_full.hex` با EEPROM رسمی `x3_335_eeprom_full.hex`
**محیط اجرا:** avr8js، شبیه‌ساز `firmware/x3clone/sim/felezsim.js`
**تاریخ گزارش:** ۲۵ دسامبر ۲۰۲۶

## نتیجه‌ی اجرایی

نسخه‌ی pure clone در بخش timing و acquisition با مرجع x3 انطباق بالایی دارد. pulse width فقط `0.05µs` اختلاف دارد. فاصله‌ی نمونه‌ی اول و دوم دقیقاً برابر ثبت شده است. محدوده‌ی turn-off تا sample اول یکسان است. frame period با اختلاف `0.30µs` اندازه‌گیری شده است. منوی دستگاه نیز در هر ۱۳ ردیف یکسان است.

کدهای classifier، محاسبه‌ی `ID`، تبدیل FE و ruleهای FE/NON-FE در این نسخه عمداً حذف شده‌اند. این گزارش عملکرد classifier را ارزیابی نمی‌کند.

## دامنه‌ی مقایسه

مقایسه روی این بخش‌ها انجام شده است:

- زمان روشن و خاموش شدن پالس TX؛
- فاصله‌ی شروع تبدیل‌های ADC؛
- فاصله‌ی turn-off تا sample اول؛
- frame period؛
- تعداد sampleها در هر pulse؛
- مسیر acquisition شامل ۱۴ phase و ۷ conversion؛
- منوی ۱۳ ردیفی؛
- build و اندازه‌ی firmware pure clone.

مقایسه‌ی عدد `ID`، مقدار FE، کلاس `FE/NON-FE` و مسیر آهن در این گزارش انجام نشده است، چون classifier additions در commit `706625d` حذف شده‌اند.

## نتایج timing در acceptance مشترک

این اعداد از اجرای زیر به‌دست آمده‌اند:

```bash
cd /home/ubuntu/FelezJoo-PI
node firmware/x3clone/sim/acceptance.js
```

| شاخص | original x3 | pure clone | اختلاف clone - original | نتیجه |
|---|---:|---:|---:|---|
| pulse width | 159.95µs | 160.00µs | +0.05µs | منطبق |
| sample 1 → sample 2 | 21.40µs | 21.40µs | 0.00µs | دقیقاً منطبق |
| frame period | 4995.60µs | 4995.90µs | +0.30µs | منطبق |
| turn-off → sample 1، حداقل | 10.75µs | 10.75µs | 0.00µs | منطبق |
| turn-off → sample 1، حداکثر | 31.55µs | 31.55µs | 0.00µs | منطبق |
| تعداد ردیف‌های منو | 13 | 13 | 0 | دقیقاً منطبق |

مقادیر frame period و pulse در این جدول از acceptance مستقیم original x3 و clone تولید شده‌اند. acceptance مستقل مرجع reconstruction، که برای بررسی listing و timing core استفاده می‌شود، یک تست جداگانه است.

## acquisition و ترتیب نمونه‌برداری

در مسیر مرجع x3، acquisition از ۱۴ phase تشکیل می‌شود. هر phase شامل ۷ تبدیل ADC است. جدول خام شامل ۹۸ مقدار ۱۶بیتی است:

```text
14 phase × 7 sample = 98 sample
```

چیدمان جدول به شکل زیر است:

```text
tbl[phase + 14*k]
```

در pure clone همین ساختار زمانی و acquisition حفظ شده است. نمونه‌برداری در هر phase بعد از pulse و blanking مربوط به همان phase انجام می‌شود. phaseهای بعدی با گام timing ثابت اجرا می‌شوند.

پارامترهای مهم مسیر acquisition:

| پارامتر | مقدار مرجع |
|---|---:|
| تعداد phase | 14 |
| تعداد conversion در هر phase | 7 |
| تعداد sample در هر frame | 98 |
| گام blanking بین phaseها | 32 cycle، معادل 1.60µs در 20MHz |
| ADC mode | single conversion، polling روی ADSC |
| ترتیب خواندن ADC | ADCL سپس ADCH |
| فرکانس CPU | 20MHz |

## اجزای پیاده‌سازی timing در clone

### pulse و TX

پایه‌ی TX مطابق ترتیب مرجع کنترل می‌شود:

```text
TX on
pulse delay
TX off
blanking
ADC conversions
```

عرض pulse در acceptance برابر `160.00µs` ثبت شده است و نسبت به original فقط `0.05µs` اختلاف دارد.

### phase blanking

تابع `phaseSteps()` برای بازتولید گام‌های phase استفاده می‌شود. هر گام برابر ۳۲ cycle است:

```text
32 cycle / 20MHz = 1.60µs
```

این گام باعث می‌شود sample اول هر phase در همان بازه‌ی زمانی مرجع قرار بگیرد.

### ADC

ADC به‌صورت single conversion اجرا می‌شود. برای هر conversion، ADSC set و سپس تا clear شدن آن poll می‌شود. ترتیب خواندن رجیسترها نیز با مرجع حفظ شده است:

```text
ADCL
ADCH
```

### frame period

frame period کل pure clone برابر `4995.90µs` و مقدار مرجع برابر `4995.60µs` است. اختلاف `0.30µs` در acceptance ثبت شد.

## نتایج منوی دستگاه

تست menu walk هر ۱۳ ردیف را بین original و clone مقایسه می‌کند:

```text
menu rows identical: 13/13
```

این مقایسه شامل متن ردیف‌ها، ترتیب گزینه‌ها و مقادیر خوانده‌شده در مسیر menu است.

## تست مستقل firmware مرجع

اسکریپت مرجع زیر نیز با موفقیت اجرا شد:

```bash
cd /home/ubuntu/FelezJoo-PI/firmware/x3clone/x3_reference
bash ./acceptance.sh
```

نتیجه:

```text
ACCEPTANCE: PASS (0 failing rows)
```

اعداد این تست برای reconstruction مستقل listing به‌صورت زیر گزارش شد:

| شاخص | x3 اصلی | x3 reference reconstruction | اختلاف |
|---|---:|---:|---:|
| pulse width | 199.900µs | 200.250µs | +0.350µs |
| turn-off → sample 1، میانگین | 13.950µs | 14.775µs | +0.825µs |
| turn-off → sample 1، حداقل | 4.350µs | 4.700µs | +0.350µs |
| sample 1 → sample 2 | 21.600µs | 22.343µs | +0.743µs |
| pulse period | 14281.300µs | 14281.200µs | -0.100µs |
| samples per pulse | 7.0 | 7.0 | برابر |

تمام ردیف‌های این acceptance در محدوده‌ی `±1µs` قرار گرفتند.

## build pure clone

build از مسیر زیر انجام شد:

```bash
cd /home/ubuntu/FelezJoo-PI/firmware/x3clone
make clean
make hex
```

خروجی build:

```text
Program: 8696 bytes
Data:    355 bytes
```

کامپایل یک warning برای تابع قدیمی `lcdI()` که در pure clone استفاده نمی‌شود گزارش کرد. این warning مانع تولید HEX یا اجرای تست‌ها نشد.

## اصلاح مدل ADC بر اساس توضیح مهندس حمید

در جست‌وجوی انجمن رسمی فلزجو، مهندس حمید توضیح داده است که در ATmega328P
مقدار آنالوگ در حدود ۱٫۵ کلاک ADC پس از set شدن `ADSC` در خازن
sample-and-hold ثبت می‌شود؛ ۱۳ کلاک ADC زمان کل تبدیل است و فقط مقدار ذخیره‌شده
را به عدد دیجیتال تبدیل می‌کند. بنابراین مقدار خروجی conversion نباید به ولتاژ
لحظه‌ی پایان ۱۳ کلاک نسبت داده شود.

برای ADC با prescaler برابر `/32` و CPU برابر 20MHz:

| رویداد | مقدار |
|---|---:|
| `ADSC → sample-and-hold` | 48 cycle = 2.4µs |
| `ADSC → conversion complete` | 416 cycle = 20.8µs |
| فاصله‌ی sample-and-hold تا completion | 18.4µs |

مدل فعلی `felezsim.js` این aperture را در چرخه‌ی واقعی شبیه‌ساز اعمال می‌کند.
تست مستقل زیر روی firmware اصلی x3 اجرا شد و موفق بود:

```bash
node firmware/x3clone/sim/adc_sample_hold.test.js
```

خروجی آخرین اجرا:

```text
ADC S/H regression: PASS (112 ADC0 starts, 98 reads)
ADSC -> S/H: 48 cycles = 2.4 us
ADSC -> result: 416 cycles = 20.8 us
S/H -> result: 18.4 us
```

این نتیجه `SIM-MEASURED` و مبتنی بر توضیح طراح اصلی است، نه اندازه‌گیری
اسیلوسکوپی. همچنین این یافته مشخصاً خطای شناخته‌شده‌ی مدل ADC در Proteus را
توصیف می‌کند و نباید بدون آزمون مستقل به avr8js تعمیم داده شود.

## تست‌های اجراشده

| تست | نتیجه |
|---|---|
| `make test-all` از ریشه | `4228 passed, 0 failed` |
| timing verification | `ALL CHECKS PASSED` |
| `refmodel.test.js` | 25 assertion موفق |
| `classifier20.test.js` | موفق؛ مدل مستقل، خارج از firmware pure clone |
| `adc_sample_hold.test.js` | 112 شروع ADC0 و 98 خواندن، موفق |
| `acceptance.js` | timing و menu موفق |
| `x3_reference/acceptance.sh` | `0 failing rows` |

## مرز عملکرد نسخه‌ی pure clone

این نسخه برای بازتولید timing، acquisition و menu نگه داشته شده است. مسیرهای زیر در firmware آن وجود ندارند یا به‌عنوان منبع عملکردی استفاده نمی‌شوند:

- `isqrt32()` برای محاسبه‌ی classifier؛
- `windowSq()`؛
- `computeId()`؛
- محاسبه‌ی empirical FE؛
- band تجربی FE/NON-FE؛
- نمایش classifier افزوده‌شده.

به همین دلیل، برابر بودن timing و acquisition نباید به‌عنوان برابر بودن خروجی `ID` یا FE تفسیر شود. این دو بخش در یک مرحله‌ی جداگانه و با pipeline معتبر original قابل بررسی هستند.

## فایل‌ها و دستورات بازتولید

فایل‌های اصلی آزمون:

```text
firmware/x3clone/x3clone.ino
firmware/x3clone/Makefile
firmware/x3clone/sim/felezsim.js
firmware/x3clone/sim/adc_sample_hold.test.js
firmware/x3clone/sim/acceptance.js
firmware/x3clone/x3_reference/x3_annotated.lst
firmware/x3clone/x3_reference/acceptance.sh
firmware/x3clone/x3_reference/x3_335_firmware_full.hex
firmware/x3fix/x3_reference/eeprom_x3_335_full.eep
```

دستورهای کامل:

```bash
cd /home/ubuntu/FelezJoo-PI/firmware/x3clone
make clean && make hex

cd /home/ubuntu/FelezJoo-PI
make test-all
node firmware/x3clone/sim/refmodel.test.js
node firmware/x3clone/sim/adc_sample_hold.test.js
node firmware/x3clone/sim/acceptance.js

cd /home/ubuntu/FelezJoo-PI/firmware/x3clone/x3_reference
bash ./acceptance.sh
```

## وضعیت release

نسخه‌ی pure timing clone در commit زیر قرار دارد:

```text
706625d revert: remove classifier additions, restore pure timing clone
```

این commit به `origin/main` push شده است.
