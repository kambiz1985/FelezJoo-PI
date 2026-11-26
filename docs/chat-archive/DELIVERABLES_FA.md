# فهرست فایل‌های تحویل‌داده‌شده در این جلسه

## وب‌اپ و پیش‌نمایش
| فایل | توضیح |
|---|---|
| `firmware/v17.0/app/index.html` | اپ تک‌فایلی کنترل دستگاه (HUDs مرجع، GPS گوشی، چیپ‌ها/تنظیمات حرفه‌ای — بخش منوی v17.1 در حال تکمیل) |
| `firmware/v17.0/esp32c6_lcd/web_app.h` | نسخهٔ داخلی اپ برای فلش ESP32 (بازتولیدشده؛ ۶۰۹۴۸ بایت پس از GPS) |
| `firmware/v17.0/tools/smoke_gps.js` | تست دود GPS (۳ سناریو) |
| `firmware/v17.0/tools/gen_webheader.py` | بازتولید `web_app.h` از `index.html` |
| `firmware/v17.0/tools/mock_server.py` | سرور پیش‌نمایش زنده (پورت ۸۰۸۰) |

## مستندات و نقشه‌های رنگی
| فایل | توضیح |
|---|---|
| `firmware/v17.0/docs/wiring_v17_retrofit.png` / `.jpg` / `.pdf` | **نقشهٔ رنگی اصلاح‌شدهٔ رتروفیت** روی سبک نقشهٔ پیوست کاربر |
| `firmware/v17.0/docs/wiring_v17_retrofit.md` | نقد کامل جدول‌بندی‌شده + پین‌های نهایی + هشدارها |
| `firmware/v17.0/docs/wiring_v17_direct.md` | اصلاح سر پتانسیومتر 5V→3V3 + جدول پین‌های v17 |
| `firmware/v17.0/docs/wiring_v17_breadboard.*` | (از قبل موجود) نقشهٔ نانوبورد |
| `firmware/v17.0/README_FA.md` / `README.md` | لینک‌های نقشهٔ جدید اضافه شد |

## فریمور و هستهٔ DSP (v17.1)
| فایل | توضیح |
|---|---|
| `firmware/v17.0/common/fj_dsp.h` / `fj_dsp.cpp` | `Kalman1D`، `F_SPIKE_KILL`، `F_DUAL_SPEED`، `GroundBalance::set_frozen`، فیلدهای Config جدید |
| `firmware/v17.0/common/fj_protocol.h` / `fj_protocol.cpp` | بایت‌های reserved تله‌متری/تنظیمات + `SETTINGS_FLAG_*` + roundtrip واقعی reserved در Settings |
| `firmware/v17.0/stm32_blackpill/FelezJoo_Blackpill.ino` | نگاشت reserved→cfg؛ تناوب پالس Multi-Freq؛ Tone/Volume/Gold Voice بیزر |
| `firmware/v17.0/esp32c6_lcd/FelezJoo_ESP32C6_LCD.ino` | پذیرش `flags/tone/vol/smode` در `/api/settings` (+ CORS همچنان غیرفعال) |
| `firmware/v17.0/tests/test_v17.cpp` | تست‌های جدید میزبان (reserved/Kalman/SpikeKill/Freeze) — `make test-v17` پاس |

## ابزارها و فونت‌ها
| فایل | توضیح |
|---|---|
| `firmware/v17.0/tools/draw_retrofit_wiring.py` | مولد نقشهٔ رنگی اصلاح‌شده (Pillow) |
| `firmware/v17.0/tools/fonts/Vazirmatn-*.ttf` + `OFL.txt` | فونت آزاد وزیرمتن برای رندر متن فارسی |

## بایگانی این مخزن
| فایل | توضیح |
|---|---|
| `chat/CHAT_FA.md` | پرسش/پاسخ کامل این چت |
| `chat/OPERATIONS_FA.md` | لاگ عملیات و commitها |
| `chat/DELIVERABLES_FA.md` | همین فهرست |
| `chat/attachments/FelezJoo_wiring_diagram.png` | نقشهٔ پیوست کاربر (مرجع نقد) |
| `project/` | اسنپ‌شات کامل سورس در حالت `HEAD` شاخهٔ `arena/c546eb35-felezjoo-pi` (commit `738959b`) |

---

## فایل‌های جلسهٔ ادامه (v17.2 — UI)

| فایل | توضیح |
|---|---|
| `firmware/v17.0/app/index.html` | صفحهٔ بوت ۳ حالتی، منوی حرفه‌ای با ترتیب استاندارد + اسلات شخصی، پنل Geo Scanner (۶ گزینه)، پروفایل GPR12w، سه چیدمان صفحهٔ اول |
| `firmware/v17.0/tools/smoke_ui.js` | تست دود UI بدون مرورگر (۳۰ بررسی رفتاری) — داخل `make test-v17` |
| `firmware/v17.0/esp32c6_lcd/web_app.h` | بازتولیدشده از اپ (۱۰۰۱۴۸ بایت HTML) |
| `firmware/v17.0/esp32c6_lcd/FelezJoo_ESP32C6_LCD.ino` | پذیرش `mode` در settings + نمایش PI/3D/GEO روی LCD + اسپلش انتخاب حالت |
| `firmware/v17.0/stm32_blackpill/FelezJoo_Blackpill.ino` | نگاشت `reserved[4] → cfg.mode` |
| `firmware/v17.0/common/fj_dsp.h` | فیلد `Config.mode` |
| `firmware/v17.0/common/fj_protocol.h` | مستندسازی `reserved[4] = device mode` |
| `firmware/v17.0/tests/test_v17.cpp` | roundtrip reserved[4] + پیش‌فرض صفر (سازگاری معکوس) |
| `firmware/v17.0/README_FA.md` | بخش «حالت‌ها، منوی حرفه‌ای و اسکنر زمین‌شناسی (v17.2)» |
| `Makefile` | اجرای smoke_ui در test-v17 |
