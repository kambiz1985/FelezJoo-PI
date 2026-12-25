# بسته‌ی مستقل timing/acquisition نسخه‌ی pure clone

این پوشه گزارش‌ها، مستندات و regression test مربوط به اصلاح مدل ADC و مقایسه‌ی timing/acquisition نسخه‌ی pure clone با firmware اصلی FelezJoo x3 را نگه می‌دارد.

منبع فنی نکته‌ی sample-and-hold، توضیح مستقیم مهندس حمید در انجمن رسمی فلزجو است. نتیجه‌ی اجرا در avr8js با برچسب `SIM-MEASURED` ثبت شده و به‌عنوان اندازه‌گیری اسیلوسکوپی ادعا نمی‌شود.

فایل‌های اجرایی اصلی پروژه در مسیرهای زیر باقی می‌مانند:

```text
firmware/x3clone/sim/felezsim.js
firmware/x3clone/sim/adc_sample_hold.test.js
firmware/x3clone/ADC_SAMPLE_AND_HOLD.md
```

اجرای regression:

```bash
node firmware/x3clone/sim/adc_sample_hold.test.js
```

نتیجه‌ی مورد انتظار:

```text
ADC S/H regression: PASS (112 ADC0 starts, 98 reads)
ADSC -> S/H: 48 cycles = 2.4 us
ADSC -> result: 416 cycles = 20.8 us
S/H -> result: 18.4 us
```

HEX نهایی و EEPROM مرجع در پوشه‌ی مستقل `manus/final3/` قرار دارند.
