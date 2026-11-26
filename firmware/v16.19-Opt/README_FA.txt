FelezJoo PI — v16.19P / Optimized
=================================

این پوشه خروجی کار روی نسخهٔ **v16.19** است (طبق تصحیح کاربر؛ ربطی به v16.9 ندارد).
سورس مرجع دستنخورده در `firmware/v16.19/FelezJoo_v16.19.ino` باقی مانده است.

فایلها
------
  FelezJoo_v16.19_Opt.ino              سورس بهینهشدهٔ فول + دمو100 (یک سورس، دو بیلد)
  FelezJoo_v16.19P_Full.hex            HEX نسخهٔ فول، 32598 بایت فلش (99.5%)
  FelezJoo_v16.19P_Full.elf            ELF متناظر (برای avr-nm / شبیهساز)
  FelezJoo_v16.19P_Demo100.hex         HEX دمو100، 31156 بایت فلش (95.1%)
  FelezJoo_v16.19P_Demo100.elf         ELF متناظر
  FelezJoo_v16.19P_Demo100.eep         نشانگر نصب EEPROM; حتماً همراه HEX دمو پروگرام شود
  baseline_v16.19_Full.hex/.elf        بیلد اورجینال v16.19 برای مقایسه (32864 بایت > 32768)
  symbols_*.json                       نقشهٔ آدرس توابع/متغیرها برای avr8js
  size_summary.json                    خلاصهٔ avr-size و تعداد بایتهای HEX
  sim_results.json                     نتایج شبیهسازی دستورالعملی و تستهای کارایی

ساخت
----
  make hex                # build/FelezJoo_v16.19P_Full.hex
  make demo               # build/FelezJoo_v16.19P_Demo100.hex
  make all-hex            # فول + 12V + دمو + Diag + بررسی سقف فلش
  make test-opt           # تست هاست فول 41، دمو 262 (جمعاً بدون خطا)
  make opt-artifacts      # بازتولید همهٔ فایلهای دائمی این پوشه
  make sim-opt            # اجرای avr8js و بازتولید sim_results.json

فلگ بیلد دمو:
  -DPOWER_LIMIT=100 -DDBG_SCREEN=0 -DDEMO_MIN_UI=1
  DBG_SCREEN/دیباگ حذف شده است؛ DEMO_MIN_UI فقط صفحات صرفاً نمایشی را حذف میکند.
  هستهٔ DSP، ID/FE، کالیبره، Auto Delay و مدل عمق تغییر نکرده است.

پروگرام ATmega328P @20MHz (بدون بوتلودر)
------------------------------------------
فول:
  avrdude -c usbasp -p m328p \
    -U flash:w:FelezJoo_v16.19P_Full.hex:i \
    -U lfuse:w:0xF7:m -U hfuse:w:0xD9:m -U efuse:w:0xFC:m

دمو100 (ترتیب مهم است):
  avrdude -c usbasp -p m328p -e \
    -U flash:w:FelezJoo_v16.19P_Demo100.hex:i \
    -U eeprom:w:FelezJoo_v16.19P_Demo100.eep:i \
    -U lfuse:w:0xF7:m -U hfuse:w:0xD9:m -U efuse:w:0xFC:m \
    -U lock:w:0xFC:m

  Low=0xF7 مخصوص ATmega328P/328 non-PB با کریستال خارجی است؛ 0xFF فقط برای ATmega328PB.
  HFUSE=0xD9 یعنی EESAVE خاموش: Chip Erase هنگام پروگرام مجدد EEPROM را هم پاک میکند.
  Lock=0xFC یعنی LB2/LB1=0: خواندن/نوشتن EEPROM با پروگرامر خارجی بدون Chip Erase بسته است،
  ولی فیرمور همچنان میتواند داخل EEPROM سهمیهٔ دمو را بنویسد.

قفل دمو100
----------
  * ۱۰۰ بار روشن شدن «یا» ۱۰۰ ساعت کار (هرکدام زودتر تمام شود).
  * دو کپی A/B در EEPROM آدرس ۷۶۸/۷۸۴، CRC16 + مکمل، شمارندهٔ seq و high-water mark در ۹۵۲.
  * نشانگر نصب 0x5A3C در آدرس ۹۵۰ فقط توسط فایل .eep هنگام پروگرام نوشته میشود؛
    فیرمور آن را بعد از اولین بوت صفر میکند و دیگر مجوز تازهای صادر نمیکند.
  * Factory Reset / منو / کلیدها / پاک کردن صرف EEPROM / دستکاری رکورد / بازگردانی
    رکورد قدیمی => قفل دائم fail-closed.
  * هنگام قفل: TX، صدا و تایمرها خاموش، پیام «DEMO EXPIRED / REPROGRAM IC»،
    حلقهٔ بینهایت. تنها راه بازگشت: درآوردن آیسی، Chip Erase، پروگرام مجدد فلش + .eep.

تستها و گزارش
--------------
  make test       => اورجینال 35، فول 41، دمو 262، Pico 10/11، بدون شکست
  make sim-opt    => شبیهساز دستورالعملی avr8js 0.21.1 روی HEX واقعی هر سه بیلد
  گزارش کامل فارسی: ../../docs/FelezJoo_v16.19_Opt_Report_FA.md

هشدار صادقانه: نتایج بهبود عمق/تفکیک/نویز از تستهای هاست و شبیهساز دستورالعملی
با سیگنالهای مصنوعی بهدست آمدهاند؛ تست میدانی با کویل، خاک واقعی و PCB همچنان
برای تأیید نهایی لازم است.
