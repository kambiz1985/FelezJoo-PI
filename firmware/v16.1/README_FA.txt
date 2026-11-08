FelezJoo PI v16.1 - برد FLEZJOO5 - ATmega328P @ 20MHz
فیوزها: Low=F7  High=D9  Ext=FC  (EESAVE خاموش باشد تا Chip Erase قفل دمو را پاک کند)
فقط با پروگرامر (بدون بوت‌لودر).

تغییرات نسبت به v16.0:
- بالانس: خطای کاذب "Coil Error" برطرف شد. قبلاً اگر حتی یک نمونه ADC در یکی از 39 مرحله
  اندازه‌گیری Auto Delay اشباع می‌شد (نویز، حرکت کویل، فلز نزدیک)، کل اندازه‌گیری رد و کویل
  "ناشناخته" اعلام می‌شد. حالا هر مرحله میانگین 2 فریم است، فریم با اشباع جزئی پذیرفته می‌شود،
  آستانه با نویز تطبیق می‌یابد و تا 3 بار تکرار می‌شود. Coil Error فقط وقتی کویل واقعاً سیگنال ندارد.
  اگر سیگنال ناپایدار باشد، پیام "Signal unstable" می‌آید و Delay قبلی حفظ می‌شود.
- Integ.W به منو اضافه شد و دیگر با Gold Sense خودکار عوض نمی‌شود (10..200us).
- Iron Gate قابل تنظیم شد (50..250، پیش‌فرض 150). Soil Type دیگر آن را تغییر نمی‌دهد.
- NS List: هر هدف Not Sense را جداگانه می‌بینید و حذف می‌کنید (UP/DOWN انتخاب، OK حذف).
- Audio Mode: Normal / Gold SP / Silent (جای Audio Gold قبلی؛ Silent فقط صفحه، هشدار Overload می‌ماند).
- Void Search کاملاً غیرفعال شد (صدای بم حفره حذف شد).
- Sensitivity در منو نیست؛ در صفحه جستجو با LEFT/RIGHT تنظیم می‌شود.
- EEPROM نسخه 26: کالیبره‌ها (Gold Cal، Not Sense، Depth Cal) حفظ می‌شوند؛ Iron Gate روی 150 می‌رود.

منو (22 گزینه): Auto, Frequency, Pulse Width, Delay, Ground, Speed, Soil Type, Hot Soil,
Integ.W, Iron Gate, Audio Mode, Gold Sense, Gold Cal, Not Sense, NS List, Clear NS,
Tone, Volume, Depth Cal, BackLight, Contrast, Factory Rst

فقط در شبیه‌ساز (simavr) تست شده؛ روی برد و کویل واقعی تست نشده است.
