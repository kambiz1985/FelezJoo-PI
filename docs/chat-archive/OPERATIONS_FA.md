# لاگ عملیات جلسه (Operations Log)
**تاریخ:** ۲۶ نوامبر ۲۰۲۶ · **مخزن مبدأ:** `kambiz1985/FelezJoo-PI` · **شاخه:** `arena/c546eb35-felezjoo-pi` (از `646d667` روی `main` منشعب شده)

## ترتیب زمانی commitها در این جلسه

| زمان (UTC) | Commit | عنوان | فایل‌های کلیدی |
|---|---|---|---|
| — | `646d667` | نقطهٔ شروع شاخه (merge PR #25 روی main) | — |
| ابتدای جلسه | `bc7665d` | v17 app: دو نمای HUD دستگاه در وب‌اپ + فیلد confidence در پروتکل | `app/index.html`, `common/fj_protocol.*`, `stm32_blackpill/*`, `esp32c6_lcd/*`, `web_app.h` |
| — | `8e42772` | v17 app: GPS گوشی برای ثبت مکان اهداف (بدون اینترنت) | `app/index.html`, `web_app.h` (۶۰۹۴۸ بایت), `tools/smoke_gps.js` |
| — | `f38bb8f` | v17 docs: بازبینی نقشه رتروfit ATmega328→BlackPill — نسخه اصلاح‌شده رنگی | `docs/wiring_v17_retrofit.{png,jpg,pdf,md}`, `tools/draw_retrofit_wiring.py`, `tools/fonts/*` (Vazirmatn OFL), `wiring_v17_direct.md`, `README.md` |
| آخرین | `738959b` | v17.1 (core): فیلترهای Kalman/SpikeKill/DualSpeed + بالانس خاک فریز + Multi-Freq/GoldVoice/Tone/Volume | `common/fj_dsp.{h,cpp}`, `common/fj_protocol.{h,cpp}`, `stm32_blackpill/FelezJoo_Blackpill.ino`, `esp32c6_lcd/FelezJoo_ESP32C6_LCD.ino`, `tests/test_v17.cpp` |

## عملیات فنی انجام‌شده (به تفکیک)

### ۱) اپ وب v17 — دو نمای HUD + confidence
- اضافه شدن فیلد `confidence` به تله‌متری (STM32 → ESP32 → وب‌اپ) و دو نمای گرافیکی مرجع (هدف‌یاب با گیج/هیستوگرام و مکعب حجمی) با پنل‌های فارسی/RTL.
- اصلاح باگ‌ها: centroid وزنی در `buildVoxels()`، بازیابی `S.angleDeg` هنگام بارگذاری نقاط، شناسه تکراری، برعکس بودن fill صفحات back-face، جمع عمودی حجم ۳D، کلیپ برچسب‌ها، ریست `S.angleDeg` در `#btnClear`.
- `make test-v17` پاس.

### ۲) اپ وب v17 — GPS گوشی
- چیپ دکمهٔ GPS در هدر، `watchPosition` با خطا/timeout، سنجاق هدف (PIN) روی نقشه/بوم ۳D با عمق/کلاس/اطمینان، لیست اهداف با حذف و خروجی **GPX**، راهنمای غیرفعال‌سازی محدودیتِ مبدأ `http://192.168.4.1` (chrome flag + دو راه جایگزین)، حالت نمونهٔ نمایشی روی مبدأ غیرامن، پیام‌های فارسی.
- بدون تغییر CORS فریمور ESP32 (انتخاب صریح کاربر). `web_app.h` با `tools/gen_webheader.py` بازتولید شد؛ سرور پیش‌نمایش (`tools/mock_server.py`) روی :8080 ری‌استارت شد.

### ۳) بازبینی نقشهٔ سیم‌کشی (فایل پیوست کاربر)
- استخراج متن PDF طرح قدیمی (`PCB_Project1_schematic.pdf`) با `pypdf` در venv جداگانه (`/tmp/pdfenv`).
- مقایسهٔ نقشه پیوست با `board.h`/`hw.cpp`: ۱۰ مغایرت پینی مشخص شد (PA0/PA1/PA8/PA6/PB10/PB12–15/GP2-GP3/پتانسیومتر جاافتاده).
- رسم **تصویر رنگی اصلاح‌شده** با Pillow + arabic-reshaper + bidi و فونت آزاد Vazirmatn (دانلود از GitHub، لایسنس OFL در `tools/fonts/OFL.txt`): پنل سیم‌کشی از سوکت DIP28، جانمایی برد ۸۰×۸۰ و ماژول‌ها، ۸ تغییر لازم روی برد، راهنمای رنگ‌ها و پاورقی هشدار. خروجی PNG/JPG/PDF.
- اصلاح یک خطای مستند در `wiring_v17_direct.md` (سر پتانسیومتر 5V→3V3) و افزودن لینک در `README.md`.

### ۴) فیلترها و امکانات حرفه‌ای (در حال انجام)
- هستهٔ DSP (همان کد مشترک STM32/تست میزبان): کلاس‌های `Kalman1D`، فیلترهای `F_SPIKE_KILL` (دو فریم متوالی) و `F_DUAL_SPEED` (کانال سریع/کند تطبیقی) به‌صورت واقعی پیاده شدند؛ `GroundBalance::set_frozen` برای Tracking خاموش؛ `Config` با فیلدهای `multi_freq/tracking/search_mode/tone/volume`.
- پروتکل: `Settings.reserved` حالا در بسته‌بندی/بازکردن واقعاً کپی می‌شود (قبلاً صفر می‌ماند) + ثوابت `SETTINGS_FLAG_MULTI_FREQ/FREEZE_GB/GOLD_VOICE` + مستندسازی معنای بایت‌ها (رزرو صفر = رفتار قبلی).
- فریمور STM32: اعمال reserved روی `cfg`؛ Multi Freq با تناوب پالس بلند/کوتاه هر ۱ ثانیه (`fj_tx_apply`)؛ نگاشت Tone به فرکانس (۳۰۰+۸۰×Tone هرتز) و Volume (۰=بی‌صدا) و Gold Voice (زنگ ۱۵۶۸/۲۰۹۳ برای cls==GOLD) برای بیزر.
- ESP32: `/api/settings` حالا `flags/tone/vol/smode` را می‌پذیرد.
- تست‌های جدید میزبان اضافه شد؛ `make test-v17` پاس ✅ («v17 host tests: OK»).
- **باقی‌مانده:** لایهٔ UI (منوی حرفه‌ای در وب‌اپ با ترتیب خواسته‌شده، صفحهٔ بوت PI/3D Scan، حالت اسکنر زمین‌شناسی با ۶ گزینه: کالیبره/مگنومتر/3D Scan خودکار-دستی/Live Scan/ذخیره و انتقال/تنظیمات، پروفایل GPR12w، سؤال چیدمان صفحه اول) — هنوز پیاده نشده است.

### ۵) این بایگانی
- اسنپ‌شات کامل سورس در حالت `HEAD` (`738959b`) در `project/` این مخزن قرار گرفت (بدون `.git`).
- فایل پیوست اصلی چت (`FelezJoo_wiring_diagram.png`) در `chat/attachments/` کپی شد.

## ابزارها و محیط
- Python 3 + Pillow/arabic-reshaper/python-bidi · Node.js v22 · g++ · ImageMagick · `make test-v17` (تست‌های میزبان + چک گرامر JS اپ)
- پیش‌نمایش: `tools/mock_server.py` روی پورت ۸۰۸۰ (state زمان اجرا در محیط جلسه، در این مخزن archive نیست)
- دانلود فونت Vazirmatn v33.003 از GitHub (OFL-1.1)

## سیاست شاخه و ادغام
- تمام commitها روی `arena/c546eb35-felezjoo-pi` و push شد. هیچ چیزی روی `main` ادغام یا PR نشده است. اگر کاربر بخواهد PR/ادغام در `main` انجام شود، باید صریح اجازه بدهد.

---

## ادامهٔ جلسه — ۲۶ نوامبر ۲۰۲۶ (شاخهٔ `arena/53452026-felezjoo-pi`)

| زمان (UTC) | اقدام | نتیجه |
|---|---|---|
| ۱۴:۳۶ | ادغام PR #26 روی `main` | `2e6153f` — بایگانی چت در `docs/chat-archive/` مخزن اصلی |
| — | `git merge origin/main` روی شاخهٔ کاری | همگام‌سازی با کار قبلی (fast-forward) |
| — | تلاش مجدد ساخت `new-projeh` (gh/GraphQL/REST پس از پذیرش کاربر) | دوباره `403 Resource not accessible by integration` — توکن createRepository ندارد |
| — | تصمیم کاربر: «در مخزن قبلی قرار بده» | بایگانی در همین مخزن ماند؛ بستهٔ `/tmp/new-projeh` آمادهٔ push در آینده |
| — | **v17.2 (app):** صفحهٔ بوت ۳ حالتی + چیپ هدر + منوی حرفه‌ای (ترتیب Tone←GoldVoice←Tracking←SearchMode←MultiFreq←Scan3D) + اسلات‌های شخصی + ارسال `flags/tone/vol/smode/mode` | `app/index.html` |
| — | **v17.2 (app):** پنل Geo Scanner با ۶ گزینه (کالیبره/مگنومتر/3D دستی ۱۰×۱۰/Live Scan/کتابخانهٔ اسکن/Setting) | `app/index.html` |
| — | **v17.2 (app):** پروفایل GPR12w (گام ۲۵، عمق ۳۰۰) + سه چیدمان صفحهٔ اول | `app/index.html` |
| — | **v17.2 (fw):** `reserved[4]=mode` در ESP32 + نمایش `PI/3D/GEO` روی LCD + اسپلش بوت LCD + `Config.mode` در STM32 | `esp32c6_lcd/*.ino`, `stm32_blackpill/*.ino`, `common/fj_dsp.h`, `common/fj_protocol.h` |
| — | **تست:** `test_settings_reserved` با reserved[4]=2 و پیشفرض صفر؛ `tools/smoke_ui.js` جدید (۳۰ بررسی) به Makefile وصل شد | `tests/test_v17.cpp`, `Makefile`, `tools/smoke_ui.js` |
| — | بازتولید `web_app.h` (۱۰۰۱۴۸ بایت) + مستندسازی README_FA بخش v17.2 + این بایگانی | `esp32c6_lcd/web_app.h`, `README_FA.md`, `docs/chat-archive/*` |

**نتیجهٔ تست‌ها:** `make test-v17` — پروتکل/DSP/اسکن OK · JavaScript syntax OK · UI smoke OK ✅

### ادامه — پرسش‌های ۷ و ۸ (کامیت `a281750`)

| زمان (UTC) | اقدام | فایل/نتیجه |
|---|---|---|
| — | **پرسش ۷:** بازنویسی `drawGauge()` به میتر عقربه‌ای (مناطق رنگی، درجه‌ها، عقربهٔ فنری، OVERLOAD) + دکمهٔ «نمونه ۱ · میتر عقربه‌ای» | `app/index.html` |
| — | **پرسش ۸ (پروتکل):** `MSG_KEY=0x08` + `KEY_LEN=4` + `pack_key/unpack_key` + سند `reserved[5]` + تست roundtrip | `common/fj_protocol.*`, `tests/test_v17.cpp` |
| — | **پرسش ۸ (STM32):** `Config.lcd_menu` + نگاشت `reserved[5]` + فوروارد کلید با `MSG_KEY` (رفتار قبلی بدون LCD حفظ شد) | `common/fj_dsp.h`, `stm32_blackpill/*.ino` |
| — | **پرسش ۸ (ESP32):** منوی جدول‌محور ۱۳ گزینه‌ای + FSM ورودی (GPIO9/MSG_KEY/وب) + صفحهٔ اصلی با میتر عقربه‌ای + صفحهٔ ویرایش + همگام‌سازی دوطرفهٔ settings + `setRotation(0)` | `esp32c6_lcd/*.ino` |
| — | **رفع باگ gen_webheader:** مرزبندی تکن‌ایمن بلوک‌ها + فرار اکتال به‌جای `\xNN`؛ roundtrip بایت‌به‌بایت مچ | `tools/gen_webheader.py`, `esp32c6_lcd/web_app.h` |
| — | **سند:** README_FA بخش منوی LCD + اصلاح توضیح نمونه ۱؛ بایگانی پرسش‌های ۷ و ۸ | `README_FA.md`, `docs/chat-archive/*` |
| — | **تست:** `make test-v17` سبز (پروتکل/DSP/اسکن + JS + UI smoke) · `make test` سبز (11/11) · سینتکس کامل ESP32 با `g++ -fsyntax-only` روی stubهای Arduino پاس | — |
