# گام ۹.۳a-۱۵ — دیفرانسیل EEPROM (هر دو EEPROM اصلی)

## نتایج
| آزمون | FULL | DEMO | لاگ |
|---|---|---|---|
| بوت ‎۱۲s‏ (`probe_eecmp`) | ‏۰/۱۰۲۴ | ‏۰/۱۰۲۴ | `step15_eecmp_full.log`, `step15_eecmp_demo.log` |
| ویرایش منو (`probe_menuedit2`): Ground، Volume، Tone | ‏۰ | ‏۰ | `step15_menuedit.log` |
| نوشتن‌های EEPROM در ‎۹۵s‏ (`probe_eew`) | هر دو: ۳ نوشتن بوت (marker)، یکی در ‎4759/4758ms | عیناً همان | `step15_eew_full95.log`, `step15_eew_demo95.log` |
| power-cycle با EEPROM مشترک (`probe_eepower`) | ویرایش Freq/Volume/Ground → تبادل EEPROM دو تصویر → بوت مجدد: ‏۰ اختلاف، status یکی (`F212`) | ‏۰ اختلاف (`F212`، ‏P170) | `step15_eepower2.log` |

## اختلاف قدیمی Delay در خروج منو (+24 کلون / +22 اوراکل)
دیگر وجود ندارد: با یک پله هر دو `11 (+22)` و status ‏`D22`، با دو پله هر
دو `11 (+24)` و ‏`D24` (`probe_menuexit.js`، لاگ `step15_menuexit.log`).
منشأ قبلی (مخلوط‌شدن Delay ویرایش‌شده با delay اندازه‌گیری‌شده) در گام ۱۲
رفع شده بود.

## اصلاح تایم‌لاین خروج (rebalance)
کلون status را ۷۰ms زودتر و Balancing را یک فریم دیرتر از اوراکل چاپ
می‌کرد (۸۷۰ در برابر ۹۴۰ms). حالا status داخل اولین فریم baseline،
بلافاصله قبل از Balancing چاپ می‌شود: هر دو در ‎۸۷۰/۸۷۵ms یکی شدند
(شبکهٔ نمونه‌برداری پروب ۵ms است). `cmp_menu` و `cmp_keys_120ms` بدون
اختلاف ماندند. لاگ: `step15_menuexit2.log`.

## نکتهٔ فاز کلید
در نگه‌داشتن طولانی RIGHT روی ردیف Frequency (پلهٔ ‎۱۴ms)، تعداد پله‌ها
به فاز نمونه‌برداری حساس است (همان `probe_repeat` ‏۷۶/۷۲)؛ با polling
روی LCD (`probe_eepower`) هر دو تصویر دقیقاً روی یک مقدار می‌ایستند و
EEPROM یکی می‌شود. این اختلاف منطق ذخیره‌سازی نیست.

نتیجه: EEPROM در همهٔ سناریوها برای **هر دو** EEPROM اصلی بایت‌به‌بایت
یکسان است؛ گام ۱۵ بسته شد.
