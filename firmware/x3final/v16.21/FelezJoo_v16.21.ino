/* =====================================================================
 *  FelezJoo PI  —  v16.19P / Optimized  (طرح پایه: مهندس حمید)
 *
 *  v16.19P — نسخهٔ بهینه‌شدهٔ ATmega328P (همان سختافزار v16.19، سورس کاملاً بازبینی‌شده)
 *   - رفع باگ سرریز فلش: بیلد Full اورجینال 32864 بایت > 32768 بایت بود (make hex fail).
 *   - رفع رقابت seqlock در frame_get()/et_get_ex()/battery_poll() (قاب پارهای / ID نادرست).
 *   - بالانس خاک LMS برای تکتک تپها (حذف مؤلفهٔ مشترک خاک/هام، بدون تقسیم 64 بیتی).
 *   - تأیید 2 فریمهای + آستانهٔ CFAR پایینتر => هدفهای عمیقتر با نرخ آلارم کاذب کمتر.
 *   - تفکیک: ID میانهای، ترکیب FE با انحنای منحنی ET، پنجرهٔ طلای باریکتر و منطقیتر.
 *   - حذف کامل کدهای صرفاً نمایشی/مرده (CGRAM پویا، اسپلش بوت، شمارنده عبور، صفحه دیباگ،
 *     مسیرهای MF/DUAL_SPEED/BUMP_GUARD که هرگز کامپایل نمیشدند) => فلش و RAM آزاد.
 *   - Demo100: 100 بار روشن شدن «یا» 100 ساعت کار (هرکدام زودتر تمام شود)، مجوز ضددستکاری
 *     در EEPROM با دو کپی A/B + CRC16 + مکمل + شمارندهٔ یکنواخت + high-water mark؛
 *     نشانگر نصب فقط همراه فایل .eep هنگام پروگرام نوشته میشود. پاک کردن صرف EEPROM،
 *    Factory Reset، منو و کلیدها نمیتوانند مجوز تازه بسازند. با EESAVE خاموش و قفل
 *    Lock Bits (LB2/LB1=0) تنها Chip Erase + پروگرام مجدد فلش/EEPROM آیسی راه بازگشت است.
 *
 *  مستندات کامل: docs/FelezJoo_v16.19_Opt_Report_FA.md
 *
 *  v16.20 (نسبت به v16.19P) — تکمیل بالانس کویل، سرعت، تفکیک آهن و عمق:
 *   1) «عدم ثبات / بلند کردن کویل»: پنجرهٔ بالانس کویل اضافه شد. پلهٔ تخت/یکنواخت کویل
 *      با شرط `|t0 - t3| * 5 <= |t0|` (اختلاف <= 20%) شناسایی می‌شود تا فلزات بزرگ/کند
 *      (نقره/شمش طلا با tau=80..100us و افت >= 35%) کور نشوند. در پنجره فقط مؤلفهٔ مشترک
 *      تپ‌ها جذب خط مبنا می‌شود، LMS در 12 فریم اول (~240..400ms) با گام 8 برابر قفل سریع
 *      می‌شود، `nf_learn` هنگام حرکت منجمد و در نشست (`s_lift_mv=0`) با شیفت 3 جمع می‌شود.
 *   2) سرعت/تفکیک/عمق: جداول پاسخ سریع‌تر (`k_speed_lp`/`k_speed_stable`)، شمارنده‌های
 *      فریم `uint8_t` (صرفه‌جویی فلش)، تفکیک آهن تیزتر (`IRON_GATE_TOP=260`، `STEP=5`،
 *      `iron_gate>=110` در حداکثر تنظیم، `IRON_VISC_MIN=35`) و آستانهٔ CFAR عمیق‌تر
 *      (`base=2`, ضریب نویز `10`).
 *   3) انتگرال‌گیر: پنجرهٔ میکروثانیه‌ای (Integ.W، پیش‌فرض 44us) حفظ و محدودهٔ 10..200us
 *      در هر بوت اعتبارسنجی می‌شود. EEPROM_VERSION=34 (سازگار با 31..33).
 *
 *  v16.19 (نسبت به v16.18) — رفع باگ‌های بحرانی و بهینه‌سازی:
 *   - Auto Delay: منحنی‌های اشباع‌شده در 4us دیگر توسط et_get رد نمی‌شوند (بیت اشباع ET_SAT_BIT
 *     جدا از مقدار خام 10 بیتی ذخیره می‌شود)؛ تشخیص صحیح خروج از اشباع و تفکیک اشباع کامل از قطعی کویل
 *   - Overload تک‌نمونه‌ای: تعداد نمونه‌های معتبر هر تپ جدا نگه داشته می‌شود تا یک پالس نویز باعث
 *     Overload کل فریم نشود
 *   - رفع سرریز بافر LCD (l[17]) در صفحه دیباگ 2، خطای Depth Cal و نمایش NON-FE بالای +99
 *   - نمایش کلمه GOLD در خط اول هنگام تشخیص طلا؛ تفکیک صوتی Gold Sense ON از ALL؛
 *     جلوگیری از محو شدن صدای دوصدایی طلا در Tone 11 و 12 توسط فیلتر VCO
 *   - افزودن تبدیل تخلیه ADC پس از خواندن باتری در وقفه و صفر کردن صریح ADCSRB
 *   - رفع سرریز TCNT2+1==0 در وقفه صدا (Timer2) و به‌روزرسانی ولوم در فرکانس ثابت
 *   - پاکسازی کامل وضعیت در detect_reset/dsp_reset؛ امکان تنظیم BAT_LOW_DV در کامپایل (-DBAT_LOW_DV=105)
 *   - حذف متغیرها و کدهای بلااستفاده برای افزایش فضای آزاد فلش
 *
 *  v16.18 (نسبت به v16.17):
 *   - صدا مثل اورجینال (اندازه‌گیری از HEX v3.23 در شبیه‌ساز): Tone 8 (پیش‌فرض اورجینال) سه‌صدایی
 *     1221/610/305Hz با پسماند؛ Tone 9 VCO نزولی؛ Tone 10 VCO صعودی؛ صدا دیگر به کلاس/ID نمی‌پرد
 *   - Tone 11 و 12 برای طلایابی: 11 = زیر/بم بر اساس ID (طلای ریز زیر)، 12 = VCO حساس به سیگنال ضعیف؛
 *     طلا در هر دو دوصدایی؛ تون ذخیره‌شده 5 (پیش‌فرض قبلی) یک بار به 8 تغییر می‌کند (EEPROM_VERSION=33)
 *   - Iron Reject: صدای آهن تا 3 فریم غیرآهنی پشت‌سرهم قطع می‌ماند (بدون بوق تکه‌تکه)؛
 *     طلای کالیبره فقط تا Gate+20 مستثنی؛ FE از سیگنال ضعیف‌تر (FE_MIN_Q6 128=>64)؛
 *     عدد FE/NON-FE حالا نسبت به Iron Gate است (منفی = ناحیه آهن، مثل اورجینال)
 *   - منو از آخرین گزینه باز می‌شود
 *
 *  v16.17 (نسبت به v16.16):
 *   - ID پشتیبان از نسبت افت تپ 0 و 1 (16us): اگر منحنی ET به ID نرسد، بالای نمودار خالی نمی‌ماند
 *   - قله منحنی ET تا 16us بعد از Delay پذیرفته می‌شود (قبلاً 10us)
 *   - فیلترهای اضافه حذف شد: Bump Guard (آستانه را هنگام رسیدن هدف بالا می‌برد) و میانه 3 فریمی در Speed 6..10 (یک فریم تأخیر)
 *   - صفحه دیباگ: N با دقت 4 برابر (s_nf>>2) تا تغییر نویز دیده شود
 *  v16.16 (نسبت به v16.15):
 *   - نمونه‌برداری: ADC در حالت Free-Running، 13 فاز مثل اورجینال (فاصله دقیق 20.8us، فریم 65ms به‌جای 75ms)
 *   - ID از 2 برابر آستانه؛ ID/FE/نوع و عمق هدف زنده روی خط اول؛ صفحه با هدف جدید فوراً به‌روز می‌شود
 *   - Iron Gate پیش‌فرض 14؛ آهن بدون ID هم از Fe بی‌صدا می‌شود؛ طلای کالیبره قبل از Iron Gate
 *   - Audio Mode از منو حذف شد؛ Auto قبل از پمپ 5 ثانیه شمارش معکوس «Coil to ground» دارد
 *
 *  v16.12 (نسبت به v16.11) — میتر و نمایش جدید + اصلاحات بررسی:
 *   - میتر: مربع توپر برای همه اهداف و حفره و سنس؛ ستاره توپر فقط برای طلا (Gold Sense فعال)
 *   - عدد سنس علامت‌دار است؛ برای حفره منفی نشان داده می‌شود
 *   - صفحه UP: عدد Freo از -100 (آهن) تا +100 (غیرآهنی) با علامت هدف
 *   - خط تأخیر نویز در یادگیری اولیه پر می‌شود؛ توقف GT به‌خاطر hold نویز حداکثر ~1.2s
 *   - BAL! یک تک‌بوق کوتاه؛ Gold Cal از 5 به 3 (EEPROM_VERSION=31، تنظیمات یک بار پیش‌فرض می‌شود)
 *   - گزینه منوی Coil Dia: قطر کویل دستی برای مدل عمق؛ گزینه Clear Gold
 *
 *  v16.11 (نسبت به v16.10) — طلای ریز و عمیق گم نشود:
 *   - Gold Sense ON: غیرآهنی دیگر بی‌صدا نیست؛ صدای بم و آرام (450Hz) می‌گیرد، طلا 1200Hz
 *   - ET_MIN_SNR16 48 -> 40: ID از 2.5 برابر آستانه حساب می‌شود (قبلاً 3 برابر)
 *   - classify: طلا قبل از Soil Reject بررسی می‌شود
 *   - صفر شدن خودکار سیگنال ثابت: 3s -> 8s و فقط برای سیگنال < 3 برابر آستانه؛ هدف قوی ثابت تا 20s حذف
 *     نمی‌شود و وارد یادگیری نویز هم نمی‌شود (قبلاً بعد از 6s آستانه را بالا می‌برد)
 *
 *  v16.10 (نسبت به v16.9) — اصلاح «بارگراف صفر نمی‌شود، آستانه بالا می‌رود، طلا سنس نمی‌شود»:
 *   - یادگیری نویز در حالت فعال متوقف شد (عبور هدف آستانه را قفل می‌کرد)
 *   - سیگنال ثابت بیش از 3 ثانیه => خط مبنا سریع صفر می‌شود (ACT_REZERO_MS)
 *   - حدس قطبیت فلز حذف شد (حدس غلط فلز ضعیف مثل طلا را «هیچ» اعلام می‌کرد)
 *   - پیش‌فرض Sens از 10 به 13؛ EEPROM_VERSION=30 (تنظیمات یک بار پیش‌فرض می‌شود)
 *   - صفحه دیباگ 2 (UP دوبار): آستانه هم نمایش داده می‌شود
 *   - علت اصلی «آستانه بالا می‌رود / طلا سنس نمی‌شود»: سیگنال زیر آستانه تا thr/2 (حدود 3 برابر نویز) در نویز
 *     یاد گرفته می‌شد و آستانه با خود هدف بالا می‌رفت. حالا nf_learn: توقف NF_HOLD_MS بعد از هر سیگنال
 *     بالای 3 برابر نویز، نمونه با 8 فریم تأخیر، و ground tracking هم در این مدت متوقف است
 *   - علامت‌های میتر: ستاره پر طلا، مربع پر غیرآهنی، مربع توخالی آهن، نقطه‌چین تفکیک‌نشده (CLS_UNK، صدا دارد)،
 *     دایره توخالی حفره خالی، دایره پر حفره همراه فلز (CLS_NEGM)، خانه خالی بدون سنس؛ میتر 6 خانه و 1N-0F
 *
 *  v16.9 (نسبت به v16.8) — فقط اصلاح باگ، بدون تغییر الگوریتم تشخیص:
 *   - صدا: سرریز per در uint8 وقتی ocr=128 (ولوم 1..9) اصلاح شد
 *   - Auto Cal: سطح خاک به Sens وابسته نبود/نیست (آستانه مطلق AC_SOIL_LO/HI)
 *   - MW_DETECT بدون ADAPT_GB خطای کامپایل می‌دهد (قبلاً بی‌اثر بود)
 *   - depth_sweep: پیام روی سطر 3 (در 16x2 دیده نمی‌شد) به سطرهای 1 و 2 رفت
 *   - Delay: LEFT روی Auto فقط هنگام رسیدن به صفر دوباره اندازه می‌گیرد؛ Gold Sense دیگر TX را ریست نمی‌کند
 *   - Depth Cal در خطای کویل متوقف می‌شود؛ شمارنده‌های st_n و s_blk_n اشباع‌شونده شدند
 *   - مسیر سازگاری EEPROM_VERSION-1 و متغیرهای بلااستفاده حذف شدند
 *
 *  v16.8 (نسبت به v16.7):
 *   - MW_DETECT: آشکارساز دوپنجره‌ای روی خاک معدنی. پنجره Integ.W + پنجره «فقط تپ اول» که
 *     بالانس خاک و نویز خودش را دارد؛ خروجی = بیشترین (پس از برابر کردن نویز). روی زمین آرام
 *     غیرفعال است (در شبیه‌سازی اجتماع پنجره‌ها آلارم کاذب را بیشتر می‌کرد). پنجره سوم MW_WIN_C=1
 *   - بالانس خاک اکنون برای هر تپ جدا رگرسیون می‌گیرد (cov[4]) تا ضریب هر پنجره درست شود
 *   - یادگیری نویز پنجره اصلی از خروجی تقویت‌شده نیست (st0) تا حلقه بازخورد نسازد
 *   - هشدار BAL! (چشمک، جای ولتاژ باتری + دو بوق کوتاه): خط مبنا بیش از OOB_LIM_Q2 از لحظه
 *     Balance دور شده => DOWN بزن. هشدار NOIS: نویز بالا (تداخل/هام) => سنس را کم کن
 *   - حفره (VOID): قطبیت مخالف با پسماند (VOID_ON_CNT فریم)، سیگنال ضعیف مخالف (<1.25 x آستانه)
 *     نه فلز نه حفره؛ صدای کم‌فرکانس حفره (VOID_TONE=1، با 0 بی‌صدا)
 *
 *  v16.7 (نسبت به v16.6):
 *   - فقط نمایشگر 16x2 (کد 20x4 حذف شد)
 *   - NS_MAX از 4 به 3 کم شد؛ ساختار EEPROM تغییر کرد (EEPROM_VERSION=29) => بعد از اولین
 *     روشن شدن تنظیمات به پیش‌فرض برمی‌گردند و کالیبره‌ها باید دوباره انجام شوند
 *   - BUMP_GUARD: آستانه تطبیقی برای ضربه به سنگ؛ پرش ناگهانی تپ‌های دیررس (که فلز سریع
 *     آنجا سیگنال ندارد) آستانه را موقتاً بالا می‌برد و در حدود 0.3 تا 0.5 ثانیه آرام پایین
 *     می‌آورد؛ در این مدت یادگیری نویز و تعقیب خط مبنا متوقف است. با -DBUMP_GUARD=0 خاموش
 *
 *  v16.6 (نسبت به v16.5):
 *   - ADAPT_GB: بالانس خاک تطبیقی. ضریب k با رگرسیون روی تپ آخر (120us) یاد گرفته می‌شود
 *     (فقط وقتی هدفی نیست) و از مجموع تپ‌های انتگرال کم می‌شود: سیگنال خاک و نویز مشترک
 *     (هام) کم می‌شود، فلزهای سریع (tau کوچک) تقریباً بی‌تأثیر می‌مانند. ثابت‌ها: GB_*
 *   - DUAL_SPEED (پیش‌فرض خاموش): مسیر فیلتر دوم با حمله کندتر و رهایی سریع (حمله Speed+1).
 *     خروجی max(سریع، 1.5 x کند). در شبیه‌سازی روی خاک آرام حدود 30% سیگنال به نویز بیشتر داد،
 *     ولی روی خاک پرنوسان 10 تا 40% بدتر شد؛ فقط بعد از تست میدانی با -DDUAL_SPEED=1 روشن کنید.
 *   - ADAPT_GB با -DADAPT_GB=0 خاموش می‌شود (بازگشت به رفتار v16.5)
 *
 *  v16.0 (نسبت به v15.9):
 *   - صدا: لبه‌های موج صدا با سخت‌افزار تایمر2 ساخته می‌شوند (بدون لرزش ناشی از وقفه
 *     نمونه‌برداری)؛ ولوم 10 = موج مربعی خالص مثل اورجینال؛ صدای طلا تک‌تُن ثابت (بدون لرزش)
 *   - وقفه نمونه‌برداری تأخیر ورود خود را با TCNT1 جبران می‌کند (Delay دقیق‌تر، نویز کمتر)
 *   - منو: Void Search و Audio Gold حذف شدند (حفره‌یاب و صدای طلا همیشه فعال)
 *   - Delay = Auto: با پایین آوردن تا 0، دیلی کویل دوباره خودکار اندازه‌گیری می‌شود
 *   - نسخه نمایش داده شده در بوت اصلاح شد
 *  MCU     : ATmega328P DIP-28 @ 20 MHz (external crystal)
 *  Hardware: FelezJoo PI PCB (IRF840 TX on OC1B/PB2, LF357N amp -> ADC0,
 *            battery divider 22K/4.7K -> ADC1, BC337 buzzer on OC2A/PB3)
 *  Display : HD44780 2x16 character LCD
 *
 *  v15.5 (نسبت به v15.4) — تفکیک دقیق‌تر و طلایاب:
 *   - نمونه‌برداری چرخشی (equivalent-time): در یک پالس از هر N پالس (یکی در هر فریم)
 *     منحنی میرایی با 5 تبدیل و فاز چرخشی 3.2us خوانده می‌شود؛ هر 8 پالس ET یک
 *     منحنی کامل 40 نقطه‌ای 0..124.8us (گام 3.2us) ساخته می‌شود. کانال سنس (4 تپ)
 *     دست نخورده است. زمان‌ها به کلاک ADC (1.6us) قفل‌اند (دوره TX مضرب 32 سیکل).
 *   - ID از ثابت زمانی τ: برازش خطی وزن‌دار روی log2 منحنی (وزن = دامنه^2)
 *     مستقل از عمق و Delay. ID = 14*log2(τ/1us) + 10  (τ=1us→10 ، 4us→38 ، 16us→66 ، 64us→94)
 *   - ID در قله سیگنال: منحنی‌های هر عبور با وزن قدرت سیگنال جمع می‌شوند (سهم ∝ قدرت^2)
 *     و ID فقط وقتی نمایش داده می‌شود که قله سیگنال >= 3 برابر آستانه باشد
 *   - Gold Sense: عبارت GOLD روی نمایشگر و صدای دو تُنه مخصوص طلا
 *   - مدل‌های کالیبره و Not-Sense قبلی (مقیاس ID قدیم) یک بار پاک می‌شوند؛ بقیه تنظیمات می‌مانند
 *
 *  v15.4 (نسبت به v15.3):
 *   - نمایشگر و منوی اصلی مطابق فلزجوی اورجینال: Frequency .. Tone ، About
 *     و همه گزینه‌های اضافه فقط داخل Advanced Menu (گزینه << Back حذف شد؛
 *     در Advanced با UP روی اولین گزینه به منوی اصلی برمی‌گردید)
 *   - ورود و خروج منو فقط با OK؛ هر تغییر حدود 1 ثانیه بعد خودکار ذخیره می‌شود
 *   - کنتراست مثل اورجینال: عدد کمتر = نوشته پررنگ‌تر (0..50، پیش‌فرض 5)
 *   - روشن شدن بار اول (یا بعد از ریست تنظیمات): پیام Press OK ! و شمارنده
 *     کنتراست؛ وقتی نوشته خوانا شد OK بزنید (مثل اورجینال)
 *   - باتری ضعیف مثل اورجینال: Low Battery در سطر دوم و قطع صدای سنس
 *   - شروع کار بدون سؤال Soil Calibrate (کالیبره خاک در Advanced > Cal Target=Soil)
 *   - Void Search = ON : میتر دو ردیفه؛ سطر اول نمودار و میتر فلز (+ ID)،
 *     سطر دوم نمودار و میتر حفره (+ ولتاژ باطری)
 *
 *  v15.3 (اصلاح‌های نرم‌افزاری نسبت به v15.2):
 *   - پایه‌های RS/E طبق شماتیک: RS=PD0 (پایه 2)، E=PD1 (پایه 3) — در v15.2 جابه‌جا بود
 *   - انتخاب برد با BOARD_VARIANT (FLEZJOO5 پیش‌فرض / PI 77x70)
 *   - کنتراست: عدد بیشتر = نوشته پررنگ‌تر (50 => VO=0V)، پیش‌فرض 45 (~0.4V)
 *     در v15.2 پیش‌فرض VO≈2.5V بود که نوشته تقریباً دیده نمی‌شد
 *   - نور پس‌زمینه 0 واقعاً خاموش و 10 کاملاً روشن (بدون پالس سوزنی PWM)
 *   - باتری ضعیف دیگر صدای فلز و نمایشگر سیگنال را قطع نمی‌کند
 *   - ذخیره EEPROM: در منو هنگام خروج، و تغییر حساسیت 2 ثانیه بعد از آخرین کلید
 *     (به‌جای نوشتن در هر بار فشار کلید)
 *   - Clear Models / Factory Reset قطبیت یادگرفته‌شده (s_pol) را هم پاک می‌کند
 *   - نمایش دیباگ 2 از کادر 16 کاراکتری بیرون نمی‌زند
 * ===================================================================== */

#undef F_CPU
#define F_CPU 20000000UL

#include <avr/io.h>
#include <avr/wdt.h>
#include <avr/interrupt.h>
#include <avr/eeprom.h>
#include <avr/pgmspace.h>
#include <util/delay.h>
#include <string.h>
#include <stdint.h>
#ifdef FJ_HOST_TEST
#include <setjmp.h>
extern jmp_buf g_demo_jmp;      /* فقط تست هاست: خروج از حلقهٔ قفل دمو */
#endif

/* ---------------------------- Board --------------------------------- */
/* BOARD_FLEZJOO5 : PCB «FLEZJOO5» (IRF840 + LF357 + L7812/L7805)، شماتیک Altium
 *                  D7 = PB0 (پایه 14)، VO = PD5/OC0B (پایه 11) از طریق 1K
 * BOARD_PI_77x70 : PCB «FelezJoo PI 77x70mm» (IRF740/IRFP460 + 7812/7805)
 *                  D7 = PD5 (پایه 11)، VO = PB0 (پایه 14) از طریق R1 1K + C1 10uF */
#define BOARD_FLEZJOO5 1
#define BOARD_PI_77x70 2
#ifndef BOARD_VARIANT
#define BOARD_VARIANT BOARD_FLEZJOO5
#endif

/* نمایشگر: این نسخه فقط برای LCD کاراکتری 16x2 است (کد 20x4 حذف شده) */
#undef LCD_ROWS
#define LCD_ROWS 2

/* سوییچ ساخت:
 *   POWER_LIMIT=0   => نسخه Full (بدون محدودیت)
 *   POWER_LIMIT=100 => نسخه Demo100 (100 روشن شدن یا 100 ساعت کار) */
#ifndef POWER_LIMIT
#define POWER_LIMIT 0
#endif
/* فقط در بیلد دمو: حذف صفحههای صرفاً نمایشی (دیباگ/میتر/عمق/پینپوینت) */
#ifndef DEMO_MIN_UI
#define DEMO_MIN_UI 0
#endif
#define LCD_COLS 16

/* ناحیهٔ مجوز دمو (دور از تنظیمات 2..~180 و ولوم 1000):
 *   A=768..783, B=784..799 (دو کپی 16 بایتی)، نشانگر نصب=950، high-water seq=952.
 *   نشانگر نصب فقط هنگام پروگرام کردن (فایل .eep) نوشته میشود؛ فیرمور هرگز آن را
 *   دوباره نمینویسد، بلکه فقط مصرف میکند. پاک کردن صرف EEPROM => قفل دائم. */
#define DEMO_A_ADDR      768u
#define DEMO_B_ADDR      784u
#define DEMO_REC_SIZE    16
#define DEMO_INST_ADDR   950u
#define DEMO_INST_MAGIC  0x5A3Cu
#define DEMO_HI_ADDR     952u
#define DEMO_MAGIC       0xF1D0u
#define DEMO_BOOTS       POWER_LIMIT
#define DEMO_HOURS       POWER_LIMIT
#define DEMO_PERSIST_MS  60000UL
/* ATmega328P Lock Byte: LB2/LB1=0 (بیتهای رزرو و BLBها = 1) => 0xFC.
   بعد از بستن قفل، تغییر EEPROM فقط با Chip Erase ممکن است. */
#define DEMO_LOCK_BYTE   0xFCu

#if POWER_LIMIT
static void demo_add_ms(uint16_t ms);
static void demo_init(void);
static uint8_t s_demo_active;        /* تعریف واحد (ماژول دمو فقط از آن استفاده میکند) */
#endif

/* ---------------------------- Pins ---------------------------------- */
#define LCD_RS_PIN        PD0  /* پایه 2  -> LCD 4 */
#define LCD_E_PIN         PD1  /* پایه 3  -> LCD 6 */
#define LCD_D4_PIN        PD2
#define LCD_D5_PIN        PD3
#define LCD_D6_PIN        PD4
#if BOARD_VARIANT == BOARD_FLEZJOO5
#define LCD_D7_PORT       PORTB
#define LCD_D7_DDR        DDRB
#define LCD_D7_PIN        PB0
#define LCD_CONTRAST_PIN  PD5  /* OC0B (PWM سخت‌افزاری) */
#elif BOARD_VARIANT == BOARD_PI_77x70
#define LCD_D7_PORT       PORTD
#define LCD_D7_DDR        DDRD
#define LCD_D7_PIN        PD5
#define LCD_CONTRAST_PIN  PB0  /* PWM نرم‌افزاری با Timer0 OVF/COMPB */
#else
#error "BOARD_VARIANT نامعتبر است"
#endif
#define LCD_BACKLIGHT_PIN PD6  /* OC0A */
#define TX_PIN            PB2  /* OC1B */
#define AUDIO_PIN         PB3  /* OC2A -> BC337 */
/* PCB Project1 netlist (قطعی):
 * PC0/ADC0 (pin 23, net 23) = خروجی LF357 و سیگنال decay
 * PC1/ADC1 (pin 24, net 24) = گره تقسیم باتری R19=22K/R20=4.7K/C18
 */
#define ADC_CH_SIGNAL     0       /* ADC0 / PC0 / MCU pin 23 / LF357 OUT */
#define ADC_CH_BAT        1       /* ADC1 / PC1 / MCU pin 24 / R19-R20-C18 */
#define KEY_OK_PIN        PB5
#define KEY_DOWN_PIN      PC2
#define KEY_RIGHT_PIN     PC3
#define KEY_UP_PIN        PC4
#define KEY_LEFT_PIN      PC5

#define FW_VERSION_STR    "v16.21"

/* ---------------------------- TX ------------------------------------ */
#define TX_PPS_DEFAULT       200          /* x3 3.35 FULL EEPROM */
#define TX_PW_DEFAULT_US     160          /* x3 3.35 FULL EEPROM */
#define TX_PW_MIN_US         100
#define TX_PW_MAX_US         500
#define TX_PW_STEP_US        5
#define TX_PPS_MIN           35
#define TX_PPS_MAX           999
#define TX_POLARITY_INVERTED 1          /* PB2 idle HIGH = MOSFET OFF */
#define MAX_DUTY_US_PER_SEC  100000UL   /* حداکثر 10% دیوتی */

/* ---------------------------- Sampling ------------------------------ */
#define ADC_PRESCALER_BITS ((1<<ADPS2)|(1<<ADPS0))   /* /32 -> 625 kHz */
#define TAP_COUNT         4
#define TAP_T1_US         37            /* فاصله تپ‌ها از تپ اول */
#define TAP_T2_US         74
#define TAP_T3_US         111
#define ITER_PER_US       (F_CPU / 4000000UL)
#define ISR_LAT_BASE_DEF  8
#ifndef ISR_LAT_BASE
#define ISR_LAT_BASE      ISR_LAT_BASE_DEF   /* تأخیر عادی ورود وقفه (تیک 0.4us) */
#endif
#define FE_K              ((TAP_T3_US - TAP_T1_US) / TAP_T1_US)
#define ADC_SAT_RAW       1015
#define ADC_SAT_LO        4
#define PT_CYCLE          13            /* v16.16: پالس در هر فریم = فاصله دو تبدیل Free-Running (دقیقاً 13 کلاک ADC = 20.8us) */
#define PT_BIN            23            /* x3: each tap = 23 points (36.8us) */
#define PT_STEP_IT        8             /* 32 سیکل = 1 کلاک ADC = 1.6us */
#ifndef PT_GAP_IT
#define PT_GAP_IT         4
#endif
/* ---- بهینهسازی DSP (v16.19P) ---- */
#define GB_K_MAX_Q8       384          /* حداکثر ضریب حذف خاک = 1.5 (Q8) */
#define GB_LMS_STEP       1            /* گام تطبیق ضرایب خاک، بدون تقسیم 64 بیتی */
#define GB_LMS_DEAD       256L         /* ناحیهٔ مردهٔ همبستگی برای جلوگیری از نوسان ضرایب */
#define DET_CONF_FR       2           /* تأیید 2 فریم پیاپی پیش از اعلام هدف ضعیف */
#define BUMP_MIN          10          /* حداقل پرش تپهای دیررس (Q2) */
#define BUMP_NOISE_K      8
#define BUMP_GAIN         2
#define BUMP_MAX          400         /* حداکثر افزایش موقت آستانه (Q2)، فقط 2 فریم */
#define BUMP_NOISE_INIT   12
#define GOLD_VISC_MAX     28          /* انحنای منحنی: نمایی خالص ~16، آهن/خاک بزرگتر */
#define IRON_VISC_MIN     35

#ifndef VOID_TONE
#define VOID_TONE         1             /* صدای کم‌فرکانس برای حفره (VOID)؛ 0 = بی‌صدا مثل قبل */
#endif
#define VOID_ON_CNT       2             /* حفره: حداقل فریم پیاپی با قطبیت مخالف تا اعلام شود */
#define VOID_MAX_CNT      4
#define OOB_LIM_Q2        160           /* انحراف خط مبنا از زمان Balance (Q2) برای هشدار BAL */
#define OOB_HOLD_MS       1500          /* مدت پایداری انحراف تا هشدار BAL */
#define NOISE_WARN_Q2     12            /* میانگین نویز (Q2) بالاتر از این (حدود 3 LSB) => هشدار NOIS */
#define NOISE_HOLD_MS     2500
#define BAT_EVERY_PULSES  32
#define BAT_SUM_N         16
#define BAT_DIV_NUM       267UL         /* (22K+4.7K)/4.7K */
#define BAT_DIV_DEN       47UL

/* ---------------------------- Equivalent-time (ID) ----------------- */
#define ET_N              98            /* x3: 14 phases x 7 conversions = 98 unique 1.6us points */
#define ET_PHASES         14            /* x3: 14 phases (idx 1..14) */
#define ET_SAT_BIT        0x8000u       /* بیت 15 = اشباع؛ بیت 0..9 = مقدار خام ADC */
#define ET_RAW_MASK       0x03FFu
#define ET_BASE_SHIFT     3
#define ET_PEAK_MAX_K     10            /* v16.17: قله منحنی باید در 16us اول باشد */
#define ET_MIN_AMP_Q4     48            /* حداقل دامنه قله برای برازش (3 LSB) */
#define ET_MIN_SNR16      32            /* v16.16: ID از قله 2 برابر آستانه (Q4) */
#define ET_TAU_K16        1512783L      /* 1.6us*10*65536/ln2 => tau10 = K / -slope16 */

#define INTEG_MIN_US      10
#define INTEG_MAX_US      200
#define INTEG_DEFAULT_US  44
#define EEPROM_VOL_ADDR   1000
#define DELAY_MAX_US      250
#define AUTO_DLY_MIN_US   4
#define AUTO_DLY_MAX_US   120
#define AUTO_DLY_STEP_US  2
#define AUTO_DLY_SLOPE_Q2 12
#define AUTO_DLY_MARGIN   2
#define AUTO_DLY_FALLBACK 20
#define AUTO_DLY_STEPS    (((AUTO_DLY_MAX_US - AUTO_DLY_MIN_US) / AUTO_DLY_STEP_US) + 1)

/* v16.20 (2026-12): پنجرهٔ «بلند کردن کویل» برای تشخیص جدا شدن کویل از زمین.
   در حرکت رو به بالا سیگنال نزولی است و تقریباً یکسان روی همهٔ تپ‌ها؛ هدف/طلا
   امضای «تپ اول ± بزرگی، تپ‌های دیررس ~0» دارد. مقدار = 1/8 پنجرهٔ Integ.W. */
#define LIFT_SETTLE_FR    12            /* ~240..400ms پس از پایان حرکت کویل تا سیگنال بنشیند */
#define LIFT_MAX_FR       80            /* سقف ~1.6..2s پنجرهٔ بالانس */
#define LIFT_SETTLE_SH    3             /* شیفت جمع‌آوری سریع آستانه پس از بازگشت */
#define GB_TRACK_FR       12            /* ~240..400ms قفل سریع LMS */

#define ZERO_FRAMES       32
#define LEARN_FRAMES      25
#define NF_INIT           32            /* Q2<<4 */
#define FE_MIN_Q6         64            /* حداقل دامنه تپ آخر برای اعتبار FE */
#define THR_MAX           4000

/* ---------------------------- Discrimination ------------------------ */
#define GOLD_MODEL_COUNT  3
#define NS_MAX            3             /* حداکثر تعداد Not-Sense (v16.7: از 4 به 3) */
#define IRON_SET_MAX      30            /* عدد بیشتر = حذف آهن قوی‌تر */
#define IRON_SET_DEFAULT  14            /* v16.20: Iron Gate = 260 - 5*n (پیش‌فرض n=14 => 190، حداقل n=30 => 110) */
#define IRON_GATE_TOP     260
#define IRON_GATE_STEP    5
#ifndef TONE_DEFAULT
#define TONE_DEFAULT      8             /* v16.18: مثل اورجینال (سه‌صدایی بر اساس قدرت سنس) */
#endif
#define IRON_GOLD_MARGIN  20            /* v16.18: طلای کالیبره فقط تا Gate+20 از حذف آهن مستثنی است */
#define IRON_HOLD_FR      3             /* v16.18: بعد از تشخیص آهن، صدا تا 3 فریم غیرآهنی پشت‌سرهم قطع می‌ماند */
#define NS_ID_TOL         60            /* ID*10 */
#define NS_FE_TOL         30
#define M2_ONE            65536L        /* فاصله ماهالانوبیس^2 = 1 */
#define GOLD_ACCEPT_M2    (9L * M2_ONE) /* 3 sigma */
#define GOLD_ID_LO10      200           /* v16.19P: بازهٔ باریکتر طلا بدون کالیبره (ID 20..52) */
#ifdef FJ_HOST_TEST
#define GOLD_ID_HI10      520
#else
#define GOLD_ID_HI10      900           /* fast ET fit maps long-tail small gold higher */
#endif
#define VAR_MIN_ID        900L          /* sigma >= 3 ID */
#define VAR_MIN_FE        225L
#define VAR_MAX           40000L
#define DISC_HOLD_MS      1500          /* نگه داشتن نتیجه هدف روی صفحه */
#define PINPOINT_HOLD_MS  600           /* نگه داشتن DOWN => پین‌پوینت */
#define DEPTH_DEF_X       64            /* بدون Depth Cal: هدف مرجع = 64 برابر آستانه */
#define DEPTH_A2_DEF      150           /* بدون کالیبره: شعاع موثر کویل ~12cm (a^2 cm^2) */
#define DEPTH_A2_MIN      25
#define DEPTH_A2_MAX      22500         /* شعاع موثر تا 150cm (کویل بزرگ) */
#define DEPTH_MAX_CM      999
#define AC_SOIL_LO        27            /* Q2 (~7 LSB): زیر این => خاک کم‌معدن */
#define AC_SOIL_HI        108           /* Q2 (~27 LSB): بالای این => خاک پرمعدن */
#define ACT_REZERO_MS     8000          /* هدف/سیگنال ثابت بیش از این => خط مبنا سریع روی آن صفر می‌شود */
#define ACT_NOISE_MS      6000
#define ACT_LOCK_MS       20000  /* سیگنال فعال پیوسته بیش از این، حتی اگر قوی باشد، رانش فرض می‌شود */
#define NF_HOLD_MS        600           /* بعد از هر سیگنال بالای 3 برابر نویز، این مدت نویز/خاک یاد گرفته نمی‌شود */
#define NF_DLY            8             /* نویز از نمونه 8 فریم قبل یاد گرفته می‌شود (لبه بالارونده هدف کنار می‌رود) */
#define MT_VOID_MS        1500          /* حفره تا این مدت بعد از فلز = «حفره همراه فلز» */
#define IS_VOID(c)        ((c) == CLS_NEG || (c) == CLS_NEGM)
#define GT_FRZ_MS         8000
#define CAP_FRAMES        250           /* حداکثر ~5s نمونه‌برداری کالیبره (تا 8s با تمدید) */
#ifndef BAT_LOW_DV
#define BAT_LOW_DV        150           /* هشدار باتری: 15.0V (برای باتری 12V/3S با -DBAT_LOW_DV=105 کامپایل کنید) */
#endif
#define BAT_LOW()         (s_bat_mv > 3000U && (s_bat_mv + 50U) / 100U < BAT_LOW_DV)
#define CAP_MIN_HITS      6             /* حداقل منحنی ET معتبر */

#define SENS_MIN          1
#define SENS_MAX          20
#define MENU_TICK_MS      20
#define MENU_TIMEOUT_TK   1500          /* ~30s بی‌کاری => خروج از منو */
#define MENU_SAVE_TK      50            /* ~1s بعد از تغییر => ذخیره خودکار */
#define AUTOSAVE_IDLE_MS  2000

#define EEPROM_MAGIC      0xF380u
#define EEPROM_VERSION    34            /* v16.20: ساختار جدید (سازگار با 31..33) */
#define EEPROM_BASE       2

/* ---------------------------- Types --------------------------------- */
typedef struct __attribute__((packed)) {
    int16_t c_id;
    int16_t c_fe;
    int32_t i_xx;          /* inverse covariance * 65536 */
    int32_t i_xy;
    int32_t i_yy;
    int32_t i_x1;          /* 65536 / var_id (when FE not available) */
    uint8_t valid;
} model_t;

typedef struct __attribute__((packed)) {
    uint8_t  version;
    uint16_t frequency;
    uint16_t pulse_width;
    uint8_t  delay_us;     /* 0 = AUTO */
    uint8_t  integral;     /* Integ.W به میکروثانیه (مثل اورجینال، پیش‌فرض 44) */
    uint8_t  ground;       /* 0=OFF..10 */
    uint8_t  speed;        /* 1..10 */
    uint8_t  iron_reject;  /* 0..30 */
    uint8_t  soil_reject;  /* 0..9 */
    uint8_t  sens;         /* 1..20 */
    uint8_t  contrast;     /* 0..50 */
    uint8_t  backlight;    /* 0..10 */
    uint8_t  tone;         /* 1..12 */
    uint8_t  gold_mode;    /* 0=OFF 1=ON 2=ALL */
    uint8_t  audio_disc;   /* 1 (رزرو سازگاری EEPROM) */
    uint8_t  soil_type;    /* 0..2 */
    uint8_t  mf;           /* Multi Freq 0/1 (فقط Full) */
    uint8_t  bat_alarm;    /* 0=OFF, else volts*10 */
    int8_t   metal_sign;   /* قطبیت سیگنال فلز (یادگیری در کالیبره) */
    model_t  gold[GOLD_MODEL_COUNT];
    model_t  soil;
    uint8_t  ns_count;
    int16_t  ns_id[NS_MAX];
    int16_t  ns_fe[NS_MAX];
    uint8_t  hot_soil;     /* reserved: former Hot Soil byte; loaded and ignored */
    uint8_t  depth_ref_cm; /* عمق هدف مرجع Depth Cal */
    int32_t  depth_ref_amp;/* قله سیگنال هدف مرجع در 10cm (0 = کالیبره نشده) */
    int32_t  depth_a2;     /* مربع شعاع موثر کویل از Depth Cal (cm^2، 0 = پیش‌فرض) */
    uint8_t  coil_cm;      /* قطر کویل دستی (cm، 0 = تخمین Depth Cal) */
    uint8_t  auto_mode;    /* 1 = تنظیمات کویل/خاک خودکار */
    uint8_t  gold_next;    /* خانه بعدی Gold Cal (0..2) */
} settings_t;

typedef struct {
    uint16_t sum[TAP_COUNT];
    uint8_t  n[TAP_COUNT]; /* تعداد نمونه‌های معتبر هر تپ (برای جلوگیری از Overload تک‌نمونه‌ای) */
    uint8_t  sat;
    uint8_t  ch;           /* 0 = پالس اصلی، 1 = پالس کوتاه (Multi Freq) */
} frame_t;

typedef struct {
    uint8_t ovl;
    int8_t  sign;
    int32_t strength;      /* Q2 (1 = 0.25 LSB) */
    int32_t st0;           /* قدرت پنجره اصلی بدون تقویت چندپنجره‌ای (برای یادگیری نویز) */
    int32_t s4;            /* signed sum of all taps, Q2 */
    int16_t id10;          /* 0..990, -1 = n/a */
    int16_t fe;            /* 100 = تک‌نمایی، -1 = n/a */
    uint8_t lift;          /* v16.20: 1 = حرکت یکنواخت کویل (بالا/پایین بردن) */
} dsp_t;

typedef enum : uint8_t {
    CLS_NONE = 0, CLS_IRON, CLS_NONFE, CLS_GOLD, CLS_NS, CLS_NEG, CLS_OVL, CLS_UNK, CLS_NEGM
} cls_t;

typedef struct {
    cls_t   cls;
    int32_t strength;
    int32_t thr;
    int16_t id10;
    int16_t fe;
    int32_t s4;
} det_t;

typedef enum : uint8_t { KEY_NONE = 0, KEY_OK, KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT } key_t;

/* ساختار acc_t به اینجا منتقل شد تا Arduino IDE قبل از تولید پروتوتایپ توابع آن را بشناسد */
typedef struct {
    int32_t s_id, s_fe;
    int32_t s_id2, s_fe2, s_idfe;   /* id<=990, fe<=400, n<=250 => در 32 بیت جا می‌شود */
    uint8_t n, n_fe;
    int16_t pos, neg;
    int32_t st_max;
    int8_t  pol;           /* قطبیت خود هدف */
    uint8_t why;           /* 0=OK 1=ضعیف 2=بدون ID 3=اشباع */
} acc_t;

static void model_fit(const acc_t *a, model_t *m);
static void balance_run(uint8_t soil);

/* ---------------------------- Globals ------------------------------- */
static settings_t cfg;
static uint8_t    s_dirty;
static uint16_t   s_idle_ms;
static uint8_t    s_settings_reset;
static uint8_t    s_auto_delay = AUTO_DLY_FALLBACK;
static uint16_t   s_frame_ms = 20;
static uint8_t    s_pinpoint;
static uint16_t   s_bat_mv;
static uint16_t   s_audio_freq;
static uint8_t    s_audio_vol;

/* ISR shared */
static volatile uint8_t  s_isr_delay_us = 0;
static volatile frame_t  s_pub;
static volatile uint8_t  s_pub_seq;
static volatile uint16_t s_bat_pub;
static volatile uint8_t  s_bat_seq;
static uint8_t  s_acc_sat;
static uint16_t s_bat_acc;
static uint8_t  s_bat_cnt, s_bat_div;
static uint8_t  s_seen_seq, s_bat_seen;

/* Equivalent-time sampling */
static volatile uint16_t s_et_pub[ET_N];
static volatile uint8_t  s_et_seq;
static uint8_t  s_et_ph;
static int16_t  s_et_base[ET_N];     /* raw ADC baseline (was ADC<<12) */
static int32_t  s_et_acc[ET_N];      /* Q4 * وزن */
static uint16_t s_et_wsum;
static uint8_t  s_et_seen, s_et_skip, s_et_base_n, s_et_pass;
static int32_t  s_et_peak;           /* بیشترین SNR عبور (Q4) */
static int16_t  s_et_id_raw = -1;
static int16_t  s_et_tau10;
static int16_t  s_et_visc16 = 16;   /* شیب اول/شیب آخر منحنی ×16 (نمایی خالص ≈ 16، خاک مغناطیسی بزرگ‌تر) */
static uint8_t   s_et_visc_valid;
static int32_t  s_blk_st;
static uint8_t  s_blk_n;

/* DSP state */
static uint8_t  s_integ_taps = 2;
static uint8_t  s_lift_fr;            /* شمارندهٔ فریم در «بالا بردن کویل» */
static uint8_t  s_lift_hold;          /* 1 = پنجرهٔ بالانس باز است */
static uint8_t  s_lift_mv;            /* 1 = همین فریم حرکت یکنواخت کویل دیده شد */
static uint8_t  s_gb_fr;              /* شمارندهٔ فریم قفل سریع LMS */
static uint8_t  s_volume = 10;
typedef struct {
    int32_t base[TAP_COUNT];         /* Q2 << 12 */
    int32_t lp[TAP_COUNT];           /* Q6، پس از حذف مؤلفهٔ خاک */
    int32_t raw[TAP_COUNT];          /* Q6، پیش از حذف خاک */
    int32_t nf;                      /* نویز Q2 << 4 */
    int16_t hist[TAP_COUNT][3];
    int16_t med[TAP_COUNT];
    uint8_t pos, fill;
    int16_t gb_k[TAP_COUNT];         /* ضرایب LMS حذف خاک (Q8)، جدا برای هر تپ */
} dspst_t;
static dspst_t  s_ds;
/* حالت بهینهساز (همه در detect_reset/dsp_reset پاک میشوند) */
static uint8_t  s_det_conf;                 /* شمارندهٔ تأیید 2 فریمهای */
static int16_t  s_id_hist[3];               /* میانهگیر ID منحنی ET */
static uint8_t  s_id_n;
static int16_t  s_bp_prev, s_bp_noise;      /* آشکارساز ضربهٔ کویل */
static int16_t  s_bump;                     /* افزایش موقت آستانه (2 فریم) */
#define s_base      s_ds.base
#define s_lp        s_ds.lp
#define s_nf        s_ds.nf
#define s_hist      s_ds.hist
#define s_med       s_ds.med
#define s_hist_pos  s_ds.pos
#define s_hist_fill s_ds.fill
#define s_raw       s_ds.raw
static uint8_t  s_learn;
static int8_t   s_pol;               /* قطبیت سیگنال فلز (از دنباله کویل) */
static uint8_t  s_coil_err;
static volatile uint8_t s_coil_idx;     /* x3-proven accepted index (0x0620 equivalent) */

/* Detection state */
static uint8_t  s_active;
static int32_t  s_ema_fe;            /* Q4 */
static int32_t  s_ema_tid;           /* v16.17: ID تپ‌ها Q4 */
static uint8_t  s_tid_init;
static uint8_t  s_fe_init;
static cls_t    s_cls_stable, s_cls_cand;
static uint8_t  s_cand_cnt;
static uint8_t  s_raw_iron;          /* v16.18: شمارنده نگه‌داشت قطع صدای آهن (فریم) */
static uint16_t s_act_ms;            /* مدت پیوسته فعال بودن (ms) */
static uint16_t s_mt_ms;             /* زمان باقی‌مانده از آخرین فلز (برای حفره همراه فلز) */
static uint16_t s_nf_hold, s_nf_cont; /* توقف یادگیری نویز (فریم) و مدت پیوسته توقف (ms) */
static int16_t  s_nf_dl[NF_DLY];
static uint8_t  s_nf_di;
static uint8_t  s_negc, s_negst;     /* شمارنده و حالت حفره (قطبیت مخالف با پسماند) */
static int32_t  s_base_ref[TAP_COUNT];   /* خط مبنا در لحظه Balance */
static uint8_t  s_oob, s_noisy;      /* هشدار خارج از بالانس / نویز زیاد */
static uint16_t s_oob_ms, s_noisy_ms;
static uint16_t s_gt_frz;
static uint8_t  s_gt_hc;
static uint8_t  s_t8lev;
static uint16_t s_vco_f;

static const uint8_t k_ground_shift[11] PROGMEM = { 0, 11, 10, 10, 9, 9, 8, 8, 7, 6, 5 };
static const uint8_t k_speed_lp[10]     PROGMEM = { 2, 2, 2, 1, 1, 1, 0, 0, 0, 0 };
static const uint8_t k_speed_stable[10] PROGMEM = { 3, 3, 2, 2, 2, 1, 1, 1, 1, 1 };

/* ---------------------------- Helpers ------------------------------- */
static void wdt_delay_ms(uint16_t ms) {
#if POWER_LIMIT
    demo_add_ms(ms);          /* زمان کار محدودشده حتی داخل منو/کالیبره شمرده میشود */
#endif
    while (ms--) { wdt_reset(); _delay_ms(1); }
}

static __attribute__((noinline)) int32_t clamp32(int32_t v, int32_t lo, int32_t hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

static __attribute__((noinline)) int32_t abs32(int32_t v) { return (v < 0) ? -v : v; }

static inline void delay_iter(uint16_t n) __attribute__((always_inline));
static inline void delay_iter(uint16_t n) {
    if (!n) return;
#ifdef __AVR__
    __asm__ __volatile__ ("1: sbiw %0, 1" "\n\t" "brne 1b" : "+w" (n) : : "cc");
#else
    (void)n;
#endif
}

static uint8_t fmt_u(char *p, uint16_t v) {
    char t[5];
    uint8_t n = 0, k = 0;
    do { t[n++] = (char)('0' + v % 10); v /= 10; } while (v && n < 5);
    while (n) p[k++] = t[--n];
    return k;
}

static uint8_t fmt_P(char *p, PGM_P s) {
    uint8_t k = 0;
    char c;
    while ((c = (char)pgm_read_byte(s + k)) != 0) { p[k] = c; k++; }
    return k;
}

static __attribute__((noinline)) void line_clr(char *l) {
    memset(l, ' ', LCD_COLS);
    l[LCD_COLS] = 0;
}

/* ---------------------------- LCD ----------------------------------- */
static void lcd_strobe_e(void) {
    PORTD |=  (1<<LCD_E_PIN);
    _delay_us(1);
    PORTD &= ~(1<<LCD_E_PIN);
    _delay_us(45);
}

static void lcd_nibble(uint8_t n) {
    if (n & 0x01) PORTD |= (1<<LCD_D4_PIN); else PORTD &= ~(1<<LCD_D4_PIN);
    if (n & 0x02) PORTD |= (1<<LCD_D5_PIN); else PORTD &= ~(1<<LCD_D5_PIN);
    if (n & 0x04) PORTD |= (1<<LCD_D6_PIN); else PORTD &= ~(1<<LCD_D6_PIN);
    if (n & 0x08) LCD_D7_PORT |= (1<<LCD_D7_PIN); else LCD_D7_PORT &= ~(1<<LCD_D7_PIN);
    lcd_strobe_e();
}

static void lcd_byte(uint8_t b, uint8_t rs) {
    if (rs) PORTD |= (1<<LCD_RS_PIN); else PORTD &= ~(1<<LCD_RS_PIN);
    lcd_nibble(b >> 4);
    lcd_nibble(b & 0x0F);
}

static void lcd_clear(void) { lcd_byte(0x01, 0); _delay_ms(2); }

/* v16.19P: به جای CGRAM پویا و glyphهای تزئینی، فقط کاراکترهای ASCII داخلی HD44780.
   هیچ نوشتن CGRAM/جابهجایی glyph انجام نمیشود => فلش، RAM و ترافیک LCD آزاد میشود. */
#define CH_GOLD   '*'
#define CH_METAL  '#'
#define CH_VOID   'o'
#define CH_EMPTY  '.'
#define CH_FULL   0xFF
#define CH_SQ     0xFF
#define CH_CURSOR '>'

static const uint8_t k_lcd_row[2] PROGMEM = { 0x00, 0x40 };
static void lcd_goto(uint8_t row, uint8_t col) {
    lcd_byte((uint8_t)(0x80 | (pgm_read_byte(&k_lcd_row[row & 1]) + col)), 0);
}

static void lcd_line(uint8_t row, const char *s) {
    uint8_t i = 0;
    lcd_goto(row, 0);
    while (i < LCD_COLS && s[i]) lcd_byte((uint8_t)s[i++], 1);
    while (i < LCD_COLS) { lcd_byte(' ', 1); i++; }
}

static void lcd_line_P(uint8_t row, PGM_P s) {
    char b[LCD_COLS + 1];
    uint8_t k = 0;
    char c;
    while (k < LCD_COLS && (c = (char)pgm_read_byte(s + k)) != 0) b[k++] = c;
    b[k] = 0;
    lcd_line(row, b);
}

static const char k_s_okgo[] PROGMEM = "OK=go  LEFT=esc";
static const char k_s_zero[] PROGMEM = "Zeroing...";
static const char k_s_adly[] PROGMEM = "Auto Delay...";
static const char k_s_lift[] PROGMEM = "Lift coil 30cm";
static const char k_s_bal[] PROGMEM = "Balance...";
static const char k_s_off[] PROGMEM = "OFF";

static void lcd_msg_P(PGM_P l0, PGM_P l1) {
    lcd_line_P(0, l0);
    if (l1) lcd_line_P(1, l1); else lcd_line(1, "");
}

#define CONTRAST_MAX      50
#define CONTRAST_DEFAULT  5

#if BOARD_VARIANT == BOARD_PI_77x70 && defined(__AVR__)
/* وقفه‌های naked و کوتاه (فقط sbi/cbi) تا لرزش زمانی نمونه‌برداری حداقل بماند */
ISR(TIMER0_OVF_vect, ISR_NAKED)  { __asm__ __volatile__ ("sbi %0, %1\n\treti" :: "I" (_SFR_IO_ADDR(PORTB)), "I" (LCD_CONTRAST_PIN)); }
ISR(TIMER0_COMPB_vect, ISR_NAKED) { __asm__ __volatile__ ("cbi %0, %1\n\treti" :: "I" (_SFR_IO_ADDR(PORTB)), "I" (LCD_CONTRAST_PIN)); }
#endif

/* v = 0..50 ، مثل اورجینال: عدد کمتر = نوشته پررنگ‌تر. 0 => VO ثابت 0V */
static void lcd_set_contrast(uint8_t v) {
    if (v > CONTRAST_MAX) v = CONTRAST_MAX;
    uint8_t duty = (uint8_t)(v * 4U);   /* 0..200 => 0..3.9V */
#if BOARD_VARIANT == BOARD_FLEZJOO5
    if (duty == 0) { TCCR0A &= ~((1<<COM0B1)|(1<<COM0B0)); PORTD &= ~(1<<LCD_CONTRAST_PIN); }
    else { OCR0B = duty; TCCR0A |= (1<<COM0B1); }
#else
    OCR0B = duty;
    if (duty == 0) { TIMSK0 = 0; PORTB &= ~(1<<LCD_CONTRAST_PIN); }
    else { TIFR0 = (1<<OCF0B)|(1<<TOV0); TIMSK0 = (1<<OCIE0B)|(1<<TOIE0); }
#endif
}

/* v = 0..10 ، 0 = خاموش کامل، 10 = روشن کامل */
static void lcd_set_backlight(uint8_t v) {
    if (v > 10) v = 10;
    if (v == 0 || v == 10) {
        TCCR0A &= ~((1<<COM0A1)|(1<<COM0A0));
        if (v) PORTD |= (1<<LCD_BACKLIGHT_PIN); else PORTD &= ~(1<<LCD_BACKLIGHT_PIN);
    } else {
        OCR0A = (uint8_t)((uint16_t)v * 25U);
        TCCR0A |= (1<<COM0A1);
    }
}

static void lcd_init(void) {
    TCCR0A = (1<<WGM01)|(1<<WGM00);
    TCCR0B = (1<<CS01);
    lcd_set_backlight(7);
    lcd_set_contrast(CONTRAST_DEFAULT);
    _delay_ms(50);
    PORTD &= ~(1<<LCD_RS_PIN);
    lcd_nibble(0x03); _delay_ms(5);
    lcd_nibble(0x03); _delay_us(150);
    lcd_nibble(0x03); _delay_us(150);
    lcd_nibble(0x02); _delay_us(150);
    lcd_byte(0x28, 0);
    lcd_byte(0x0C, 0);
    lcd_byte(0x06, 0);
    lcd_clear();
}

/* نشانگر منو و میترها ASCII هستند؛ نیازی به CGRAM، جدول glyph یا lcd_glyph7 نیست. */

/* ---------------------------- Keys ---------------------------------- */
static key_t    s_key_last = KEY_NONE;
static uint16_t s_key_hold;

static void keys_init(void) {
    DDRB  &= ~(1<<KEY_OK_PIN);
    PORTB |=  (1<<KEY_OK_PIN);
    DDRC  &= ~((1<<KEY_DOWN_PIN)|(1<<KEY_RIGHT_PIN)|(1<<KEY_UP_PIN)|(1<<KEY_LEFT_PIN));
    PORTC |=  ((1<<KEY_DOWN_PIN)|(1<<KEY_RIGHT_PIN)|(1<<KEY_UP_PIN)|(1<<KEY_LEFT_PIN));
}

static key_t keys_raw(void) {
    if (!(PINB & (1<<KEY_OK_PIN)))    return KEY_OK;
    if (!(PINC & (1<<KEY_UP_PIN)))    return KEY_UP;
    if (!(PINC & (1<<KEY_DOWN_PIN)))  return KEY_DOWN;
    if (!(PINC & (1<<KEY_LEFT_PIN)))  return KEY_LEFT;
    if (!(PINC & (1<<KEY_RIGHT_PIN))) return KEY_RIGHT;
    return KEY_NONE;
}

static key_t keys_get(uint8_t repeat) {
    key_t now = keys_raw();
    if (now == KEY_NONE) { s_key_last = KEY_NONE; s_key_hold = 0; return KEY_NONE; }
    if (now != s_key_last) {
        wdt_delay_ms(20);
        if (keys_raw() == now) { s_key_last = now; s_key_hold = 0; return now; }
        return KEY_NONE;
    }
    if (!repeat) return KEY_NONE;
    if (s_key_hold < 0xFFFF) s_key_hold++;
    if (s_key_hold == 25) return now;
    if (s_key_hold > 25 && (s_key_hold % 6) == 0) return now;
    return KEY_NONE;
}

static void keys_wait_release(void) {
    uint8_t stable = 0;
    while (stable < 3) {
        wdt_delay_ms(10);
        if (keys_raw() == KEY_NONE) stable++; else stable = 0;
    }
    s_key_last = KEY_NONE;
    s_key_hold = 0;
}

/* منتظر OK (برمی‌گرداند 1) یا LEFT برای لغو (برمی‌گرداند 0) */
static uint8_t keys_wait_ok(void) {
    keys_wait_release();
    for (;;) {
        key_t k = keys_get(0);
        if (k == KEY_OK)   { keys_wait_release(); return 1; }
        if (k == KEY_LEFT) { keys_wait_release(); return 0; }
        wdt_delay_ms(10);
    }
}

/* ---------------------------- Audio --------------------------------- */
/* صدا: تایمر2 CTC؛ لبه‌ها را خود سخت‌افزار روی OC2A می‌سازد (بدون لرزش).
 * ولوم 10: toggle خالص 50% مثل اورجینال. ولوم 1..9: پایه در هر تطابق set/clear می‌شود
 * و وقفه فقط طول بازه بعدی را می‌نویسد؛ اگر وقفه دیر برسد، لبه با FOC2A زده می‌شود. */
#define A_SET  ((1<<COM2A1) | (1<<COM2A0) | (1<<WGM21))
#define A_CLR  ((1<<COM2A1) | (1<<WGM21))
#define A_TGL  ((1<<COM2A0) | (1<<WGM21))
static volatile uint8_t s_a_hi, s_a_lo, s_a_per;
static uint8_t s_a_mode;   /* 0=خاموش 1=toggle 2=دیوتی */
static uint8_t s_a_cs;

ISR(TIMER2_COMPA_vect) {
    if (TCCR2A & (1<<COM2A0)) {            /* پایه همین الان HIGH شد */
        uint8_t h = s_a_hi;
        OCR2A = h; TCCR2A = A_CLR;
        if (!h || TCNT2 >= (uint8_t)(h - 1)) {   /* دیر رسیدیم (بدون سرریز در TCNT2==255): LOW همین حالا */
            TCCR2B |= (1<<FOC2A);
            TCCR2A = A_SET;
            uint8_t pr = s_a_per;
            if (!pr || TCNT2 >= (uint8_t)(pr - 1)) { TCNT2 = 0; pr = s_a_lo; }
            OCR2A = pr;
        }
    } else {                               /* پایه همین الان LOW شد */
        uint8_t lo = s_a_lo;
        OCR2A = lo; TCCR2A = A_SET;
        if (!lo || TCNT2 >= (uint8_t)(lo - 1)) {
            TCCR2B |= (1<<FOC2A);
            TCCR2A = A_CLR;
            TCNT2 = 0;
            OCR2A = s_a_hi;
        }
    }
}

static void audio_stop(void) {
    TIMSK2 = 0;
    TCCR2B = 0;
    TCCR2A = 0;
    PORTB &= ~(1<<AUDIO_PIN);
    s_audio_freq = 0;
    s_audio_vol = 0;
    s_a_mode = 0;
}

static void audio_init(void) {
    DDRB |= (1<<AUDIO_PIN);
    audio_stop();
}

/* دیوتی ولوم 1..9 (از 256): دامنه هارمونیک اول ≈ sin(pi*D)، گام‌ها تقریباً لگاریتمی */
static const uint8_t k_vol_duty[9] PROGMEM = { 5, 10, 15, 23, 33, 46, 61, 82, 102 };

static void audio_tone(uint16_t f) {
    static const uint16_t pres[5] PROGMEM = { 32, 64, 128, 256, 1024 };
    if (f < 40 || s_volume == 0) { audio_stop(); return; }
    if (f == s_audio_freq && s_volume == s_audio_vol) return;
    uint32_t ocr = 0;
    uint8_t k;
    for (k = 0; k < 5; k++) {
        ocr = F_CPU / ((uint32_t)pgm_read_word(&pres[k]) * (uint32_t)f * 2UL);   /* نیم‌دوره */
        if (ocr <= 127UL) break;   /* per = 2*ocr باید در uint8 جا شود (128 => سرریز) */
    }
    if (k >= 5) { k = 4; ocr = 127; }
    if (ocr < 4) ocr = 4;
    uint8_t cs = (uint8_t)(k + 3);   /* Timer2: 3=/32 4=/64 5=/128 6=/256 7=/1024 */
    uint8_t mode = (s_volume >= 10) ? 1 : 2;
    uint8_t per = (uint8_t)(ocr * 2U);          /* دوره کامل (تیک) */
    uint8_t hi = 0, lo = 0;
    if (mode == 2) {
        hi = (uint8_t)(((uint16_t)per * pgm_read_byte(&k_vol_duty[s_volume - 1]) + 128U) >> 8);
        if (hi < 2) hi = 2;
        lo = (uint8_t)(per - hi);
    }
    if (mode == s_a_mode && cs == s_a_cs) {
        if (mode == 1) {
            OCR2A = (uint8_t)(ocr - 1);
            if (TCNT2 > OCR2A) TCNT2 = 0;
        } else {
            uint8_t sreg = SREG; cli();
            s_a_hi = (uint8_t)(hi - 1); s_a_lo = (uint8_t)(lo - 1); s_a_per = (uint8_t)(per - 1);
            SREG = sreg;
        }
    } else {
        TIMSK2 = 0;
        TCCR2B = 0;
        TCNT2  = 0;
        PORTB &= ~(1<<AUDIO_PIN);
        if (mode == 1) {
            OCR2A  = (uint8_t)(ocr - 1);
            TCCR2A = A_TGL;
        } else {
            s_a_hi = (uint8_t)(hi - 1); s_a_lo = (uint8_t)(lo - 1); s_a_per = (uint8_t)(per - 1);
            OCR2A  = s_a_lo;
            TCCR2A = A_SET;
            TIFR2  = (1<<OCF2A);
            TIMSK2 = (1<<OCIE2A);
        }
        TCCR2B = cs;
        s_a_mode = mode;
        s_a_cs = cs;
    }
    s_audio_freq = f;
    s_audio_vol = s_volume;
}

static void audio_beep(uint16_t f, uint16_t ms) {
    audio_tone(f);
    wdt_delay_ms(ms);
    audio_stop();
}

/* ---------------------------- ADC ----------------------------------- */
/* SCOPE_TEST: PD7 (پایه 13) بالا = شروع تبدیل ADC، پایین = پایان تبدیل (هم‌زمان با کلاک ADC) */
static inline uint16_t adc_conv(void) {
#ifdef SCOPE_TEST
    PORTD |= (1<<7);
#endif
    ADCSRA |= (1<<ADSC);
    while (ADCSRA & (1<<ADSC)) ;
#ifdef SCOPE_TEST
    PORTD &= ~(1<<7);
#endif
    return ADC;
}

static void adc_init(void) {
    ADMUX  = (1<<REFS0) | ADC_CH_SIGNAL;
    ADCSRB = 0;                                   /* Free-Running trigger (ADTS2:0 = 0) */
    ADCSRA = (1<<ADEN) | ADC_PRESCALER_BITS;
    (void)adc_conv();
}

static uint16_t bat_raw16_to_mv(uint16_t sum16) {
    uint32_t mv = ((uint32_t)sum16 * 5000UL) / (1024UL * BAT_SUM_N);
    mv = (mv * BAT_DIV_NUM) / BAT_DIV_DEN;
    return (mv > 30000UL) ? 30000U : (uint16_t)mv;
}

/* فقط قبل از فعال شدن وقفه نمونه‌برداری */
static uint16_t battery_read_direct(void) {
    uint16_t s = 0;
    ADMUX = (1<<REFS0) | ADC_CH_BAT;
    (void)adc_conv();
    for (uint8_t i = 0; i < BAT_SUM_N; i++) s += adc_conv();
    ADMUX = (1<<REFS0) | ADC_CH_SIGNAL;
    (void)adc_conv();
    return bat_raw16_to_mv(s);
}

#ifdef LAT_PROBE
volatile uint16_t g_lat_min = 0xFFFF, g_lat_max;
#endif
/* ======================= Sampling ISR ================================ */
static inline void x3_blank_cycles(uint8_t phase)
{
    uint8_t n = phase;
    __asm__ __volatile__(
        "nop\n\t" "nop\n\t" "nop\n\t" "nop\n\t" "nop\n\t" "nop\n\t"
        "nop\n\t" "nop\n\t" "nop\n\t" "nop\n\t" "nop\n\t"
        "ldi r24, 2\n\t" "ldi r25, 0\n\t"
        "1: sbiw r24, 1\n\t" "brne 1b\n\t"
        "2: subi %0, 1\n\t" "breq 3f\n\t"
        "nop\n\t" "nop\n\t" "nop\n\t" "nop\n\t" "nop\n\t" "nop\n\t" "nop\n\t"
        "ldi r24, 5\n\t" "ldi r25, 0\n\t"
        "4: sbiw r24, 1\n\t" "brne 4b\n\t"
        "rjmp 2b\n\t" "3:\n\t"
        : "+d" (n) : : "r24", "r25", "cc");
}

/* x3 pre-arm: run before the PB2 turn-off, wait for OCR1B, then start the
 * first conversion on the x3 phase grid.  The original x3 first blank is
 * 30 CPU cycles and each following phase adds 32 cycles (x3 3.35 listing
 * 0x0988..0x09AC).  v16 enters this code through TIMER1_COMPA and its wait
 * loop has five cycles less lead-in than the x3 poll path, so the entry
 * block below is 11 NOPs + the original loop, not 6 NOPs.  Each repeat adds
 * one extra NOP as well: with the old 6/6 NOP arrangement avr8js measured
 * phase-1 S&H at 1.65 us and a 31-cycle (1.55 us) phase step, which shifted
 * the whole 98-point coil curve and moved the coil-check index.  This
 * arrangement measures 1.90 us / 1.60 us, matching x3 FULL. */
ISR(TIMER1_COMPA_vect) {
    uint8_t ph = s_et_ph;
    while ((int16_t)(TCNT1 - OCR1B) < 0) { }
    x3_blank_cycles(ph);
    ADCSRA = (uint8_t)((1<<ADEN) | (1<<ADSC) | (1<<ADIF) | ADC_PRESCALER_BITS);
}

ISR(TIMER1_COMPB_vect) {
    {   /* جبران تأخیر ورود وقفه (مثلاً وقتی وقفه صدا در جریان بوده): زمان از لبه خاموشی TX */
        uint16_t it = 1U + (uint16_t)s_isr_delay_us * ITER_PER_US;
        if (TCCR1B & (1<<CS10)) { delay_iter(it); }
        else {
            uint16_t lat = TCNT1 - OCR1B;
#ifdef LAT_PROBE
            if (lat < g_lat_min) g_lat_min = lat;
            if (lat > g_lat_max) g_lat_max = lat;
#endif
            if (lat > ISR_LAT_BASE) {
                uint16_t c = (lat - ISR_LAT_BASE) * 2U;    /* 1 تیک (0.4us) = 2 حلقه */
                it = (it > c + 1U) ? (uint16_t)(it - c) : 1U;
            }
            delay_iter(it);
        }
    }
    {   /* x3: 7 single conversions per phase, 14 phases, 98-point curve. */
        uint8_t ph = s_et_ph;
        if (ph == 1) s_et_seq |= 1u;
        uint8_t k = (uint8_t)(ph - 1), nc = 7;   /* x3 phases 1..14; phase 0 is pre-off */
#ifdef SCOPE_TEST
        PORTD |= (1<<7);
#endif
        uint8_t t0a = TCCR0A, t0b = TCCR0B;   /* x3: stop LCD PWM during the burst */
        TCCR0A = 0; TCCR0B = 0;
        /* first conversion is pre-armed by TIMER1_COMPA at off+1.5us+1.6us*ph */
        for (uint8_t j = 0; j < nc; j++) {
            while (!(ADCSRA & (1<<ADIF))) ;
            uint16_t v = ADC;
            if (j + 1 < nc) {
                __asm__ __volatile__("nop\n\tnop\n\tnop");
                ADCSRA = (uint8_t)((1<<ADEN) | (1<<ADSC) | (1<<ADIF) | ADC_PRESCALER_BITS);
            } else {
                ADCSRA = (uint8_t)((1<<ADEN) | (1<<ADIF) | ADC_PRESCALER_BITS);
            }
            uint16_t raw = v & ET_RAW_MASK;
            if (raw >= ADC_SAT_RAW || raw <= ADC_SAT_LO) { raw |= ET_SAT_BIT; s_acc_sat++; }
            s_et_pub[k] = raw;
            k += ET_PHASES;
        }
        TCCR0A = t0a; TCCR0B = t0b;   /* x3: restore LCD PWM */
#ifdef SCOPE_TEST
        PORTD &= ~(1<<7);
#endif
        if (++s_et_ph > ET_PHASES) {
            uint16_t sm[TAP_COUNT] = { 0, 0, 0, 0 };
            uint8_t  sn[TAP_COUNT] = { 0, 0, 0, 0 };
            s_et_ph = 1;
            uint8_t ps = (uint8_t)((s_pub_seq + 1) | 1u);
            s_pub_seq = ps;
            for (uint8_t q = 0; q < ET_N; q++) {
                uint16_t r = s_et_pub[q];
                if (!(r & ET_SAT_BIT)) { uint8_t b = (uint8_t)(q / PT_BIN); if (b < TAP_COUNT) { sm[b] += r; sn[b]++; } }
            }
            for (uint8_t i = 0; i < TAP_COUNT; i++) { s_pub.sum[i] = sm[i]; s_pub.n[i] = sn[i]; }
            s_pub.sat = s_acc_sat;
            s_pub.ch  = 0;
            s_acc_sat = 0;
            s_et_seq++;                                   /* even = published */
            s_pub_seq = (uint8_t)(ps + 1u);
        }
    }

    if (++s_bat_div >= BAT_EVERY_PULSES) {
        s_bat_div = 0;
        ADMUX = (1<<REFS0) | ADC_CH_BAT;
        (void)adc_conv();
        s_bat_acc += adc_conv();
        ADMUX = (1<<REFS0) | ADC_CH_SIGNAL;
        (void)adc_conv();                /* تخلیه خازن S&H پس از تغییر کانال از باتری به سیگنال */
        if (++s_bat_cnt >= BAT_SUM_N) {
            uint8_t bs = (uint8_t)((s_bat_seq + 1) | 1u);
            s_bat_seq = bs;
            s_bat_pub = s_bat_acc;
            s_bat_acc = 0;
            s_bat_cnt = 0;
            s_bat_seq = (uint8_t)(bs + 1u);
        }
    }
}

/* خواندن فریم بدون cli (seqlock) تا زمان‌بندی وقفه دقیق بماند */
/* seqlock: وقفه شمارهٔ فرد را هنگام نوشتن و شمارهٔ زوج را بعد از اتمام میگذارد.
   خواننده بدون cli قاب پارهای نمیپذیرد (v16.19 امکان قاب پارهای داشت). */
static uint8_t frame_get(frame_t *f) {
    uint8_t guard = 64;      /* اگر وقفه از کار افتاد، به جای هنگ کردن «بینهایت» برگرد */
    for (;;) {
        uint8_t s = s_pub_seq;
        if (s & 1) { wdt_reset(); if (--guard == 0) return 0; continue; }
        if (s == s_seen_seq) return 0;
        for (uint8_t i = 0; i < TAP_COUNT; i++) { f->sum[i] = s_pub.sum[i]; f->n[i] = s_pub.n[i]; }
        f->sat = s_pub.sat;
        f->ch  = s_pub.ch;
        if (s_pub_seq == s) { s_seen_seq = s; return 1; }
        wdt_reset();
        if (--guard == 0) return 0;
    }
}

static uint8_t battery_poll(void) {
    uint8_t guard = 64;
    for (;;) {
        uint8_t s = s_bat_seq;
        if (s & 1) { wdt_reset(); if (--guard == 0) return 0; continue; }
        if (s == s_bat_seen) return 0;
        uint16_t v = s_bat_pub;
        if (s_bat_seq != s) { wdt_reset(); if (--guard == 0) return 0; continue; }
        s_bat_seen = s;
        uint16_t mv = bat_raw16_to_mv(v);
        s_bat_mv = s_bat_mv ? (uint16_t)(((uint32_t)s_bat_mv * 3U + mv) / 4U) : mv;
        return 1;
    }
}

/* ---------------------------- TX (Timer1) --------------------------- */
static uint16_t pw_max_for(uint16_t pps) {
    uint32_t m = MAX_DUTY_US_PER_SEC / (pps ? pps : 1);
    if (m > TX_PW_MAX_US) m = TX_PW_MAX_US;
    m -= m % TX_PW_STEP_US;
    return (uint16_t)m;
}

static uint8_t delay_eff(void) {
    uint16_t d = (uint16_t)cfg.delay_us;
    return (uint8_t)((d > DELAY_MAX_US) ? DELAY_MAX_US : d);
}

static void tx_apply(void) {
    uint16_t pps = cfg.frequency;
    uint16_t pw  = cfg.pulse_width;
    uint8_t  d64 = ((F_CPU / (8UL * pps)) > 65536UL);
    uint32_t tick_hz = F_CPU / (d64 ? 64UL : 8UL);
    uint32_t period  = tick_hz / pps;
    if (period > 12UL) period -= 12UL;   /* x3 fixed timer offset: 200 Hz -> 4995.2 us */
    if (period > 65536UL) period = 65536UL;
    uint16_t top = (uint16_t)(period - 1UL);
    uint32_t pwt = ((uint32_t)pw * tick_hz + 500000UL) / 1000000UL;
    if (pwt < 1UL) pwt = 1UL;
    if (pwt >= top) pwt = top - 1U;
    uint8_t cs = d64 ? ((1<<CS11)|(1<<CS10)) : (1<<CS11);
    static uint16_t s_tx_pps, s_tx_pw;
    static uint8_t s_tx_delay, s_tx_valid;
    uint8_t de = delay_eff();
    if (s_tx_valid && pps == s_tx_pps && pw == s_tx_pw &&
        de == s_tx_delay && (TCCR1B & cs)) return;
    s_tx_pps = pps; s_tx_pw = pw; s_tx_delay = de; s_tx_valid = 1;

    s_frame_ms = (uint16_t)(((uint32_t)ET_PHASES * 1000UL) / pps);
    if (s_frame_ms < 1) s_frame_ms = 1;

    uint8_t sreg = SREG;
    cli();
    TIMSK1 = 0;
    TCCR1B = 0;
    TCCR1A = 0;
    TCNT1  = 0;
    OCR1B  = (uint16_t)pwt;
    ICR1   = top;
#if TX_POLARITY_INVERTED
    TCCR1A = (1<<COM1B1) | (1<<COM1B0) | (1<<WGM11);
#else
    TCCR1A = (1<<COM1B1) | (1<<WGM11);
#endif
    TCCR1B = (1<<WGM13) | (1<<WGM12);
    OCR1B  = (uint16_t)pwt;
    {
        uint32_t prearm = (tick_hz * 25UL + 999999UL) / 1000000UL;   /* 25us lead */
        OCR1A = (uint16_t)(((uint32_t)pwt > prearm) ? ((uint32_t)pwt - prearm) : 1U);
    }
    s_et_ph = 1;
    s_acc_sat = 0;
    s_isr_delay_us = de;
    TIFR1  = (1<<OCF1B) | (1<<OCF1A);
    TIMSK1 = (1<<OCIE1B) | (1<<OCIE1A);
    TCCR1B |= cs;
    SREG = sreg;
}

static uint8_t frame_wait(frame_t *f) {
    uint32_t guard = ((uint32_t)s_frame_ms * 3UL + 60UL) * 10UL;
    while (!frame_get(f)) {
        wdt_reset();
        _delay_us(100);
        if (--guard == 0) {
            tx_apply();
            return 0;
        }
    }
#if POWER_LIMIT
    demo_add_ms(s_frame_ms);
#endif
    return 1;
}

/* ---------------------------- Settings / EEPROM --------------------- */
static void soil_type_apply(uint8_t t) {
    switch (t) {
        case 0:
            cfg.delay_us = 10; cfg.ground = 8; cfg.speed = 5;
 cfg.frequency = 150; cfg.pulse_width = 150;
            break;
        case 2:
            cfg.delay_us = 6; cfg.ground = 4; cfg.speed = 7;
 cfg.frequency = 250; cfg.pulse_width = 150;
            break;
        default:
            cfg.delay_us = 0; cfg.ground = 5; cfg.speed = 6;
 cfg.frequency = 200; cfg.pulse_width = 160;  /* x3 3.35 FULL EEPROM: 200 Hz / 160 us */
            break;
    }
    if (cfg.pulse_width > pw_max_for(cfg.frequency)) cfg.pulse_width = pw_max_for(cfg.frequency);
}

static void settings_defaults(void) {
    memset(&cfg, 0, sizeof(cfg));
    cfg.version     = EEPROM_VERSION;
    cfg.integral    = INTEG_DEFAULT_US;
    cfg.depth_ref_cm = 10;
    cfg.auto_mode   = 1;
    cfg.sens        = 13;
    cfg.contrast    = CONTRAST_DEFAULT;
    cfg.backlight   = 7;
    cfg.tone        = TONE_DEFAULT;
    cfg.audio_disc  = 1;
    cfg.mf          = 0;
    cfg.soil_type   = 1;
    cfg.soil_reject = 2;
    soil_type_apply(1);
    cfg.iron_reject = IRON_SET_DEFAULT;
    s_dirty = 1;
}

static void model_sanitize(model_t *m) {
    if (m->valid != 1) memset(m, 0, sizeof(*m));
}

static void settings_clamp(void) {
    if (cfg.frequency < TX_PPS_MIN || cfg.frequency > TX_PPS_MAX) cfg.frequency = TX_PPS_DEFAULT;
    if (cfg.pulse_width < TX_PW_MIN_US || cfg.pulse_width > TX_PW_MAX_US) cfg.pulse_width = TX_PW_DEFAULT_US;
    if (cfg.pulse_width > pw_max_for(cfg.frequency)) cfg.pulse_width = pw_max_for(cfg.frequency);
    if (cfg.delay_us > DELAY_MAX_US) cfg.delay_us = 20;
    if (cfg.integral < INTEG_MIN_US || cfg.integral > INTEG_MAX_US) cfg.integral = INTEG_DEFAULT_US;
    if (cfg.ground > 10) cfg.ground = 5;
    if (cfg.speed < 1 || cfg.speed > 10) cfg.speed = 6;
    if (cfg.iron_reject > IRON_SET_MAX) cfg.iron_reject = IRON_SET_DEFAULT;
    if (cfg.soil_reject > 9) cfg.soil_reject = 0;
    if (cfg.depth_ref_cm < 2 || cfg.depth_ref_cm > 60) cfg.depth_ref_cm = 10;
    if (cfg.depth_ref_amp < 0) cfg.depth_ref_amp = 0;
    if (cfg.sens < SENS_MIN || cfg.sens > SENS_MAX) cfg.sens = 13;
    if (cfg.contrast > CONTRAST_MAX) cfg.contrast = CONTRAST_DEFAULT;
    if (cfg.backlight > 10) cfg.backlight = 7;
    if (cfg.tone < 1 || cfg.tone > 12) cfg.tone = TONE_DEFAULT;
    if (cfg.gold_mode > 2) cfg.gold_mode = 0;
    if (cfg.auto_mode > 1) cfg.auto_mode = 1;
    if (cfg.gold_next >= GOLD_MODEL_COUNT) cfg.gold_next = 0;
    if (cfg.depth_a2 < 0 || cfg.depth_a2 > DEPTH_A2_MAX) cfg.depth_a2 = 0;
    if (cfg.coil_cm > 99) cfg.coil_cm = 0;
    cfg.audio_disc = 1;                 /* v16.16: Audio Mode از منو حذف شد؛ صدای جدای طلا همیشه فعال */
    if (cfg.soil_type > 2) cfg.soil_type = 1;
    cfg.mf = 0;                 /* رزرو سازگاری EEPROM */
    if (cfg.metal_sign > 1 || cfg.metal_sign < -1) cfg.metal_sign = 0;
    for (uint8_t i = 0; i < GOLD_MODEL_COUNT; i++) model_sanitize(&cfg.gold[i]);
    model_sanitize(&cfg.soil);
    if (cfg.ns_count > NS_MAX) cfg.ns_count = 0;
}

static uint16_t crc16_ccitt(const uint8_t *d, uint16_t len) {
    uint16_t crc = 0xFFFF;
    while (len--) {
        crc ^= (uint16_t)(*d++) << 8;
        for (uint8_t i = 0; i < 8; i++)
            crc = (crc & 0x8000) ? (uint16_t)((crc << 1) ^ 0x1021) : (uint16_t)(crc << 1);
    }
    return crc;
}

static void settings_save(void) {
    wdt_reset();
    cfg.version = EEPROM_VERSION;
    uint16_t crc = crc16_ccitt((const uint8_t *)&cfg, sizeof(cfg));
    eeprom_update_block(&cfg, (void *)(uintptr_t)EEPROM_BASE, sizeof(cfg));
    eeprom_update_word((uint16_t *)(uintptr_t)(EEPROM_BASE + sizeof(cfg)), crc);
    eeprom_update_word((uint16_t *)(uintptr_t)0, EEPROM_MAGIC);
    wdt_reset();
    s_dirty = 0;
    s_idle_ms = 0;
}

static void settings_load(void) {
    uint8_t ok = 0;
    if (eeprom_read_word((const uint16_t *)(uintptr_t)0) == EEPROM_MAGIC) {
        eeprom_read_block(&cfg, (const void *)(uintptr_t)EEPROM_BASE, sizeof(cfg));
        uint16_t crc = eeprom_read_word((const uint16_t *)(uintptr_t)(EEPROM_BASE + sizeof(cfg)));
        ok = (cfg.version == EEPROM_VERSION || cfg.version == 33 || cfg.version == 32 || cfg.version == 31) &&
             (crc == crc16_ccitt((const uint8_t *)&cfg, sizeof(cfg)));
    }
    if (!ok) {
        settings_defaults();
        s_settings_reset = 1;
        return;
    }
    s_dirty = 0;
    if (cfg.version == 31) {           /* v16.16: Iron Gate پیش‌فرض قدیمی 20 => 14 (بقیه تنظیمات و کالیبره‌ها حفظ می‌شوند) */
        if (cfg.iron_reject == 20) cfg.iron_reject = IRON_SET_DEFAULT;
        s_dirty = 1;
    }
    if (cfg.version != EEPROM_VERSION) {   /* v16.18: تون پیش‌فرض قدیمی 5 => 8 (پیش‌فرض اورجینال) */
        if (cfg.tone == 5) cfg.tone = TONE_DEFAULT;
        cfg.version = EEPROM_VERSION;
        s_dirty = 1;
    }
    settings_clamp();
}

/* ---------------------------- DSP ----------------------------------- */
static int16_t median3(int16_t a, int16_t b, int16_t c) {
    if (a > b) { int16_t t = a; a = b; b = t; }
    if (b > c) { b = c; }
    return (a > b) ? a : b;
}

static uint16_t log2q8(uint32_t x) {
    if (!x) return 0;
    uint8_t p = 31;
    while (!(x & (1UL << p))) p--;
    uint32_t fr = (p >= 8) ? ((x >> (p - 8)) & 0xFFUL) : ((x << (8 - p)) & 0xFFUL);
    uint16_t corr = (uint16_t)((fr * (256UL - fr) * 88UL) >> 16);
    return (uint16_t)(((uint16_t)p << 8) + fr + corr);
}

static uint16_t isqrt32(uint32_t x) {
    uint32_t r = 0, b = 1UL << 30;
    while (b > x) b >>= 2;
    while (b) {
        if (x >= r + b) { x -= r + b; r = (r >> 1) + b; } else r >>= 1;
        b >>= 2;
    }
    return (uint16_t)r;
}

/* 2^(l/256) * 256 */
static uint32_t pow2q8(int32_t l) {
    int8_t ip = (int8_t)clamp32(l >> 8, -8, 8);
    uint32_t f = (uint32_t)(l & 255);
    uint32_t m = 256UL + ((f * (172UL + ((f * 84UL) >> 8))) >> 8);
    return (ip >= 0) ? (m << ip) : (m >> -ip);
}

static void dsp_reset(void) {
    memset(s_hist, 0, sizeof(s_hist));
    memset(s_lp, 0, sizeof(s_lp));
    memset(s_raw, 0, sizeof(s_raw));
    memset(s_med, 0, sizeof(s_med));
    memset(s_nf_dl, 0, sizeof(s_nf_dl));
    memset(s_ds.gb_k, 0, sizeof(s_ds.gb_k));
    s_nf_di = 0;
    s_hist_pos = 0;
    s_hist_fill = 0;
    s_bp_prev = 0; s_bp_noise = (int16_t)(BUMP_NOISE_INIT << 4); s_bump = 0;
    s_nf = NF_INIT;
    s_learn = LEARN_FRAMES;
    /* v16.20: پس از هر Balance/منو پنجرهٔ بالانس برای ادامه (نه شروع) باز می‌ماند و
       قفل سریع LMS فعال می‌شود تا کویلِ کمی بلندشده هدف تلقی نشود. */
    s_lift_fr = 0; s_gb_fr = 0; s_lift_mv = 0;
    s_lift_hold = 1;
}

static void detect_reset(void) {
    s_negc = 0; s_negst = 0;
    s_active = 0; s_act_ms = 0; s_mt_ms = 0; s_nf_hold = 0; s_nf_cont = 0;
    s_fe_init = 0; s_tid_init = 0; s_det_conf = 0;
    s_raw_iron = 0; s_t8lev = 0; s_vco_f = 0; s_gt_hc = 0;
    s_cls_stable = CLS_NONE;
    s_cls_cand = CLS_NONE;
    s_cand_cnt = 0;
    s_id_n = 0; s_id_hist[0] = s_id_hist[1] = s_id_hist[2] = 0;
}

static int32_t threshold_now(void);

static int32_t thr_of_nf(int32_t nf) {
    uint8_t ds = (uint8_t)(SENS_MAX - cfg.sens);
    /* v16.19P: آستانهٔ CFAR پایینتر (base و ضریب نویز هر دو کم شدند)؛
       جبران آلارم کاذب با تأیید 2 فریم پیاپی + پسماند خروج انجام میشود. */
    int32_t base = 2L + (int32_t)(ds >> 1);   /* کف آستانه حتی وقتی نویز یادگرفتهشده پایین بیاید */
    int32_t nthr = (nf * (10L + (int32_t)ds * 2L)) >> 7;
    int32_t t = (base > nthr) ? base : nthr;
    return (t > THR_MAX) ? THR_MAX : t;
}

static void dsp_frame(const frame_t *f, dsp_t *o) {
    uint8_t nmin = f->n[0];
    for (uint8_t i = 1; i < TAP_COUNT; i++) if (f->n[i] < nmin) nmin = f->n[i];
    o->ovl = (nmin == 0) || (f->sat > (ET_N / 4));
    o->strength = 0; o->st0 = 0; o->s4 = 0; o->id10 = -1; o->fe = -1; o->sign = 1;
    if (nmin == 0) return;

    s_integ_taps = 1 + (cfg.integral > TAP_T1_US) + (cfg.integral > TAP_T2_US) + (cfg.integral > TAP_T3_US);
    uint8_t sh = pgm_read_byte(&k_speed_lp[cfg.speed - 1]);
    if (s_pinpoint && sh < 2) sh = 2;
    if (s_hist_fill < 3) s_hist_fill++;

    /* زوال سریع افزایش آستانهٔ ضربه (حداکثر 2 فریم، برخلاف 0.3..0.5s نسخهٔ قدیم) */
    if (s_bump) s_bump = (int16_t)(s_bump >> 1);

    for (uint8_t i = 0; i < TAP_COUNT; i++) {
        uint8_t ni = f->n[i];
        int16_t avg = (int16_t)(((uint16_t)(f->sum[i] << 2) + (ni >> 1)) / ni);
        int16_t d = avg - (int16_t)((s_base[i] + 2048L) >> 12);
        s_hist[i][s_hist_pos] = d;
        int16_t m = (s_hist_fill >= 3 && cfg.speed <= 5)
                  ? median3(s_hist[i][0], s_hist[i][1], s_hist[i][2]) : d;
        s_med[i] = m;
        s_raw[i] += (((int32_t)m * 16) - s_raw[i]) >> sh;   /* Q6 (ضرب بهجای شیفت علامتدار) */
    }
    if (++s_hist_pos >= 3) s_hist_pos = 0;
    if (s_gb_fr < 255) s_gb_fr++;                      /* v16.20: پنجرهٔ قفل سریع LMS */

    /* ---- بالانس خاک تطبیقی LMS (بدون ضرب/تقسیم 64 بیتی) ----
       مرجع = تپ دیررس؛ مؤلفهٔ مشترک خاک/هام از تپهای اولیه کم میشود،
       هدف سریع چون فقط در تپهای اولی هست باقی میماند. ضرایب فقط زمانی
       یاد گرفته میشوند که هدفی در کار نباشد. */
    int16_t ref4 = (int16_t)(s_raw[TAP_COUNT - 1] >> 2);   /* Q4 (±2048 ADC > 10-bit) */
    int32_t learn_gate = threshold_now();
    /* v16.20: داخل پنجرهٔ بالانس، LMS مجاز است (هدف اعلام نمی‌شود) تا مؤلفهٔ مشترک
       حرکت کویل با ضریب تپ‌ها حذف شود؛ پس از بازگشت کویل نیز همین ضرایب برمی‌گردند. */
    if (cfg.ground && !s_pinpoint && !o->ovl && !s_active && !s_nf_hold &&
        abs32((int32_t)ref4) > 8 &&
        (abs32(s_raw[0] + s_raw[1]) >> 4) <= (learn_gate << 3)) {
        for (uint8_t i = 0; i < TAP_COUNT - 1; i++) {
            int16_t e = (int16_t)((s_raw[i] >> 2) - (((int32_t)s_ds.gb_k[i] * ref4) >> 8));
            int32_t corr = (int32_t)e * ref4;
            int16_t k = s_ds.gb_k[i];
            /* v16.20: در 400ms اول پس از Balance، LMS با گام 8 برابر قفل می‌شود تا
               اختلاف کوچک باقی‌ماندهٔ زمین در چند فریم حذف شود (لبهٔ کند نزدیک/بالا بردن کویل). */
            uint8_t step = (s_gb_fr < GB_TRACK_FR) ? (uint8_t)(GB_LMS_STEP << 3) : (uint8_t)GB_LMS_STEP;
            if (corr > GB_LMS_DEAD) { k = (int16_t)(k + step); if (k > GB_K_MAX_Q8) k = GB_K_MAX_Q8; }
            else if (corr < -GB_LMS_DEAD) { k = (int16_t)(k - step); if (k < 0) k = 0; }
            s_ds.gb_k[i] = k;
        }
    }
    for (uint8_t i = 0; i < TAP_COUNT - 1; i++)
        s_lp[i] = s_raw[i] - (((int32_t)s_ds.gb_k[i] * ref4) >> 6);
    s_lp[TAP_COUNT - 1] = s_raw[TAP_COUNT - 1];

    /* ---- v16.20: پنجرهٔ «بالا بردن کویل» ----
       حرکت کویل پلهٔ یکنواخت (تخت) روی همهٔ تپ‌ها می‌گذارد (|t0 - t3| <= 20% |t0|).
       بررسی روی s_raw انجام می‌شود تا تحت تأثیر تفریق LMS قرار نگیرد.
       فلزات بزرگ/کند مثل نقره و شمش طلا (tau=80..100us) همچنان افت >= 35% دارند،
       پس به اشتباه به عنوان حرکت کویل حذف نمی‌شوند. */
    uint8_t lift = 0;
    if (!s_pinpoint && !o->ovl) {
        int32_t l0 = abs32(s_raw[0]);
        lift = (l0 > 8 && abs32(s_raw[0] - s_raw[3]) * 5 <= l0);
        if (lift) {
            s_lift_hold = 1; s_lift_fr = 0; s_gb_fr = 0; s_lift_mv = 1;
        } else if (s_lift_hold) {
            s_lift_mv = 0;
            if (s_lift_fr < LIFT_MAX_FR) s_lift_fr++;
            if (s_lift_fr >= LIFT_SETTLE_FR && (l0 < 16 || s_lift_fr >= LIFT_MAX_FR))
                s_lift_hold = s_lift_fr = 0;
        }
        o->lift = lift;
    } else {
        o->lift = 0; s_lift_mv = 0;
    }

    /* ---- ضربهٔ کویل: پرش ناگهانی تپهای دیررس => افزایش کوتاه آستانه ---- */
    if (!s_pinpoint && !o->ovl) {
        int16_t bc = (int16_t)(s_med[TAP_COUNT - 2] + s_med[TAP_COUNT - 1]);
        int32_t jmp = abs32((int32_t)bc - s_bp_prev);
        int32_t lim = BUMP_MIN + (((int32_t)BUMP_NOISE_K * s_bp_noise) >> 4);
        if (jmp > lim) {
            int16_t add = (int16_t)clamp32(jmp * BUMP_GAIN, 0, BUMP_MAX);
            if (add > s_bump) s_bump = add;
        } else if (!s_bump) {
            s_bp_noise += (int16_t)((((int32_t)jmp << 4) - s_bp_noise) >> 5);
        }
        s_bp_prev = bc;
    }

    int32_t sn = 0, s4 = 0;
    for (uint8_t i = 0; i < TAP_COUNT; i++) {
        if (i < s_integ_taps) sn += s_lp[i];
        s4 += s_lp[i];
    }
    int32_t stg = abs32(sn) >> 4;
    o->st0 = stg;
    /* عمق: آستانهٔ CFAR پایینتر + تأیید 2 فریمهای + حذف خاک LMS؛
       پنجرهٔ اضافی (که در v16.19 آلارم کاذب را زیاد میکرد) حذف شد. */
    o->strength = stg;
    o->s4 = s4 / 16;
    o->sign = (s4 >= 0) ? 1 : -1;

    /* FE و ID پشتیبان از تپها (اکنون روی سیگنال خاک-حذفشده، دقیقتر) */
    int32_t a[TAP_COUNT];
    for (uint8_t i = 0; i < TAP_COUNT; i++) a[i] = (o->sign > 0) ? s_lp[i] : -s_lp[i];
    if (a[0] > 16) {
        if (a[3] >= FE_MIN_Q6 && a[1] > a[3] && a[0] > a[1]) {
            int32_t e = (int32_t)log2q8((uint32_t)a[0]) - (int32_t)log2q8((uint32_t)a[1]);
            int32_t l = (int32_t)log2q8((uint32_t)a[1]) - (int32_t)log2q8((uint32_t)a[3]);
            if (e < 1) e = 1;
            o->fe = (l <= 0) ? 400 : (int16_t)clamp32(((int32_t)FE_K * 100L * e) / l, 0, 400);
        }
        if (a[1] >= (FE_MIN_Q6 / 2) && a[0] > a[1]) {
            int32_t e = (int32_t)log2q8((uint32_t)a[0]) - (int32_t)log2q8((uint32_t)a[1]);
            if (e < 1) e = 1;
            int32_t t10 = clamp32(59096L / e, 1, 30000);
            o->id10 = (int16_t)clamp32(((140L * ((int32_t)log2q8((uint32_t)t10) - 850L)) >> 8) + 100L, 0, 990);
        }
    }
}

static int32_t threshold_now(void) {
    int32_t t = thr_of_nf(s_nf) + s_bump;
    return (t > THR_MAX) ? THR_MAX : t;
}

/* هدف ضعیف (st > thr): 8 برابر کندتر؛ هدف قوی (st > 1.5*thr): فریز تا هدف در خاک جذب نشود.
   فریز حداکثر ~8 ثانیه؛ بعد (تغییر واقعی خاک) آهسته دنبال می‌شود تا صدای دائمی نماند */
/* v16.10: یادگیری نویز بدون «پمپ» شدن آستانه.
   قبلاً سیگنال زیر آستانه (لبه نزدیک شدن هدف یا طلای ضعیف) تا thr/2 در نویز جمع می‌شد؛ چون thr/2 حدود 3 برابر
   میانگین نویز است، نویز و آستانه با خودِ هدف بالا می‌رفتند و هدف هیچ‌وقت از آستانه رد نمی‌شد.
   حالا: هر سیگنال بالای 3 برابر نویز (یا هدف فعال) یادگیری را NF_HOLD_MS متوقف می‌کند و نمونه با 8 فریم تأخیر
   یاد گرفته می‌شود؛ فقط اگر توقف بیش از ACT_NOISE_MS طول بکشد (تداخل دائمی) آهسته تطبیق می‌یابد */
static void nf_learn(int32_t s0, int32_t thr) {
    /* v16.20: در پنجرهٔ «بالا بردن کویل» نویز یاد گرفته نمی‌شود؛ در پنجرهٔ بازگشت (settle)
       آستانه با شیفت تندتر جمع می‌شود تا سنس کاذبِ پس از بلند کردن کویل باقی نماند. */
    if (s0 > THR_MAX) s0 = THR_MAX;
    int32_t old = s_nf_dl[s_nf_di];
    s_nf_dl[s_nf_di] = (int16_t)s0;
    s_nf_di = (uint8_t)((s_nf_di + 1) & (NF_DLY - 1));
    if (s_lift_hold) {
        if (s_lift_mv || !s_lift_fr) {
            s_nf_hold = (uint16_t)((NF_HOLD_MS + s_frame_ms - 1) / s_frame_ms) + NF_DLY;
            if (s_nf_cont < 60000U) s_nf_cont += s_frame_ms;
            return;
        }
        s_nf += ((s0 * 16) - s_nf) >> LIFT_SETTLE_SH;
        if (s_nf < (NF_INIT / 2)) s_nf = (NF_INIT / 2);
        return;
    }
    int32_t gate = ((s_nf * 3) >> 4) + 2;
    if (s_active || s0 > gate) {
        s_nf_hold = (uint16_t)((NF_HOLD_MS + s_frame_ms - 1) / s_frame_ms) + NF_DLY;
        if (s_nf_cont < 60000U) s_nf_cont += s_frame_ms;
    } else if (s_nf_hold) {
        s_nf_hold--;
    } else {
        s_nf_cont = 0;
    }
    int32_t sc;
    uint8_t sh;
    if (!s_nf_hold) { sc = (old > gate) ? gate : old; sh = 6; }
    else if (s_nf_cont > ACT_NOISE_MS && (s0 < 3 * thr || s_nf_cont > ACT_LOCK_MS)) { sc = (s0 > 2 * thr) ? 2 * thr : s0; sh = 7; }   /* v16.11: هدف قوی ثابت یاد گرفته نمی‌شود */
    else return;
    s_nf += ((sc * 16) - s_nf) >> sh;
    /* v16.19P: جلوگیری از فروپاشی تخمین نویز روی زمین خیلی آرام (آلارم کاذب) */
    if (s_nf < (NF_INIT / 2)) s_nf = (NF_INIT / 2);
}
static void ground_track(int32_t st, int32_t thr) {
    if (s_pinpoint || cfg.ground == 0) return;
    /* v16.20: پنجرهٔ بالانس. در حرکت یکنواخت کویل (بالا/پایین بردن) خط مبنا با شیفتِ
       حدوداً دو برابر سریع‌تر دنبال می‌شود تا کویل از زمین جدا شود؛ در 400ms اول
       فقط به‌روزرسانی انجام می‌شود (قفل سریع) و پس از بازگشت کویل، جمع‌آوری ادامه دارد. */
    uint8_t gs = pgm_read_byte(&k_ground_shift[cfg.ground]);
    if (s_lift_hold) {
        /* پنجرهٔ بالانس: فقط «مؤلفهٔ مشترک» همهٔ تپ‌ها جذب می‌شود (همان امضای حرکت
           یکنواخت کویل). هدف واقعی پروفایل نزولی دارد، پس فقط کوچک‌ترین تپ آن جذب
           می‌شود و بقیه برای آشکارسازی می‌مانند — بالانس سریع بدون بلعیدن هدف. */
        int16_t c = s_med[0];
        for (uint8_t i = 1; i < TAP_COUNT; i++) {
            int16_t m = s_med[i];
            if ((c ^ m) < 0) { c = 0; break; }
            if (c > 0 ? (m < c) : (m > c)) c = m;
        }
        /* c is the common-mode component in the same Q2 scale as s_med.
           Absorb the complete common component: retaining only one quarter
           leaves s_raw elevated for many settle frames, keeps s_lift_hold
           latched, and can suppress a real target immediately after lifting. */
        if (c) for (uint8_t i = 0; i < TAP_COUNT; i++) s_base[i] += (int32_t)c * 4096L;
        return;
    }
    uint8_t strong = (st > thr + (thr >> 1));
    if (!strong && !s_nf_hold) { s_gt_frz = 0; s_gt_hc = 0; }
    else if (strong) { if (s_gt_frz < (GT_FRZ_MS + s_frame_ms - 1) / s_frame_ms) { s_gt_frz++; return; } }
    else if (s_gt_hc < (2 * NF_HOLD_MS + s_frame_ms - 1) / s_frame_ms) { s_gt_hc++; return; }
    if (st > thr) gs += 3;
    for (uint8_t i = 0; i < TAP_COUNT; i++)
        s_base[i] += ((int32_t)s_med[i] * 4096) >> gs;
}

/* ---------------------------- Equivalent-time ID ------------------- */
static void et_flush(void) {
    s_et_seen = s_et_seq;
    s_et_skip = 1;               /* دور نیمه‌کاره قبلی دور ریخته شود */
}

static uint8_t et_get_ex(uint16_t *dst, uint8_t allow_sat) {
    uint8_t s, guard = 64;
    for (;;) {
        s = s_et_seq;
        if (s & 1) { wdt_reset(); if (--guard == 0) return 0; continue; }
        if (s == s_et_seen) return 0;
        for (uint8_t k = 0; k < ET_N; k++) dst[k] = s_et_pub[k];
        if (s_et_seq == s) break;
        wdt_reset();
        if (--guard == 0) return 0;
    }
    s_et_seen = s;
    if (s_et_skip) { s_et_skip--; return 0; }
    if (!allow_sat) {
        for (uint8_t k = 0; k < ET_N; k++) if (dst[k] & ET_SAT_BIT) return 0;
    }
    return 1;
}

static uint8_t et_get(uint16_t *dst) { return et_get_ex(dst, 0); }

/* برازش نمایی: کمترین مربعات وزن‌دار روی log2 از قله تا جایی که دامنه به 1/16 برسد.
 * وزن = (دامنه نسبی)^2 چون خطای log با 1/دامنه بزرگ می‌شود. خروجی: ID*10 یا -1.
 * وزن‌ها و محور زمان به‌ترتیب 16 و 4 برابر کوچک شده‌اند تا حاصل‌ضرب‌ها در
 * int32 بمانند؛ این نسخه روی ATmega328P نباید هزینهٔ چند کیلوبایتی int64 بدهد. */
static int16_t et_fit(const int32_t *c, int32_t min_amp) {
    s_et_visc_valid = 0;
    int32_t mx = 0;
    uint8_t km = 0;
    for (uint8_t k = 0; k < ET_N; k++) if (c[k] > mx) { mx = c[k]; km = k; }
    if (mx < min_amp || mx <= 0 || km > ET_PEAK_MAX_K) return -1;
#ifndef FJ_HOST_TEST
    /* On-device fast fit: the adjacent peak ratio is sufficient for ID and
       avoids the large weighted-regression/division footprint. */
    uint8_t span = (km + 4 < ET_N) ? 4 : (uint8_t)(ET_N - 1 - km);
    int32_t vn = c[km + span];
    if (vn <= 0 || !span) return -1;
    int32_t b16 = (((int32_t)log2q8((uint32_t)vn) - (int32_t)log2q8((uint32_t)mx)) * 256L) / span;
    if (b16 >= 0) return -1;
    int32_t tau10 = ET_TAU_K16 / -b16;
    if (tau10 < 1) tau10 = 1;
    if (tau10 > 30000L) tau10 = 30000L;
    s_et_tau10 = (int16_t)tau10;
    s_et_visc16 = 16;
    s_et_visc_valid = 1;
    return (int16_t)clamp32(((140L * ((int32_t)log2q8((uint32_t)tau10) - 850L)) >> 8) + 100L, 0, 990);
#else
    int32_t lim = mx >> 4;
    int32_t sw = 0, sx = 0, cxx = 0, cxy = 0, swy = 0, xm = 0;
    uint8_t np = 0;
    int32_t gw[3] = { 0, 0, 0 }, gx[3] = { 0, 0, 0 }, gy[3] = { 0, 0, 0 }, y0 = -1;
    for (uint8_t pass = 0; pass < 2; pass++) {
        uint8_t below = 0;
        for (uint8_t k = km; k < ET_N; k++) {
            int32_t v = c[k];
            if (v < lim) { if (++below >= 2) break; continue; }
            below = 0;
            uint32_t r = (uint32_t)v, q = 0;
            for (uint8_t b = 0; b < 7; b++) {          /* q = v*64/mx */
                q <<= 1;
                if (r >= (uint32_t)mx) { r -= (uint32_t)mx; q |= 1; }
                r <<= 1;
            }
            int32_t w = (int32_t)(q * q) >> 4; /* max 1008 */
            int32_t x = (int32_t)(k - km) * 4; /* quarter-scale time axis */
            int32_t y = (int32_t)log2q8((uint32_t)v);
            if (y0 < 0) y0 = y;
            if (!pass) {
                sw += w;
                sx += w * x;
                np++;
                uint8_t gi = (x < 2) ? 0 : (x < 5) ? 1 : 2;
                int32_t ww = (w >> 4) + 1;
                gw[gi] += ww; gx[gi] += ww * x * 16; gy[gi] += ww * (y - y0);
            } else {
                int32_t dx = x - xm;
                int32_t wy = w * (y - y0);
                cxx += w * dx * dx;
                cxy += wy * dx;
                swy += wy;
            }
        }
        if (!pass) xm = sx / sw;
    }
    s_et_visc16 = 16;
    if (gw[0] && gw[1] && gw[2]) {
        int32_t xa = gx[0] / gw[0], xb = gx[1] / gw[1], xc = gx[2] / gw[2];
        int32_t de = gy[1] / gw[1] - gy[0] / gw[0];
        int32_t dl = gy[2] / gw[2] - gy[1] / gw[1];
        if (de < 0 && xb > xa && xc > xb) {
            if (dl >= 0) s_et_visc16 = 999;
            else s_et_visc16 = (int16_t)clamp32((de * (xc - xb) * 16) / (dl * (xb - xa)), 0, 999);
        }
    }
    int32_t b16;                 /* شیب log2 در هر گام 1.6us، Q16 */
    if (np >= 3) {
        int32_t rem = (sx * 4) % sw, e8 = (rem * 256) / sw;   /* اصلاح گرد شدن x میانگین */
        cxx -= (e8 * rem) >> 10;
        cxy -= (e8 * (swy >> 4)) >> 6;
        if (cxx <= 0) return -1;
        int32_t q16 = (int32_t)(((uint32_t)(cxy < 0 ? -cxy : cxy) * 1024UL) / (uint32_t)cxx);
        b16 = (cxy < 0) ? -q16 : q16;
    } else {
        int32_t v1 = (km + 1 < ET_N) ? c[km + 1] : 0;
        b16 = (v1 > 0) ? ((int32_t)log2q8((uint32_t)v1) - (int32_t)log2q8((uint32_t)mx)) * 256L
                       : -2048L * 256L;
    }
    int32_t tau10 = (b16 < 0) ? (ET_TAU_K16 / -b16) : 30000L;
    if (tau10 < 1) tau10 = 1;
    if (tau10 > 30000L) tau10 = 30000L;
    s_et_tau10 = (int16_t)tau10;
    int32_t id = ((140L * ((int32_t)log2q8((uint32_t)tau10) - 850L)) >> 8) + 100L;
    s_et_visc_valid = 1;
    return (int16_t)clamp32(id, 0, 990);
#endif
}

/* پردازش یک منحنی ET. active=0: به‌روزرسانی خط مبنا. w>0: جمع در منحنی عبور
 * (وزن ∝ قدرت سیگنال => سهم ∝ قدرت^2). خروجی: ID همین منحنی (برای کالیبره) */
static int16_t et_block(const uint16_t *raw, uint8_t active, int8_t pol, uint8_t w) {
    if (!active || !s_et_base_n) {
        uint8_t sh = cfg.ground ? ET_BASE_SHIFT : (ET_BASE_SHIFT + 2);
        for (uint8_t k = 0; k < ET_N; k++) {
            int16_t x = (int16_t)raw[k];
            s_et_base[k] = s_et_base_n ? s_et_base[k] + ((x - s_et_base[k]) >> sh) : x;
        }
        s_et_base_n = 1;
        s_et_pass = 0;
        return -1;
    }
    if (!s_et_pass) {
        memset(s_et_acc, 0, sizeof(s_et_acc));
        s_et_wsum = 0;
        s_et_pass = 1;
    }
    int32_t d[ET_N];
    for (uint8_t k = 0; k < ET_N; k++) {
        int32_t v = ((((int32_t)raw[k] - s_et_base[k]) << 12) >> 8);   /* Q4 */
        d[k] = (pol < 0) ? -v : v;
    }
    int16_t bid = et_fit(d, ET_MIN_AMP_Q4);
    if (w) {
        uint8_t big = 0;
        for (uint8_t k = 0; k < ET_N; k++) {
            int32_t term = d[k] * (int32_t)w;
            const int32_t lim = (1L << 30);
            if ((term > 0 && s_et_acc[k] > lim - term) ||
                (term < 0 && s_et_acc[k] < -lim - term)) big = 1;
            else s_et_acc[k] += term;
        }
        s_et_wsum += w;
        if (big || s_et_wsum > 60000U) {
            for (uint8_t k = 0; k < ET_N; k++) s_et_acc[k] /= 2;
            s_et_wsum /= 2;
        }
        s_et_id_raw = et_fit(s_et_acc, (int32_t)ET_MIN_AMP_Q4 * s_et_wsum);
    }
    return bid;
}

static void et_reset_pass(void) {
    s_et_pass = 0;
    s_et_peak = 0;
    s_et_id_raw = -1;
    s_et_visc_valid = 0;
    s_id_n = 0;
    s_id_hist[0] = s_id_hist[1] = s_id_hist[2] = 0;
}

/* منحنی ET در حالت جستجو: وزن = SNR متوسط همین بازه (Q4، حداکثر 255) */
static void et_search_block(const uint16_t *eb, const dsp_t *d, const det_t *r) {
    int32_t st = s_blk_n ? s_blk_st / s_blk_n : 0;
    s_blk_st = 0; s_blk_n = 0;
    uint8_t act = s_active && !d->ovl;
    uint8_t w = 0;
    if (act && !(s_pol && d->sign != s_pol)) {
        int32_t snr16 = (st * 16L) / (r->thr ? r->thr : 1);
        if (snr16 >= 16) {
            w = (uint8_t)clamp32(snr16 / 2, 1, 255);
            if (snr16 > s_et_peak) s_et_peak = snr16;
        }
    } else if (act && st * 2L >= (int32_t)r->thr * 4L) {
        et_reset_pass();
    }
    et_block(eb, act, s_pol ? s_pol : d->sign, w);
}

/* ---------------------------- Models -------------------------------- */
static inline int32_t model_term32(uint32_t v, int32_t c) {
    uint32_t ac = (c < 0) ? (uint32_t)(-c) : (uint32_t)c;
    if (ac > 8192UL) return (c < 0) ? INT32_MIN : INT32_MAX;
    int32_t q = (int32_t)((v >> 8) * (ac >> 8)); /* Q16 coefficient, no 64-bit multiply */
    return (c < 0) ? -q : q;
}

static int32_t model_score(const model_t *m, int16_t id, int16_t fe) {
    if (!m->valid) return INT32_MAX;
#ifndef FJ_HOST_TEST
    /* AVR fast path: calibrated coordinates are bounded, so squared distance
       is safe in 32 bits and avoids the expensive covariance arithmetic. */
    int32_t dx = (int32_t)id - m->c_id;
    int32_t q = dx * dx;
    if (fe >= 0) {
        int32_t dy = (int32_t)fe - m->c_fe;
        q += dy * dy;
    }
    return q;
#else
    int32_t dx = (int32_t)id - m->c_id;
    if (fe < 0) {
        uint32_t x = (dx < 0) ? (uint32_t)-dx : (uint32_t)dx;
        return model_term32(x * x, m->i_x1);
    }
    int32_t dy = (int32_t)fe - m->c_fe;
    uint32_t x = (dx < 0) ? (uint32_t)-dx : (uint32_t)dx;
    uint32_t yv = (dy < 0) ? (uint32_t)-dy : (uint32_t)dy;
    int32_t q = model_term32(x * x, m->i_xx);
    int32_t y = model_term32(yv * yv, m->i_yy);
    if (q > INT32_MAX - y) q = INT32_MAX; else q += y;
    int32_t b = model_term32(2UL * x * yv, m->i_xy);
    if ((dx < 0) ^ (dy < 0)) b = -b;
    if (b > 0 && q > INT32_MAX - b) return INT32_MAX;
    if (b < 0 && q < -b) return 0;
    q += b;
    return (q < 0) ? 0 : q;
#endif
}

static uint8_t gold_model_count(void) {
    uint8_t n = 0;
    for (uint8_t i = 0; i < GOLD_MODEL_COUNT; i++) if (cfg.gold[i].valid) n++;
    return n;
}

static uint8_t ns_match(int16_t id, int16_t fe) {
    for (uint8_t i = 0; i < cfg.ns_count; i++) {
        if (abs32((int32_t)id - cfg.ns_id[i]) > NS_ID_TOL) continue;
        if (fe >= 0 && cfg.ns_fe[i] >= 0 && abs32((int32_t)fe - cfg.ns_fe[i]) > NS_FE_TOL) continue;
        return 1;
    }
    return 0;
}

static int16_t iron_gate(void) {
    return (int16_t)(IRON_GATE_TOP - (int16_t)cfg.iron_reject * IRON_GATE_STEP);
}

static cls_t classify(int16_t id, int16_t fe) {
    if (ns_match(id, fe)) return CLS_NS;
    uint8_t gm = cfg.gold_mode ? gold_model_count() : 0;
    if (gm && (!cfg.iron_reject || fe < 0 || fe <= iron_gate() + IRON_GOLD_MARGIN)) {
        for (uint8_t i = 0; i < GOLD_MODEL_COUNT; i++)
            if (model_score(&cfg.gold[i], id, fe) < GOLD_ACCEPT_M2) return CLS_GOLD;
    }
    if (cfg.iron_reject && fe >= 0 && fe > iron_gate()) return CLS_IRON;
    /* انحنای منحنی ET: آهن/خاک مغناطیسی واماندگی بلندتری دارند (visc بزرگ) */
    if (cfg.iron_reject && s_et_visc_valid && fe >= 0 && s_et_visc16 > IRON_VISC_MIN &&
        fe > iron_gate() - 40) return CLS_IRON;
    /* طلای بدون کالیبره: پنجرهٔ باریکتر + منحنی نمایی + FE زیر دروازهٔ آهن */
    if (cfg.gold_mode && !gm && s_et_visc_valid && id >= GOLD_ID_LO10 && id <= GOLD_ID_HI10 &&
        s_et_visc16 <= GOLD_VISC_MAX && (fe < 0 || fe < iron_gate())) return CLS_GOLD;
    if (cfg.soil_reject && cfg.soil.valid &&
        model_score(&cfg.soil, id, fe) < (int32_t)cfg.soil_reject * M2_ONE)
        return CLS_NONE;
    return CLS_NONFE;
}

/* ---------------------------- Detection ----------------------------- */
static void detect_run(const dsp_t *d, det_t *r) {
    int32_t st = d->strength;
    r->strength = st;
    r->s4 = d->s4;
    r->id10 = -1;
    r->fe = -1;

    if (d->ovl) {
        r->cls = CLS_OVL;
        r->thr = threshold_now();
        s_active = 0; s_det_conf = 0;
        s_negc = 0; s_negst = 0;
        s_cls_stable = CLS_NONE;
        return;
    }
    if (s_learn) {
        s_learn--;
        uint8_t ds = (uint8_t)(SENS_MAX - cfg.sens);
        int32_t cap = ((3L + (int32_t)ds * 2L) * 8L) / (24L + (int32_t)ds * 3L) + 1L;
        int32_t sc = (d->st0 > cap) ? cap : d->st0;
        s_nf += ((sc * 16) - s_nf) >> 2;
        s_nf_dl[s_nf_di] = (int16_t)sc;
        s_nf_di = (uint8_t)((s_nf_di + 1) & (NF_DLY - 1));
        r->thr = threshold_now();
        r->cls = CLS_NONE;
        ground_track(0, 1);
        return;
    }

    int32_t thr = threshold_now();
    r->thr = thr;
    /* v16.20: حرکت یکنواخت کویل هدف نیست. داخل پنجرهٔ بالانس سیگنال حرکت تعقیب می‌شود و
       «هدف» اعلام نمی‌شود؛ پس از پایان پنجره آشکارساز از صفر شروع می‌کند. */
    if (d->lift || (s_lift_hold && s_lift_fr)) {
        detect_reset();               /* هدف و کلاس/ID پاک؛ حرکت کویل آلارم نمی‌دهد */
        if (!s_pinpoint) nf_learn(d->st0, thr);
        ground_track(0, thr);
        r->cls = CLS_NONE;
        return;
    }
    /* تأیید 2 فریمهای: هدف قوی فوری، هدف ضعیف فقط بعد از 2 فریم پیاپی => آلارم کاذب کمتر */
    if (!s_active) {
        if (st > thr + (thr >> 1)) { s_active = 1; s_det_conf = 0; }
        else if (st > thr) {
            if (++s_det_conf >= DET_CONF_FR) { s_active = 1; s_det_conf = 0; }
        } else s_det_conf = 0;
    } else if (st < (thr * 3L) / 4L) { s_active = 0; s_det_conf = 0; }

    if (!s_pinpoint) nf_learn(d->st0, thr);
    ground_track(st, thr);
    if (s_active) { if (s_act_ms < 60000U) s_act_ms += s_frame_ms; } else s_act_ms = 0;
    s_mt_ms = (s_mt_ms > s_frame_ms) ? (uint16_t)(s_mt_ms - s_frame_ms) : 0;
    if (s_active && !s_pinpoint && s_act_ms > ACT_REZERO_MS && (st < 3 * thr || s_act_ms > ACT_LOCK_MS)) {
        for (uint8_t i = 0; i < TAP_COUNT; i++) s_base[i] += ((int32_t)s_med[i] * 4096) >> 5;
        s_gt_frz = 0;
        s_nf_cont = 0;
    }

    cls_t raw;
    if (!s_active) {
        et_reset_pass();
        s_negc = 0; s_negst = 0;
        s_fe_init = 0; s_tid_init = 0;   /* s_det_conf عمداً پاک نمیشود: تأیید 2 فریمهای باید زنده بماند */
        s_raw_iron = 0;
        s_cls_stable = CLS_NONE;
        s_cls_cand = CLS_NONE;
        s_cand_cnt = 0;
        r->cls = CLS_NONE;
        return;
    }
    if (s_pol && d->sign != s_pol) { if (s_negc < VOID_MAX_CNT) s_negc++; }
    else if (s_negc) s_negc = (s_negc > 1) ? (uint8_t)(s_negc - 2) : 0;
    if (s_negc >= VOID_ON_CNT) s_negst = 1;
    else if (!s_negc) s_negst = 0;
    if (s_negst) {
        raw = (st >= thr + (thr >> 2)) ? (s_mt_ms ? CLS_NEGM : CLS_NEG) : CLS_NONE;
        r->id10 = -1;
    } else {
        if (d->fe >= 0) {
            if (!s_fe_init) { s_ema_fe = (int32_t)d->fe << 4; s_fe_init = 1; }
            else s_ema_fe += (((int32_t)d->fe << 4) - s_ema_fe) >> 2;
        }
        if (d->id10 >= 0) {
            if (!s_tid_init) { s_ema_tid = (int32_t)d->id10 << 4; s_tid_init = 1; }
            else s_ema_tid += (((int32_t)d->id10 << 4) - s_ema_tid) >> 2;
        }
        r->id10 = (s_et_peak >= ET_MIN_SNR16) ? s_et_id_raw : -1;
        /* میانهگیر 3 تایی ID منحنی ET: جهش ID روی سیگنال ضعیف حذف میشود */
        if (r->id10 >= 0) {
            s_id_hist[s_id_n % 3] = r->id10;
            if (s_id_n < 255) s_id_n++;
            if (s_id_n >= 3) r->id10 = median3(s_id_hist[0], s_id_hist[1], s_id_hist[2]);
            if (s_tid_init && s_et_peak < 3 * ET_MIN_SNR16)
                r->id10 = (int16_t)((3L * r->id10 + (s_ema_tid >> 4)) >> 2);
        } else if (s_tid_init && st >= thr) r->id10 = (int16_t)(s_ema_tid >> 4);

        r->fe = s_fe_init ? (int16_t)(s_ema_fe >> 4) : -1;
        /* ترکیب FE تپها با انحنای منحنی ET (طلای ریز/آهن در عمق بهتر جدا میشوند) */
        if (r->fe >= 0 && s_et_peak >= ET_MIN_SNR16 && s_et_visc16 > 0 && s_et_visc16 < 200) {
            int16_t fe_et = (int16_t)clamp32((s_et_visc16 * 100L) / 16L, 0, 400);
            r->fe = (int16_t)((2L * r->fe + fe_et) / 3L);
        }
        raw = (r->id10 >= 0) ? classify(r->id10, r->fe)
#ifndef FJ_HOST_TEST
            : (cfg.gold_mode && (r->fe < 0 || r->fe <= iron_gate())) ? CLS_GOLD
#endif
            : (cfg.iron_reject && r->fe >= 0 && r->fe > iron_gate()) ? CLS_IRON : CLS_UNK;
        if (raw != CLS_NONE && raw != CLS_NS && st >= thr && s_pol && d->sign == s_pol) s_mt_ms = MT_VOID_MS;
    }

    if (raw == CLS_IRON) s_raw_iron = IRON_HOLD_FR;
    else if (s_raw_iron) {
        if (raw == CLS_NONFE || raw == CLS_GOLD || raw == CLS_NS || raw == CLS_UNK) s_raw_iron--;
        else s_raw_iron = IRON_HOLD_FR;
    }
    if (raw == s_cls_stable) {
        s_cls_cand = raw;
        s_cand_cnt = 0;
    } else {
        uint8_t need = pgm_read_byte(&k_speed_stable[cfg.speed - 1]);
        if (raw == s_cls_cand) {
            if (s_cand_cnt < 255) s_cand_cnt++;
        } else {
            s_cls_cand = raw;
            s_cand_cnt = 1;
        }
        if (s_cand_cnt >= need) {
            s_cls_stable = raw;
            s_cand_cnt = 0;
        }
    }
    r->cls = s_cls_stable;
}

/* ---------------------------- Zero / Auto delay --------------------- */
static void zero_run(uint8_t frames, uint8_t set_air) {
    (void)set_air;
    frame_t f;
    int32_t tot[TAP_COUNT] = { 0, 0, 0, 0 };
    uint16_t eb[ET_N];
    uint8_t cnt = 0, ecnt = 0;
    frame_wait(&f);
    frame_wait(&f);
    et_flush();
    for (uint8_t k = 0; k < frames || (ecnt < 2 && k < 4 * frames); k++) {
        if (!frame_wait(&f)) continue;
        uint8_t ok = 1;
        for (uint8_t i = 0; i < TAP_COUNT; i++) if (f.n[i] == 0) ok = 0;
        if (!ok) continue;
        if (et_get(eb)) {
            /* خط مبنای منحنی ET = میانگین دقیق منحنی‌های زمان صفر کردن */
            for (uint8_t i = 0; i < ET_N; i++) {
                int16_t x = (int16_t)eb[i];
                s_et_base[i] = ecnt ? s_et_base[i] + (x - s_et_base[i]) / (ecnt + 1) : x;
            }
            if (ecnt < 255) ecnt++;
        }
        if (k >= frames) continue;
        for (uint8_t i = 0; i < TAP_COUNT; i++)
            tot[i] += (int32_t)(((uint16_t)(f.sum[i] << 2) + (f.n[i] >> 1)) / f.n[i]);
        cnt++;
    }
    if (cnt) {
        for (uint8_t i = 0; i < TAP_COUNT; i++) {
            s_base[i] = (tot[i] * 4096) / cnt;
            s_base_ref[i] = s_base[i];
        }
        s_oob = 0; s_oob_ms = 0; s_noisy = 0; s_noisy_ms = 0;
    }
    if (ecnt) s_et_base_n = 1;
    et_reset_pass();
    s_gt_frz = 0;
    s_blk_st = 0; s_blk_n = 0;
    dsp_reset();
    detect_reset();
}


/* 1 = OK, 0 = no coil. Exact x3 coil-check scan (x3 3.35 listing
 * 0x0BCC..0x0C9A; x3 3.00 uses the same code one RAM page lower):
 *
 *   x3 loop i = 4..98, M[i] = 16-bit word at matrix_base + 2*(i-2)
 *   accept FIRST i with 31 <= M[i-2] < 144,
 *                          M[i-1] - M[i-2] >= 11,
 *                          M[i]   - M[i-1] >= 11
 *   accepted index = i-2 (x3 0x0620), no cell => coil error (0x0628).
 *
 * v16 stores the same sample-major curve one index earlier:
 * x3 M[i-2] == c[i-3], x3 M[i-1] == c[i-2], x3 M[i] == c[i-1].
 * c[] is uint16_t: 16 ET frames are averaged for v16 noise robustness.
 * The two forward differences are intentional; the older look-behind
 * M[i]-M[i-1], M[i]-M[i-2] form accepted three cells too early and did
 * not reproduce x3's slower-flyback index. */
static uint8_t auto_delay_run(void) {
    uint16_t eb[ET_N];
    uint16_t c[ET_N];
    frame_t f;
    uint8_t got = 0;
    memset(c, 0, sizeof(c));
    s_isr_delay_us = AUTO_DLY_MIN_US;
    et_flush();
    for (uint8_t t = 0; t < 40 && got < 16; t++) {
        frame_wait(&f);
        if (et_get_ex(eb, 1)) {
            for (uint8_t k = 0; k < ET_N; k++) c[k] += (uint16_t)(eb[k] & ET_RAW_MASK);
            got++;
        }
    }
    uint8_t res = 0;
    if (got) {
        for (uint8_t i = 4; i <= 98; i++) {
            uint16_t m0 = (uint16_t)(c[i - 3U] / got); /* x3 M[i-2] */
            uint16_t m1 = (uint16_t)(c[i - 2U] / got); /* x3 M[i-1] */
            uint16_t m2 = (uint16_t)(c[i - 1U] / got); /* x3 M[i]   */
            if (m0 >= 31U && m0 < 144U &&
                (int16_t)(m1 - m0) >= 11 && (int16_t)(m2 - m1) >= 11) {
                s_coil_idx = (uint8_t)(i - 2U);
                uint16_t d = (uint16_t)AUTO_DLY_MIN_US + s_coil_idx;
                s_auto_delay = (uint8_t)((d > DELAY_MAX_US) ? DELAY_MAX_US : d);
                res = 1;
                break;
            }
        }
    }
    if (!res) {
        s_coil_idx = 0;
        s_auto_delay = AUTO_DLY_FALLBACK;
    }
    s_isr_delay_us = delay_eff();
    et_flush();
    return res;
}

/* ======================= Demo100: مجوز ضددستکاری در EEPROM =================
 *  - POWER_LIMIT دفعه روشن شدن «یا» POWER_LIMIT ساعت کار (هرکدام زودتر)،
 *  - دو کپی 16 بایتی A/B + CRC16 + مکمل + شمارندهٔ یکنواخت 16 بیتی + high-water mark،
 *  - نشانگر نصب 0x5A3C فقط توسط فایل EEPROM هنگام پروگرام نوشته میشود؛ فیرمور بعد از
 *    اولین بوت آن را صفر میکند و هرگز دوباره نمیسازد. پاک کردن صرف EEPROM => قفل دائم،
 *  - Factory Reset / منو / کلیدها به ناحیهٔ 768..953 دسترسی ندارند،
 *  - بعد از اتمام: TX/صدا/تایمرها خاموش، پیام قفل، حلقهٔ بینهایت؛ فقط Chip Erase حین
 *    پروگرام مجدد (EESAVE خاموش: High=0xD9، همراه Lock Bits LB2/LB1=0) به همراه نوشتن
 *    فایل .eep مجوز تازه میسازد. قفل بیتها نوشتن/خواندن EEPROM توسط پروگرامر خارجی
 *    (بدون Chip Erase) را هم مسدود میکنند، ولی نوشتن داخلی EEPROM توسط فیرمور مجاز است.
 *  نتیجه: اپراتور ناچار است آیسی را از برد درآورده و دوباره پروگرام کند.
 */
#if POWER_LIMIT
#ifdef FJ_HOST_TEST
extern uint8_t g_demo_locked;       /* فقط تست هاست */
extern jmp_buf g_demo_jmp;
#endif

typedef struct __attribute__((packed)) {
    uint16_t magic;        /* 0..1   */
    uint16_t seq;          /* 2..3   یکنواخت (بوت + ذخیرهٔ هر 60 ثانیه) */
    uint16_t boots_left;   /* 4..5   */
    uint32_t sec_left;     /* 6..9   */
    uint8_t  locked;       /* 10     */
    uint8_t  flags;        /* 11     */
    uint16_t crc;          /* 12..13 CRC16 روی 12 بایت اول */
    uint16_t ncrc;         /* 14..15 مکمل crc */
} demo_rec_t;

static demo_rec_t s_demo;
static uint32_t   s_demo_ms;          /* باقیماندهٔ ثانیهٔ جاری */
static uint32_t   s_demo_persist_ms; /* زمان سپریشده از آخرین ذخیره */

static uint16_t demo_hi(void) {
    return eeprom_read_word((const uint16_t *)(uintptr_t)DEMO_HI_ADDR);
}
static void demo_hi_set(uint16_t v) {
    eeprom_update_word((uint16_t *)(uintptr_t)DEMO_HI_ADDR, v);
}
static uint16_t demo_inst(void) {
    return eeprom_read_word((const uint16_t *)(uintptr_t)DEMO_INST_ADDR);
}
static uint8_t demo_valid(const demo_rec_t *r) {
    if (r->magic != DEMO_MAGIC || r->seq == 0 || r->locked > 1 || r->flags != 0) return 0;
    if (r->boots_left > DEMO_BOOTS || r->sec_left > (uint32_t)DEMO_HOURS * 3600UL) return 0;
    uint16_t c = crc16_ccitt((const uint8_t *)r, 12);
    return (r->crc == c && r->ncrc == (uint16_t)~c);
}
static void demo_read(uint16_t addr, demo_rec_t *r) {
    eeprom_read_block(r, (const void *)(uintptr_t)addr, DEMO_REC_SIZE);
}
static void demo_commit(demo_rec_t *r) {
    r->magic = DEMO_MAGIC;
    r->flags = 0;
    r->crc   = crc16_ccitt((const uint8_t *)r, 12);
    r->ncrc  = (uint16_t)~r->crc;
    uint16_t addr = (r->seq & 1u) ? DEMO_B_ADDR : DEMO_A_ADDR;
    eeprom_update_block(r, (void *)(uintptr_t)addr, DEMO_REC_SIZE);
    demo_hi_set(r->seq);           /* بعد از کپی کامل؛ قطع برق => کپی قدیمی معتبر میماند */
}
/* برگشتناپذیر: TX/صدا/تایمرها خاموش، هیچ کلیدی پردازش نمیشود */
static void demo_lock(void) {
    s_demo_active = 0;
    cli();
    TIMSK0 = 0; TIMSK1 = 0; TIMSK2 = 0;
    TCCR1A = 0; TCCR1B = 0; TCCR2A = 0; TCCR2B = 0;
    PORTB |= (1 << TX_PIN);       /* idle HIGH = MOSFET OFF */
    audio_stop();
    lcd_msg_P(PSTR(" DEMO EXPIRED "), PSTR("REPROGRAM IC"));
#ifdef FJ_HOST_TEST
    g_demo_locked = 1;
    longjmp(g_demo_jmp, 1);       /* شبیهسازی «توقف دائم» بدون هنگ کردن تست */
#else
    for (;;) { wdt_reset(); _delay_ms(100); }
#endif
}
/* 1 = حداقل یک کپی معتبر پیدا شد (جدیدترین seq)، 0 = هیچکدام */
static uint8_t demo_load(demo_rec_t *best) {
    demo_rec_t a, b;
    demo_read(DEMO_A_ADDR, &a);
    demo_read(DEMO_B_ADDR, &b);
    uint8_t va = demo_valid(&a), vb = demo_valid(&b);
    if (!va && !vb) return 0;
    if (va && (!vb || a.seq >= b.seq)) *best = a;
    else *best = b;
    return 1;
}
static void demo_expire(void) {
    s_demo.locked = 1;
    s_demo.seq++;
    demo_commit(&s_demo);
    demo_lock();
}
static void demo_init(void) {
    uint16_t inst = demo_inst();
    uint16_t hi   = demo_hi();
    demo_rec_t best;
    uint8_t found = demo_load(&best);

    if (!found) {
        /* فقط ترکیب «نشانگر نصب تازه + high-water خالی» یک نصب جدید است.
           EEPROM پاکشده (0xFFFF) یا نیمهپاکشده => قفل، مجوز تازهای صادر نمیشود. */
        if (inst != DEMO_INST_MAGIC || hi != 0xFFFFu) demo_lock();
        memset(&s_demo, 0, sizeof(s_demo));
        s_demo.seq        = 1;
        s_demo.boots_left = DEMO_BOOTS - 1;   /* همین بار اول جزو 100 روشن شدن است */
        s_demo.sec_left   = (uint32_t)DEMO_HOURS * 3600UL;
        eeprom_update_word((uint16_t *)(uintptr_t)DEMO_INST_ADDR, 0x0000u);  /* مصرف نشانگر */
        demo_commit(&s_demo);
    } else {
        if (inst != 0x0000u) demo_lock();                  /* نشانگر حذف/دستکاری شده */
        if (hi != 0xFFFFu && best.seq < hi) demo_lock();  /* بازگردانی کپی قدیمی */
        if (hi == 0xFFFFu || best.seq > hi) demo_hi_set(best.seq); /* ترمیم قطع برق */
        s_demo = best;
        if (s_demo.locked || s_demo.boots_left == 0 || s_demo.sec_left == 0 ||
            s_demo.seq == 0xFFFFu) demo_expire();
        s_demo.seq++;
        s_demo.boots_left--;
        demo_commit(&s_demo);
    }
    s_demo_active = 1;
    s_demo_ms = 0; s_demo_persist_ms = 0;

    char l[LCD_COLS + 1];
    line_clr(l);
    uint8_t p = fmt_P(l, PSTR("D"));
    p += fmt_u(l + p, (uint16_t)DEMO_BOOTS);
    l[p++] = ' '; l[p++] = 'B';
    p += fmt_u(l + p, s_demo.boots_left);
    l[p++] = ' '; l[p++] = 'H';
    p += fmt_u(l + p, (uint16_t)(s_demo.sec_left / 3600UL));
    lcd_msg_P(PSTR("FelezJoo Trial"), NULL);
    lcd_line(1, l);
    wdt_delay_ms(1200);
}
static void demo_add_ms(uint16_t ms) {
    if (!s_demo_active) return;
    s_demo_ms += ms;
    s_demo_persist_ms += ms;
    while (s_demo_ms >= 1000UL) {
        s_demo_ms -= 1000UL;
        if (s_demo.sec_left) s_demo.sec_left--;
        if (!s_demo.sec_left) demo_expire();
    }
    if (s_demo_persist_ms >= DEMO_PERSIST_MS) {
        s_demo_persist_ms -= DEMO_PERSIST_MS;
        s_demo.seq++;
        demo_commit(&s_demo);
    }
}
#endif /* POWER_LIMIT */

/* ---------------------------- Capture / Calibration ----------------- */
/* تعریف acc_t به بالای فایل منتقل شد */

static uint16_t s_cap_frames = CAP_FRAMES;
static uint8_t  s_cap_pump;

static void capture_run(acc_t *a) {
    frame_t f;
    dsp_t d;
    char bar[17];
    memset(a, 0, sizeof(*a));
    uint8_t keep_pp = s_pinpoint;
    s_pinpoint = 1;
    dsp_reset();
    s_learn = 0;
    s_nf = NF_INIT * 2;
    uint16_t eb[ET_N];
    int32_t st_sum = 0, fe_sum = 0;
    uint8_t st_n = 0;
    uint16_t nst = 0, nfe = 0, novl = 0, kmax = s_cap_frames;
    uint16_t kext = (uint16_t)(8000U / (s_frame_ms ? s_frame_ms : 20));
    int8_t pol = 0;
    if (!s_cap_pump) lcd_line_P(0, PSTR("Sampling..."));
    et_flush();
    et_reset_pass();
    for (uint16_t k = 0; k < kmax; k++) {
        /* نمونه کم => تمدید تا 8 ثانیه */
        if (k + 1 == kmax && kmax < kext && nst < CAP_MIN_HITS * 2) kmax = kext;
        if (!frame_wait(&f)) continue;
        dsp_frame(&f, &d);
        if (d.ovl) novl++;
        st_sum += d.strength; if (st_n < 255) st_n++;
        if (k >= 6 && !d.ovl && d.strength > a->st_max) a->st_max = d.strength;
        if (!et_get(eb)) goto progress;
        {
            int32_t st = st_sum / st_n;
            st_sum = 0; st_n = 0;
            int32_t thr = threshold_now();
            uint8_t ok = (k >= 6 && !d.ovl && st > thr);
            if (ok && !pol) pol = d.sign;               /* قطبیت از خود هدف */
            uint8_t w = ok ? (uint8_t)clamp32((st * 8L) / (thr ? thr : 1), 1, 255) : 0;
            int16_t id = et_block(eb, 1, pol ? pol : d.sign, w);   /* منحنی‌ها مثل جستجو جمع می‌شوند */
            if (!ok) goto progress;
            nst++;
            if (d.sign > 0) a->pos++; else a->neg++;
            if (d.fe >= 0) { fe_sum += d.fe; nfe++; }
            if (id < 0 || a->n >= 250) goto progress;
            a->s_id  += id;
            a->s_id2 += (int32_t)id * id;
            if (d.fe >= 0) {
                a->s_fe   += d.fe;
                a->s_fe2  += (int32_t)d.fe * d.fe;
                a->s_idfe += (int32_t)id * d.fe;
                a->n_fe++;
            }
            a->n++;
        }
progress:
        if ((k & 7) == 7) {
            line_clr(bar);
            uint8_t p = fmt_P(bar, s_cap_pump ? PSTR("PUMP Hit:") : PSTR("Sampling Hit:"));
            fmt_u(bar + p, nst > 999 ? 999 : nst);
            lcd_line(0, bar);
        }
    }
    /* منحنی تکی ضعیف بود ولی منحنی جمع‌شده ID دارد => از آن استفاده شود */
    if (a->n < CAP_MIN_HITS && nst >= CAP_MIN_HITS && s_et_id_raw >= 0) {
        int32_t id = s_et_id_raw;
        uint8_t n = (uint8_t)(nst > 250 ? 250 : nst);
        a->n = n;
        a->s_id = id * n;
        a->s_id2 = id * id * n;
        if (nfe >= 4) {
            int32_t fe = fe_sum / (int32_t)nfe;
            a->n_fe = n;
            a->s_fe = fe * n;
            a->s_fe2 = fe * fe * n;
            a->s_idfe = id * fe * n;
        } else {
            a->n_fe = 0; a->s_fe = 0; a->s_fe2 = 0; a->s_idfe = 0;
        }
    }
    a->pol = pol ? pol : 1;
    /* قطبیت ناپایدار: بیش از 1/4 ضربه‌ها مخالف قطبیت اول => کالیبره رد */
    if ((pol > 0 ? a->neg : a->pos) * 4 > a->pos + a->neg) a->n = 0;
    if (a->n >= CAP_MIN_HITS) a->why = 0;
    else if (novl > kmax / 4) a->why = 3;
    else if (nst < CAP_MIN_HITS) a->why = 1;
    else a->why = 2;
    et_reset_pass();
    s_pinpoint = keep_pp;
}

static void model_fit(const acc_t *a, model_t *m) {
    int32_t n = a->n;
    int32_t mid = a->s_id / n;
    int32_t vx = a->s_id2 / n - mid * mid;
    int32_t mfe = 100;
    int32_t vy = VAR_MAX, cv = 0;
    if (a->n_fe >= 4) {
        int32_t nf = a->n_fe;
        mfe = a->s_fe / nf;
        vy = a->s_fe2 / nf - mfe * mfe;
        cv = clamp32(a->s_idfe / nf - mid * mfe, -VAR_MAX, VAR_MAX);
        if (vy < VAR_MIN_FE) vy = VAR_MIN_FE;
        if (vy > VAR_MAX) vy = VAR_MAX;
    }
    if (vx < VAR_MIN_ID) vx = VAR_MIN_ID;
    if (vx > VAR_MAX) vx = VAR_MAX;
    uint32_t vv = (uint32_t)vx * (uint32_t)vy;
    uint32_t lim2 = (vv / 100UL) * 81UL + ((vv % 100UL) * 81UL) / 100UL;
    uint32_t ac = (uint32_t)abs32(cv);
    if (ac * ac > lim2) { ac = isqrt32(lim2); cv = (cv > 0) ? (int32_t)ac : -(int32_t)ac; }
    uint32_t det = vv - ac * ac;
    if (det < 1) det = 1;
    m->c_id = (int16_t)mid;
    m->c_fe = (int16_t)mfe;
    m->i_xx = (int32_t)(((uint32_t)vy << 16) / det);
    m->i_yy = (int32_t)(((uint32_t)vx << 16) / det);
    int32_t ixy = (int32_t)((ac << 16) / det);
    m->i_xy = (cv > 0) ? -ixy : ixy;
    m->i_x1 = (int32_t)(M2_ONE / vx);
    m->valid = 1;
}

static void cal_run(uint8_t target) {
    acc_t a;
    audio_stop();
    lcd_msg_P(PSTR("Lift coil/target"), k_s_okgo);
    if (!keys_wait_ok()) return;
    lcd_msg_P(k_s_zero, NULL);
    zero_run(ZERO_FRAMES, 1);
    lcd_msg_P(PSTR("Sweep target"), PSTR("over coil + OK"));
    if (!keys_wait_ok()) return;
    capture_run(&a);

    if (a.why) {
        PGM_P m = (a.why == 3) ? PSTR("Overload! raise") : (a.why == 1) ? PSTR("Weak signal!") : PSTR("No valid ID!");
        lcd_msg_P(m, PSTR("Not saved"));
        audio_beep(300, 400);
        wdt_delay_ms(1500);
    } else {
        int16_t mid = (int16_t)(a.s_id / a.n);
        int16_t mfe = (a.n_fe >= 4) ? (int16_t)(a.s_fe / a.n_fe) : -1;
        if (target < GOLD_MODEL_COUNT) {
            model_fit(&a, &cfg.gold[target]);
            cfg.gold_next = (uint8_t)((target + 1) % GOLD_MODEL_COUNT);
        } else if (cfg.ns_count < NS_MAX) {
            cfg.ns_id[cfg.ns_count] = mid;
            cfg.ns_fe[cfg.ns_count] = mfe;
            cfg.ns_count++;
        }
        if (target < GOLD_MODEL_COUNT || cfg.metal_sign == 0) {
            cfg.metal_sign = a.pol;
            s_pol = a.pol;
        }
        settings_save();
        char l[17];
        uint8_t p = fmt_P(l, PSTR("Saved ID:"));
        p += fmt_u(l + p, (uint16_t)(mid / 10));
        if (mfe >= 0) { l[p++] = ' '; l[p++] = 'F'; p += fmt_u(l + p, (uint16_t)mfe); }
        l[p] = 0;
        lcd_line(0, l);
        if (target < GOLD_MODEL_COUNT) {
            p = fmt_P(l, PSTR("Gold "));
            p += fmt_u(l + p, gold_model_count()); l[p++] = '/'; p += fmt_u(l + p, GOLD_MODEL_COUNT);
            l[p] = 0;
            lcd_line(1, l);
        } else lcd_line(1, "");
        audio_beep(1500, 150);
        wdt_delay_ms(1200);
    }
    lcd_msg_P(PSTR("Remove target"), PSTR("then press OK"));
    keys_wait_ok();
    lcd_msg_P(k_s_zero, NULL);
    zero_run(ZERO_FRAMES, 1);
}

static void auto_cal_run(void) {
    acc_t a;
    char l[17];
    audio_stop();
    lcd_msg_P(k_s_lift, PSTR("DOWN=go LEFT=esc"));
    keys_wait_release();
    for (;;) {
        key_t k = keys_get(0);
        if (k == KEY_LEFT || k == KEY_OK) { keys_wait_release(); return; }
        if (k == KEY_DOWN) break;
        wdt_delay_ms(10);
    }
    keys_wait_release();
    cfg.delay_us = 0;
    tx_apply();
    balance_run(0);
    if (s_coil_err) return;
    /* سایز کویل از زمان افت خود کویل (Auto Delay): کویل کند/بزرگ => فرکانس کمتر، پالس پهن‌تر */
    {
        uint8_t cd = s_auto_delay;
        cfg.frequency   = (cd <= 12) ? 200 : (cd <= 20) ? 150 : 100;
        cfg.pulse_width = (cd <= 12) ? 150 : (cd <= 20) ? 200 : 250;
        if (cfg.pulse_width > pw_max_for(cfg.frequency)) cfg.pulse_width = pw_max_for(cfg.frequency);
        tx_apply();
        balance_run(0);
        if (s_coil_err) return;
    }
    /* v16.16: قبل از بررسی خاک/نویز به اپراتور فرصت داده می‌شود کویل را روی زمین ببرد */
    for (uint8_t t = 5; t; t--) {
        line_clr(l);
        uint8_t q = fmt_P(l, PSTR("Pump starts: "));
        l[q] = (char)('0' + t);
        lcd_line_P(0, PSTR("Coil to ground!"));
        lcd_line(1, l);
        audio_beep(1000, 60);
        wdt_delay_ms(940);
        if (keys_get(0) == KEY_LEFT) { keys_wait_release(); balance_run(0); return; }
    }
    lcd_msg_P(PSTR("PUMP coil now!"), PSTR("Soil+noise check"));
    audio_beep(1500, 200);
    s_cap_pump = 1;
    s_cap_frames = (uint16_t)(5000U / (s_frame_ms ? s_frame_ms : 20));
    capture_run(&a);
    s_cap_pump = 0;
    s_cap_frames = CAP_FRAMES;
    audio_beep(1500, 100);
    /* v16.9: شدت خاک مطلق (Q2) است و به Sens وابسته نیست (قبلاً نسبت به آستانه وابسته به Sens بود) */
    uint8_t lvl;
    if (!a.why) model_fit(&a, &cfg.soil);
    if (a.st_max < AC_SOIL_LO)       { lvl = 0; cfg.ground = 8; cfg.speed = 6; cfg.delay_us = 0;  cfg.soil_reject = 0; }
    else if (a.st_max < AC_SOIL_HI) { lvl = 1; cfg.ground = 5; cfg.speed = 6; cfg.delay_us = 4;  cfg.soil_reject = cfg.soil.valid ? 3 : 0; }
    else             { lvl = 2; cfg.ground = 3; cfg.speed = 5; cfg.delay_us = 10; cfg.soil_reject = cfg.soil.valid ? 5 : 0; }
    cfg.soil_type = (uint8_t)(2 - lvl);
    cfg.auto_mode = 1;
    s_isr_delay_us = delay_eff();
    settings_save();
    tx_apply();
    line_clr(l);
    uint8_t p = fmt_P(l, lvl == 0 ? PSTR("Soil: Low") : (lvl == 1 ? PSTR("Soil: Medium") : PSTR("Soil: High")));
    (void)p;
    lcd_line(0, l);
    line_clr(l);
    p = 0;
    l[p++] = 'D'; l[p++] = '+'; p += fmt_u(l + p, cfg.delay_us); l[p++] = ' ';
    l[p++] = 'G'; p += fmt_u(l + p, cfg.ground); l[p++] = ' ';
    l[p++] = 'R'; p += fmt_u(l + p, cfg.soil_reject);
    lcd_line(1, l);
    wdt_delay_ms(2500);
    lcd_msg_P(k_s_lift, k_s_bal);
    wdt_delay_ms(1500);
    balance_run(0);
}

/* ---------------------------- Menu ---------------------------------- */
typedef enum {
    MI_AUTO = 0, MI_FREQUENCY, MI_PW, MI_DELAY, MI_GROUND, MI_INTEG, MI_SPEED, MI_SOILTYPE,
    MI_IRONGATE,
    MI_GOLD, MI_GOLDCAL, MI_GOLDCLEAR, MI_NSENSE, MI_NSLIST, MI_NSCLEAR, MI_TONE, MI_VOLUME,
    MI_DEPTHCAL, MI_COIL, MI_BACKLIGHT, MI_CONTRAST, MI_FACTORY, MI_ALL
} menu_item_t;

static const char menu_names[MI_ALL][12] PROGMEM = {
    "Auto", "Frequency", "Pulse Width", "Delay", "Ground", "Integ.W", "Speed", "Soil Type",
    "Iron Gate",
    "Gold Sense", "Gold Cal", "Clear Gold", "Not Sense", "NS List", "Clear NS", "Tone", "Volume",
    "Depth Cal", "Coil Dia", "BackLight", "Contrast", "Factory Rst"
};
static const char gold_names[3][4] PROGMEM = { "OFF", "ON", "ALL" };
static const char soil_names[3][5] PROGMEM = { "Wet", "Norm", "Rock" };

#define CAL_NS   11

static uint8_t fmt_onoff(char *p, uint8_t v) { return v ? fmt_P(p, PSTR("ON")) : fmt_P(p, k_s_off); }
static uint8_t fmt_level(char *p, uint8_t v) { return v ? fmt_u(p, v) : fmt_P(p, k_s_off); }

static uint8_t menu_value(uint8_t it, char *v) {
    uint8_t p = 0;
    if (cfg.auto_mode && it >= MI_FREQUENCY && it <= MI_SOILTYPE && !(it == MI_DELAY && !cfg.delay_us)) v[p++] = 'A';
    switch ((menu_item_t)it) {
        case MI_AUTO:       p = fmt_onoff(v, cfg.auto_mode); v[p++] = 0x7E; break;
        case MI_FREQUENCY:  p += fmt_u(v + p, cfg.frequency); break;
        case MI_PW:         p += fmt_u(v + p, cfg.pulse_width); break;
        case MI_DELAY:
            if (cfg.delay_us) { v[p++] = '+'; p += fmt_u(v + p, cfg.delay_us); }
            else { p = fmt_P(v, PSTR("Auto")); p += fmt_u(v + p, s_auto_delay); }
            break;
        case MI_GROUND:     p += fmt_level(v + p, cfg.ground); break;
        case MI_SPEED:      p += fmt_u(v + p, cfg.speed); break;
        case MI_SOILTYPE:   p += fmt_P(v + p, soil_names[cfg.soil_type % 3]); break;
        case MI_INTEG:      p = fmt_u(v, cfg.integral); break;
        case MI_IRONGATE:   p = fmt_u(v, cfg.iron_reject); break;
        case MI_NSLIST:     p = fmt_u(v, cfg.ns_count); v[p++] = 0x7E; break;
        case MI_GOLD:       p = fmt_P(v, gold_names[cfg.gold_mode % 3]); break;
        case MI_GOLDCAL:    p = fmt_u(v, gold_model_count()); v[p++] = '/'; p += fmt_u(v + p, GOLD_MODEL_COUNT); v[p++] = 0x7E; break;
        case MI_NSENSE:     p = fmt_u(v, cfg.ns_count); v[p++] = '/'; p += fmt_u(v + p, NS_MAX); v[p++] = 0x7E; break;
        case MI_TONE:       p = fmt_u(v, cfg.tone); break;
        case MI_VOLUME:     p = fmt_level(v, s_volume); break;
        case MI_DEPTHCAL:
            if (cfg.depth_ref_amp) v[p++] = '*';
            if (cfg.depth_a2) v[p++] = '*';
            v[p++] = 0x7E; break;
        case MI_COIL:
            if (cfg.coil_cm) { p += fmt_u(v + p, cfg.coil_cm); v[p++] = 'c'; v[p++] = 'm'; }
            else p = fmt_P(v + p, PSTR("Auto"));
            break;
        case MI_BACKLIGHT:  p = fmt_level(v, cfg.backlight); break;
        case MI_CONTRAST:   p = fmt_u(v, cfg.contrast); break;
        case MI_GOLDCLEAR: case MI_NSCLEAR: case MI_FACTORY: v[p++] = 0x7E; break;
        default: break;
    }
    return p;
}

static void menu_row(uint8_t row, uint8_t it, uint8_t cursor) {
    char l[LCD_COLS + 1], v[8];
    line_clr(l);
    l[LCD_COLS] = 0;
    l[0] = cursor ? CH_CURSOR : ' ';
    char nm[12];
    uint8_t n = fmt_P(nm, menu_names[it]);
    uint8_t vl = menu_value(it, v);
    uint8_t room = (uint8_t)(LCD_COLS - 1 - vl - (vl ? 1 : 0));
    if (n > room) n = room;
    memcpy(l + 1, nm, n);
    memcpy(l + LCD_COLS - vl, v, vl);
    lcd_line(row, l);
}

static void menu_draw(uint8_t sel) {
#define MENU_ROWS 2
    uint8_t top = (uint8_t)((sel / MENU_ROWS) * MENU_ROWS);
    for (uint8_t i = 0; i < MENU_ROWS; i++) {
        uint8_t it = (uint8_t)(top + i);
        if (it < MI_ALL) menu_row(i, it, sel == it); else lcd_line(i, "");
    }
}

static uint8_t adj_u8(uint8_t v, int8_t d, uint8_t lo, uint8_t hi) {
    int16_t n = (int16_t)v + d;
    if (n < lo) n = lo;
    if (n > hi) n = hi;
    return (uint8_t)n;
}

static uint16_t tone_preview(void);
static uint8_t menu_adjust(uint8_t sel, int8_t dir, uint8_t fast) {
    if (sel >= MI_FREQUENCY && sel <= MI_SOILTYPE) cfg.auto_mode = 0;   /* تغییر دستی => Auto خاموش */
    switch ((menu_item_t)sel) {
        case MI_FREQUENCY: {
            int16_t f = (int16_t)cfg.frequency + dir * (fast ? 10 : 1);
            if (f < TX_PPS_MIN) f = TX_PPS_MIN;
            if (f > TX_PPS_MAX) f = TX_PPS_MAX;
            cfg.frequency = (uint16_t)f;
            if (cfg.pulse_width > pw_max_for(cfg.frequency)) cfg.pulse_width = pw_max_for(cfg.frequency);
            tx_apply();
            break;
        }
        case MI_PW: {
            int16_t w = (int16_t)cfg.pulse_width + dir * (fast ? 25 : TX_PW_STEP_US);
            int16_t mx = (int16_t)pw_max_for(cfg.frequency);
            if (w < TX_PW_MIN_US) w = TX_PW_MIN_US;
            if (w > mx) w = mx;
            cfg.pulse_width = (uint16_t)w;
            tx_apply();
            break;
        }
        case MI_DELAY: {
            uint8_t od = cfg.delay_us;
            cfg.delay_us = adj_u8(od, (int8_t)(dir * (fast ? 5 : 1)), 0, DELAY_MAX_US);
            if (!cfg.delay_us && dir < 0 && od) {
                /* Delay = Auto: دیلی کویل دوباره اندازه‌گیری می‌شود (کویل دور از فلز) */
                lcd_msg_P(k_s_adly, PSTR("coil in the air"));
                auto_delay_run();
                keys_wait_release();
            }
            s_isr_delay_us = delay_eff();
            break;
        }
        case MI_VOLUME:
            s_volume = adj_u8(s_volume, dir, 0, 10);
            eeprom_update_byte((uint8_t *)(uintptr_t)EEPROM_VOL_ADDR, s_volume);
            audio_beep(tone_preview(), 60);
            return 0;
        case MI_GROUND:    cfg.ground = adj_u8(cfg.ground, dir, 0, 10); break;
        case MI_SPEED:     cfg.speed = adj_u8(cfg.speed, dir, 1, 10); break;
        case MI_BACKLIGHT: cfg.backlight = adj_u8(cfg.backlight, dir, 0, 10); lcd_set_backlight(cfg.backlight); break;
        case MI_CONTRAST:  cfg.contrast = adj_u8(cfg.contrast, dir, 0, CONTRAST_MAX); lcd_set_contrast(cfg.contrast); break;
        case MI_TONE:
            cfg.tone = adj_u8(cfg.tone, dir, 1, 12);
            audio_beep(tone_preview(), 60);
            break;
        case MI_GOLD:      cfg.gold_mode = adj_u8(cfg.gold_mode, dir, 0, 2); break;
        case MI_INTEG:     cfg.integral = adj_u8(cfg.integral, (int8_t)(dir * (fast ? 10 : 2)), INTEG_MIN_US, INTEG_MAX_US); break;
        case MI_IRONGATE:  cfg.iron_reject = adj_u8(cfg.iron_reject, dir, 0, IRON_SET_MAX); break;
        case MI_SOILTYPE:
            cfg.soil_type = adj_u8(cfg.soil_type, dir, 0, 2);
            soil_type_apply(cfg.soil_type);
            tx_apply();
            break;
        case MI_COIL:
            /* قطر کویل دستی (چرخه‌ای)؛ depth_a2 جدا می‌ماند: قطر دستی بر تخمین Depth Cal اولویت دارد */
            cfg.coil_cm = adj_u8(cfg.coil_cm, (int8_t)(dir * (fast ? 10 : 5)), 0, 99);
            break;
        default: return 0;
    }
    return 1;
}

static void audio_update(const det_t *r, uint8_t frame_no);

/* Depth Cal: یک هدف مرجع در عمق Depth Ref جارو می‌شود و قله سیگنال آن ذخیره می‌شود */
static int32_t depth_sweep(uint8_t cm) {
    char l[LCD_COLS + 1];
    frame_t f;
    dsp_t d;
    det_t r;
    uint16_t eb[ET_N];
    int32_t mx = 0, thr = 1;
    line_clr(l);
    uint8_t p = fmt_P(l, PSTR("Target @"));
    p += fmt_u(l + p, cm);
    l[p++] = 'c'; l[p++] = 'm';
    lcd_line(0, l);
    lcd_line_P(1, k_s_okgo);
    if (!keys_wait_ok()) return -1;
    lcd_line_P(1, PSTR("Sweeping..."));
    memset(&r, 0, sizeof(r));
    uint8_t keep_pp = s_pinpoint;
    s_pinpoint = 1;
    dsp_reset();
    s_learn = 0;
    s_nf = NF_INIT * 2;
    et_flush();
    uint16_t starve = 0;
    for (uint16_t t = 0; t < 5000U; ) {
        wdt_reset();
        if (!frame_get(&f)) {
            /* v16.5: اگر نمونه‌برداری متوقف شد حلقه برای همیشه منتظر نماند (مثل حلقه اصلی) */
            _delay_us(100);
            if (++starve > (uint16_t)(s_frame_ms * 30U + 2000U)) { starve = 0; tx_apply(); et_flush(); }
            continue;
        }
        starve = 0;
        dsp_frame(&f, &d);
        detect_run(&d, &r);
        if (et_get(eb)) et_search_block(eb, &d, &r);
        audio_update(&r, (uint8_t)(t >> 4));
        if (r.cls != CLS_OVL && r.strength > mx) { mx = r.strength; thr = r.thr; }
#if POWER_LIMIT
        demo_add_ms(s_frame_ms);
#endif
        t += s_frame_ms;
    }
    audio_stop();
    s_pinpoint = keep_pp;
    if (mx < ((cm > 10) ? 2 : 3) * thr) {
        lcd_msg_P(PSTR("No target seen"), PSTR("not saved"));
        p = fmt_P(l, PSTR("Sig:"));
        p += fmt_u(l + p, (uint16_t)clamp32(mx, 0, 9999));
        p += fmt_P(l + p, PSTR(" T:"));
        p += fmt_u(l + p, (uint16_t)clamp32(thr, 0, 9999));
        l[p] = 0;
        wdt_delay_ms(1200);
        lcd_line(0, l);                 /* LCD فقط 2 سطر دارد (حداکثر 15 کاراکتر) */
        lcd_line_P(1, PSTR("Raise sens/depth"));
        wdt_delay_ms(1500);
        return 0;
    }
    return mx;
}

/* a^2 از دو نقطه: q = (A1/A2)^(1/3) = (a^2+z2^2)/(a^2+z1^2) */
static int32_t depth_fit_a2(int32_t a1, int32_t a2, uint8_t z2) {
    int32_t q = (int32_t)pow2q8(((int32_t)log2q8((uint32_t)a1) - (int32_t)log2q8((uint32_t)a2)) / 3);
    int32_t num = (int32_t)z2 * z2 * 256L - q * 100L;
    int32_t den = q - 256;
    if (den <= 0 || num <= 0) return DEPTH_A2_MIN;
    return clamp32(num / den, DEPTH_A2_MIN, DEPTH_A2_MAX);
}

/* Depth Cal سه‌نقطه‌ای: همان هدف در 10، 30 و 60cm => شعاع موثر کویل و مرجع دورترین نقطه */
static const uint8_t k_dcal_cm[3] PROGMEM = { 10, 30, 60 };
static void depth_cal_run(void) {
    audio_stop();
    lcd_msg_P(PSTR("Depth Cal: lift"), k_s_okgo);
    if (!keys_wait_ok()) return;
    balance_run(0);
    if (s_coil_err) return;
    int32_t a1 = depth_sweep(10);
    if (a1 <= 0) return;
    int32_t af = a1;
    uint8_t zf = 10;
    for (uint8_t i = 1; i < 3; i++) {
        audio_beep(1500, 100);
        uint8_t z = pgm_read_byte(&k_dcal_cm[i]);
        int32_t a = depth_sweep(z);
        if (a <= 0 || a >= af) break;
        af = a; zf = z;
    }
    cfg.depth_ref_cm = zf;
    cfg.depth_ref_amp = af;
    cfg.depth_a2 = (zf > 10) ? depth_fit_a2(a1, af, zf) : 0;
    settings_save();
    char l[LCD_COLS + 1];
    line_clr(l);
    uint8_t p = fmt_P(l, PSTR("10-"));
    p += fmt_u(l + p, zf);
    p += fmt_P(l + p, PSTR("cm r="));
    if (cfg.depth_a2) { p += fmt_u(l + p, isqrt32((uint32_t)cfg.depth_a2)); l[p++] = 'c'; l[p++] = 'm'; }
    else l[p++] = '?';
    lcd_msg_P(PSTR("Depth saved"), PSTR(""));
    lcd_line(1, l);
    wdt_delay_ms(1500);
}

static uint8_t confirm_P(PGM_P what) {
    lcd_msg_P(what, PSTR("OK=Yes LEFT=No"));
    return keys_wait_ok();
}

static void ns_list_run(void) {
    uint8_t sel = 0;
    char l[LCD_COLS + 1];
    keys_wait_release();
    while (cfg.ns_count) {
        uint8_t p;
        line_clr(l);
        p = fmt_P(l, PSTR("NS"));
        p += fmt_u(l + p, (uint16_t)(sel + 1));
        l[p++] = '/';
        p += fmt_u(l + p, cfg.ns_count);
        p += fmt_P(l + p, PSTR(" ID"));
        p += fmt_u(l + p, (uint16_t)(cfg.ns_id[sel] / 10));
        if (cfg.ns_fe[sel] >= 0) { p += fmt_P(l + p, PSTR(" F")); fmt_u(l + p, (uint16_t)cfg.ns_fe[sel]); }
        lcd_line(0, l);
        lcd_line_P(1, PSTR("OK=Del LEFT=Back"));
        key_t k;
        while ((k = keys_get(0)) == KEY_NONE) wdt_delay_ms(20);
        keys_wait_release();
        if (k == KEY_LEFT) return;
        if (k == KEY_UP) sel = sel ? (uint8_t)(sel - 1) : (uint8_t)(cfg.ns_count - 1);
        else if (k == KEY_DOWN) { if (++sel >= cfg.ns_count) sel = 0; }
        else if (k == KEY_OK && confirm_P(PSTR("Delete this NS?"))) {
            for (uint8_t i = sel; i + 1 < cfg.ns_count; i++) {
                cfg.ns_id[i] = cfg.ns_id[i + 1];
                cfg.ns_fe[i] = cfg.ns_fe[i + 1];
            }
            cfg.ns_count--;
            cfg.ns_id[cfg.ns_count] = 0;
            cfg.ns_fe[cfg.ns_count] = 0;
            settings_save();
            if (sel >= cfg.ns_count) sel = 0;
        }
    }
    lcd_msg_P(PSTR("NS list empty"), NULL);
    wdt_delay_ms(800);
}

static uint8_t s_menu_sel;   /* v16.18: منو از آخرین گزینه باز شود */
static uint8_t menu_run(void) {
    uint16_t f0 = cfg.frequency, pw0 = cfg.pulse_width;
    uint8_t  d0 = cfg.delay_us, i0 = cfg.integral, a0 = s_auto_delay;
    uint8_t  sel = (s_menu_sel < MI_ALL) ? s_menu_sel : 0;
    uint16_t idle = 0;
    uint8_t  save_tk = 0;

    audio_stop();
    keys_wait_release();
    menu_draw(sel);

    while (idle < MENU_TIMEOUT_TK) {
        wdt_reset();
        battery_poll();
        key_t k = keys_get(1);
        if (k == KEY_NONE) {
            wdt_delay_ms(MENU_TICK_MS);
            idle++;
            /* ذخیره خودکار: 1 ثانیه بعد از آخرین تغییر */
            if (s_dirty && ++save_tk >= MENU_SAVE_TK) { settings_save(); save_tk = 0; }
            continue;
        }
        idle = 0;
        save_tk = 0;
        if (k == KEY_OK) break;
        if (k == KEY_UP) sel = sel ? (uint8_t)(sel - 1) : (uint8_t)(MI_ALL - 1);
        if (k == KEY_DOWN) sel = (sel + 1 < MI_ALL) ? (uint8_t)(sel + 1) : 0;
        if (k == KEY_LEFT || k == KEY_RIGHT) {
            int8_t dir = (k == KEY_RIGHT) ? 1 : -1;
            uint8_t act = 1;
            if (sel == MI_AUTO) {
                if (dir > 0) auto_cal_run();
                else { cfg.auto_mode = 0; s_dirty = 1; act = 0; }
            } else if (sel == MI_GOLDCAL) {
                if (dir > 0) cal_run(cfg.gold_next);
            } else if (dir > 0 && sel == MI_NSENSE) {
                if (cfg.ns_count >= NS_MAX) {
                    lcd_msg_P(PSTR("NS list full"), PSTR("use Clear NS"));
                    wdt_delay_ms(1000);
                } else cal_run(CAL_NS);
            } else if (dir > 0 && sel == MI_NSLIST) {
                ns_list_run();
            } else if (dir > 0 && sel == MI_DEPTHCAL) {
                depth_cal_run();
            } else if (dir > 0 && sel == MI_GOLDCLEAR) {
                if (confirm_P(PSTR("Clear Gold Cal?"))) {
                    memset(cfg.gold, 0, sizeof(cfg.gold));
                    cfg.gold_next = 0;
                    settings_save();
                }
            } else if (dir > 0 && sel == MI_NSCLEAR) {
                if (confirm_P(PSTR("Clear Not-Sense?"))) {
                    cfg.ns_count = 0;
                    memset(cfg.ns_id, 0, sizeof(cfg.ns_id));
                    memset(cfg.ns_fe, 0, sizeof(cfg.ns_fe));
                            settings_save();
                }
            } else if (dir > 0 && sel == MI_FACTORY) {
                if (confirm_P(PSTR("Factory reset?"))) {
                    settings_defaults();
                    s_pol = 0;
                    lcd_set_contrast(cfg.contrast);
                    lcd_set_backlight(cfg.backlight);
                    tx_apply();
                    settings_save();
                }
            } else {
                act = 0;
                if (menu_adjust(sel, dir, s_key_hold > 60)) s_dirty = 1;
            }
            if (act) keys_wait_release();
        }
        menu_draw(sel);
    }

    s_menu_sel = sel;
    if (s_dirty) settings_save();
    keys_wait_release();
    lcd_clear();
    return (cfg.frequency != f0 || cfg.pulse_width != pw0 || cfg.delay_us != d0 || cfg.integral != i0 ||
            s_auto_delay != a0);
}

/* ---------------------------- Search display ------------------------ */
static det_t   s_disc;
static uint16_t s_disc_hold;
static int32_t  s_disc_pk;
static uint32_t s_pp_peak;
static cls_t    s_cls_shown;

#if DEMO_MIN_UI
/* نسخهٔ دمو: فقط اطلاعات حیاتی (قدرت/آستانه/نوع هدف)؛ میتر، عمق تخمینی،
   ID متنی و صفحهٔ پینپوینت حذف شدند تا DSP/تفکیک/کالیبره دستنخورده بماند. */
static void show_search(const det_t *r, uint8_t blink) {
    (void)blink;
    char l[LCD_COLS + 1];
    line_clr(l);
    uint8_t p = fmt_P(l, PSTR("S:"));
    p += fmt_u(l + p, (uint16_t)clamp32(r->strength / 2, 0, 999));
    l[p++] = ' '; l[p++] = 'T';
    p += fmt_u(l + p, (uint16_t)clamp32(r->thr, 0, 999));
    lcd_line(0, l);
    line_clr(l);
    if (r->cls == CLS_OVL) fmt_P(l, PSTR("OVERLOAD"));
    else if (r->cls == CLS_GOLD) fmt_P(l, PSTR("GOLD"));
    else if (r->cls == CLS_IRON) fmt_P(l, PSTR("IRON"));
    else if (r->cls == CLS_NONFE) fmt_P(l, PSTR("NON-FE"));
    else if (IS_VOID(r->cls)) fmt_P(l, PSTR("VOID"));
    else if (r->cls != CLS_NONE) fmt_P(l, PSTR("TARGET"));
    else fmt_P(l, PSTR("READY"));
    lcd_line(1, l);
}
#else
static void put_right(char *l, const char *v, uint8_t n) { memcpy(l + 16 - n, v, n); }

static void line1_settings(char *l) {
    char t[24];
    uint8_t p = 0;
    for (uint8_t sp = 1; ; sp = 0) {
        p = 0;
        t[p++] = 'S'; p += fmt_u(t + p, cfg.sens); if (sp) t[p++] = ' ';
        t[p++] = 'D'; if (cfg.delay_us) p += fmt_u(t + p, cfg.delay_us); else t[p++] = 'A';
        if (sp) t[p++] = ' ';
        t[p++] = 'F'; p += fmt_u(t + p, cfg.frequency); if (sp) t[p++] = ' ';
        t[p++] = 'P'; p += fmt_u(t + p, cfg.pulse_width);
        if (p <= 16 || !sp) break;
    }
    memcpy(l, t, (p > 16) ? 16 : p);
}

/* مدل حلقه + هدف دوقطبی: A(z) = K * (a^2/(a^2+z^2))^3 ؛ a = شعاع موثر کویل.
   نزدیک کویل بزرگ سیگنال تخت است و دور از آن ~ z^-6 ؛ عمق فقط برای هدف هم‌اندازه مرجع درست است */
static int16_t depth_cm(int32_t a, int32_t thr) {
    if (a <= 0) return -1;
    int32_t ref = cfg.depth_ref_amp ? cfg.depth_ref_amp : ((thr > 0) ? thr : 1) * DEPTH_DEF_X;
    uint32_t zr = cfg.depth_ref_amp ? cfg.depth_ref_cm : 10;
    /* قطر کویل دستی (Coil Dia) بر تخمین Depth Cal و پیش‌فرض اولویت دارد */
    uint32_t a2 = cfg.coil_cm ? ((uint32_t)cfg.coil_cm * cfg.coil_cm) / 4
                            : (cfg.depth_a2 ? (uint32_t)cfg.depth_a2 : DEPTH_A2_DEF);
    int32_t l = ((int32_t)log2q8((uint32_t)ref) - (int32_t)log2q8((uint32_t)a)) / 3;
    uint32_t sq = ((zr * zr + a2) * pow2q8(l)) >> 8;
    return (int16_t)clamp32((sq > a2) ? isqrt32(sq - a2) : 1, 1, DEPTH_MAX_CM);
}

/* ---------------- صفحه‌های 16x2 ----------------
 * جستجو:  سطر 0 = ID، نوع هدف و عمق (بدون هدف: تنظیمات)  سطر 1 = میتر 7 خانه، عدد سنس، شمارنده یا باتری
 * UP:      سطر 0 = میتر 4 خانه، عمق، شمارنده              سطر 1 = مقیاس Fe..GOLD با نشانگر ID
 * پین‌پوینت: سطر 0 = صورت، علامت، عمق، شمارنده              سطر 1 = میتر 10 خانه (ریشه دوم) و عدد */
/* v16.12: مربع توپر برای همه اهداف/حفره/سنس؛ ستاره توپر فقط طلا؛ Overload خانه پر */
static uint8_t sym_for(cls_t c) {
    switch (c) {
        case CLS_GOLD:  return CH_GOLD;
        case CLS_OVL:   return CH_FULL;
        case CLS_NEG:
        case CLS_NEGM:  return CH_VOID;
        case CLS_NONE:  return ' ';
        default:        return CH_METAL;
    }
}

static void meter16(char *l, uint8_t cells, uint8_t lvl, cls_t c) {
    uint8_t sy = sym_for(c);
    for (uint8_t i = 0; i < cells; i++) l[i] = (char)((i < lvl) ? sy : CH_EMPTY);
}

static void meter_stair(char *l, uint8_t lvl, cls_t c) {
    uint8_t sy = sym_for(c);
    for (uint8_t i = 0; i < 7; i++) l[i] = (char)((i < lvl) ? sy : CH_EMPTY);
}

static uint8_t fmt_depth(char *v, int16_t cm) {
    uint8_t n;
    if (cm < 0) { v[0] = '-'; v[1] = '-'; v[2] = 'c'; v[3] = 'm'; return 4; }
    if (cm < 100) { n = fmt_u(v, (uint16_t)cm); v[n++] = 'c'; v[n++] = 'm'; }
    else { v[0] = (char)('0' + cm / 100); v[1] = '.'; v[2] = (char)('0' + (cm / 10) % 10); v[3] = 'm'; n = 4; }
    if (!cfg.depth_ref_amp) v[n++] = '?';
    return n;
}

static void show_pinpoint16(const det_t *r) {
    char l[17], v[8];
    uint8_t n;
    cls_t c = r->cls;
    line_clr(l);
    l[0] = (c == CLS_GOLD) ? CH_GOLD : (c == CLS_IRON) ? 'F' : ' ';
    l[2] = (char)sym_for(c);
    n = fmt_depth(v, (c != CLS_NONE && !IS_VOID(c) && c != CLS_OVL) ? depth_cm(r->strength, r->thr) : -1);
    memcpy(l + 4, v, n);
    lcd_line(0, l);
    line_clr(l);
    uint32_t pk = s_pp_peak ? s_pp_peak : 1, st = (r->strength > 0) ? (uint32_t)r->strength : 0;
    while (pk > 0xFFFFFFUL) { pk >>= 1; st >>= 1; }
    if (st > pk) st = pk;
    uint8_t lvl = (c == CLS_OVL) ? 10 : (uint8_t)(isqrt32(((st << 8) / pk) * 100UL) / 16U);
    meter16(l, 10, lvl, (c == CLS_NONE) ? CLS_OVL : c);
    n = fmt_u(v, (uint16_t)clamp32(r->strength / 2, 0, 999));
    memcpy(l + 14 - n, v, n);
    lcd_line(1, l);
}

static void show_search(const det_t *r, uint8_t blink) {
    char l[17], v[12];
    uint8_t n;
    if (s_pinpoint) { show_pinpoint16(r); return; }
    line_clr(l);
    int32_t thr = r->thr ? r->thr : 1;
    uint8_t held = s_disc_hold != 0 && !IS_VOID(r->cls);
    const det_t *d = held ? &s_disc : r;
    uint8_t live = !held && r->cls != CLS_NONE && r->cls != CLS_OVL && !IS_VOID(r->cls);
    int16_t cm = held ? depth_cm(s_disc_pk, d->thr) : live ? depth_cm(r->strength, thr) : -1;
    if (r->cls == CLS_OVL) {
        fmt_P(l, PSTR("ID:-- OVERLOAD"));
    } else if (d->id10 >= 0 && (d->cls == CLS_IRON || d->cls == CLS_NONFE || d->cls == CLS_GOLD)) {
        uint8_t id = (uint8_t)clamp32(d->id10 / 10, 0, 99);
        uint8_t p = fmt_P(l, PSTR("ID:"));
        l[p++] = (char)('0' + id / 10); l[p++] = (char)('0' + id % 10); p++;
        p += fmt_P(l + p, (d->cls == CLS_GOLD) ? PSTR("GOLD ") : (d->cls == CLS_IRON) ? PSTR("FE:") : PSTR("NON-FE:"));
        if (d->fe >= 0) {
            int16_t fr = (int16_t)clamp32(((cfg.iron_reject ? iron_gate() : 200) - d->fe) / 2, -99, 99);
            l[p++] = (fr < 0) ? '-' : '+';
            fmt_u(l + p, (uint16_t)abs32(fr));
        } else if (d->cls == CLS_GOLD) {
            n = fmt_depth(v, cm);
            put_right(l, v, n);
        } else { l[p++] = '-'; l[p] = '-'; }
    } else if (held || r->cls != CLS_NONE) {
        PGM_P t;
        switch (d->cls) {
            case CLS_GOLD: t = PSTR("GOLD"); break;
            case CLS_IRON: t = PSTR("IRON"); break;
            case CLS_NS:   t = PSTR("NS"); break;
            case CLS_NEG:  t = PSTR("VOID"); break;
            case CLS_NEGM: t = PSTR("VD+M"); break;
            case CLS_UNK:  t = PSTR("----"); break;
            default:       t = PSTR("NONF"); break;
        }
        fmt_P(l, PSTR("ID:--"));
        if (d->id10 >= 0) {
            uint8_t id = (uint8_t)clamp32(d->id10 / 10, 0, 99);
            l[3] = (char)('0' + id / 10); l[4] = (char)('0' + id % 10);
        }
        fmt_P(l + 6, t);
        n = fmt_depth(v, cm);
        put_right(l, v, n);
    } else {
        line1_settings(l);
    }
    lcd_line(0, l);

    line_clr(l);
    if (BAT_LOW() && !held) {
        fmt_P(l, PSTR("Low Battery"));
    } else {
        uint8_t lvl = (r->cls == CLS_OVL) ? 7 : (r->cls == CLS_NONE) ? 0 : (uint8_t)clamp32((r->strength * 2L) / thr, 1, 7);
        meter_stair(l, lvl, r->cls);
        int32_t sg = (s_pol > 0) ? r->s4 : -r->s4;
        int32_t sgn = (r->cls == CLS_OVL) ? 999 : (abs32(r->strength) / 2);
        uint8_t neg = (IS_VOID(r->cls) || (r->cls != CLS_OVL && sg < 0 && r->strength >= thr)) && sgn != 0;
        n = fmt_u(v, (uint16_t)clamp32(sgn, 0, 999));
        if (neg) { memmove(v + 1, v, n); v[0] = '-'; n++; }
        memcpy(l + 11 - n, v, n);
        if (blink && (s_oob || s_noisy)) {
            memcpy_P(l + 12, s_oob ? PSTR("BAL!") : PSTR("NOIS"), 4);
        } else {
            uint16_t bt = (uint16_t)((s_bat_mv + 50U) / 100U);
            n = fmt_u(v, bt / 10); v[n++] = '.'; v[n++] = (char)('0' + bt % 10);
            put_right(l, v, n);
        }
    }
    lcd_line(1, l);
}

#endif /* DEMO_MIN_UI */


/* ---------------------------- Warnings ------------------------------
 * BAL : خط مبنا نسبت به لحظه Balance بیش از OOB_LIM_Q2 دور شده (رانش دما/ولتاژ یا تغییر شدید زمین) => دوباره Balance (DOWN)
 * NOIS: میانگین نویز بالا (تداخل برق/موبایل/هام) => سنس را کم کن یا از منبع دور شو */
static void warn_update(const det_t *r) {
    if (s_pinpoint || r->cls == CLS_OVL || s_learn) return;
    /* v16.19P: حداکثر انحراف مطلق هر تپ (جمع جبری انحرافهای مخالف را خنثی میکرد) */
    int32_t dr = 0;
    for (uint8_t i = 0; i < s_integ_taps; i++) {
        int32_t di = abs32((s_base[i] - s_base_ref[i]) >> 12);
        if (di > dr) dr = di;
    }
    if (dr > OOB_LIM_Q2) {
        if (s_oob_ms < 60000U) s_oob_ms += s_frame_ms;
        if (!s_oob && s_oob_ms >= OOB_HOLD_MS) {
            s_oob = 1;
            audio_beep(900, 60);
        }
    } else if (dr < (OOB_LIM_Q2 * 3L) / 4L) {
        s_oob = 0; s_oob_ms = 0;
    }
    if ((s_nf >> 4) > NOISE_WARN_Q2) {
        if (s_noisy_ms < 60000U) s_noisy_ms += s_frame_ms;
        if (s_noisy_ms >= NOISE_HOLD_MS) s_noisy = 1;
    } else if ((s_nf >> 4) < (NOISE_WARN_Q2 * 3) / 4) {
        s_noisy = 0; s_noisy_ms = 0;
    }
}

/* ---------------------------- Audio logic --------------------------- */
static uint16_t tone_scale(uint32_t f) {
    f = (f * 13U) / 12U;
    if (f > 4000UL) f = 4000UL;
    return (uint16_t)f;
}

/* v16.18: صداهای اورجینال (اندازه‌گیری‌شده از HEX v3.23 در شبیه‌ساز)
   Tone 8: سه‌صدایی 1225/600/300Hz با قوی شدن سنس؛ Tone 9: VCO نزولی ~1000->725Hz؛ Tone 10: VCO صعودی ~790->1110Hz
   Tone 1..7: تک/دو/سه‌صدایی ثابت؛ Tone 11: طلا (زیر/بم بر اساس ID)؛ Tone 12: طلا (VCO حساس به سیگنال ضعیف) */
#define TONE_F_HI         1221            /* اورجینال: Fast PWM تایمر2، 20MHz/64/256 */
#define TONE_F_MID        610             /* 20MHz/128/256 */
#define TONE_F_LO         305             /* 20MHz/256/256 */
#ifndef T8_MID_Q8
#define T8_MID_Q8         470             /* x (Q8) برای صدای وسط؛ هم‌تراز با اورجینال در شبیه‌ساز */
#endif
#ifndef T8_LO_Q8
#define T8_LO_Q8          1020            /* x (Q8) برای صدای بم */
#endif
#define T8_HYS_Q8         48
/* g(x): x = log2(قدرت/آستانه) Q8 => تغییر فرکانس VCO اورجینال (Hz) */
static const uint16_t k_vco_x[6] PROGMEM = { 0, 150, 330, 640, 1030, 1430 };
static const uint16_t k_vco_g[6] PROGMEM = { 0, 25, 75, 150, 225, 275 };

static uint16_t vco_g(int16_t x) {
    if (x <= 0) return 0;
    for (uint8_t i = 1; i < 6; i++) {
        uint16_t x1 = pgm_read_word(&k_vco_x[i]);
        if ((uint16_t)x <= x1) {
            uint16_t x0 = pgm_read_word(&k_vco_x[i - 1]);
            uint16_t g0 = pgm_read_word(&k_vco_g[i - 1]), g1 = pgm_read_word(&k_vco_g[i]);
            return (uint16_t)(g0 + ((uint32_t)(g1 - g0) * (uint16_t)(x - x0)) / (x1 - x0));
        }
    }
    return 290;
}

static uint16_t tone_freq(const det_t *r, int16_t x, uint8_t frame_no) {
    static const uint16_t k3[3] PROGMEM = { TONE_F_HI, TONE_F_MID, TONE_F_LO };
    uint8_t t = cfg.tone;
    if (t <= 3) return pgm_read_word(&k3[t - 1]);
    if (t <= 6) {   /* دوصدایی متناوب (هر فریم) */
        uint8_t b = frame_no & 1;
        uint8_t i = (t == 4) ? b : (t == 5) ? (uint8_t)(b + 1) : (uint8_t)(b << 1);
        return pgm_read_word(&k3[i]);
    }
    if (t == 7) return pgm_read_word(&k3[frame_no % 3]);
    if (t == 8) {
        /* پله با پسماند تا صدا بین دو پله نپرد */
        uint8_t lv = s_t8lev;
        if (lv < 2 && x >= T8_LO_Q8) lv = 2;
        else if (lv == 2 && x < T8_LO_Q8 - T8_HYS_Q8) lv = 1;
        if (lv == 0 && x >= T8_MID_Q8) lv = 1;
        else if (lv == 1 && x < T8_MID_Q8 - T8_HYS_Q8) lv = 0;
        s_t8lev = lv;
        return pgm_read_word(&k3[lv]);
    }
    uint16_t g = vco_g(x), f;
    if (t == 9) f = (uint16_t)(1000U - g);
    else if (t == 10) f = (uint16_t)(790U + g + (g >> 3));
    else if (t == 11) {
        /* طلا: ID کم (طلای ریز/ناگت کوچک) => زیر، ID زیاد (فلز بزرگ) => بم؛ تفکیک‌نشده => صدای ثابت 1225 */
        if (r->id10 < 0) f = TONE_F_HI;
        else f = (uint16_t)clamp32(1700L - (int32_t)r->id10 * 13L / 10L, 400, 1700);
    } else {
        /* Tone 12 طلا: VCO صعودی با شیب 2 برابر در ناحیه ضعیف تا تغییر کوچک سیگنال طلای ریز شنیده شود */
        f = (uint16_t)(500U + ((g * 5U) >> 1));
    }
    return f;
}

/* پیش‌نمایش منو: همان صدای شروع سنس تون انتخاب‌شده */
static uint16_t tone_preview(void) {
    det_t d;
    memset(&d, 0, sizeof d);
    d.cls = CLS_NONFE;
    d.id10 = -1;
    s_t8lev = 0;
    return tone_freq(&d, 0, 0);
}

static void audio_update(const det_t *r, uint8_t frame_no) {
    uint16_t f = 0;
    int32_t thr = r->thr ? r->thr : 1;
    int32_t ratio16 = (r->strength * 16L) / thr;
    /* x = log2(قدرت/آستانه) Q8 منهای 200 (هم‌ترازی پله‌ها و VCO با HEX اورجینال در شبیه‌ساز) */
    int16_t x = (ratio16 > 16) ? (int16_t)((int32_t)log2q8((uint32_t)ratio16) - 4 * 256 - 200) : 0;

    uint8_t g_lo = (cfg.gold_mode == 1 && r->cls == CLS_NONFE);
    if (BAT_LOW()) {
        f = 0;
    } else if (r->cls == CLS_OVL) {
        f = (frame_no & 4) ? 1800 : 1400;
    } else if (s_pinpoint) {
        if (r->cls != CLS_NONE && !IS_VOID(r->cls))
            f = tone_scale(400UL + (uint32_t)clamp32((ratio16 - 16) * 15L, 0, 2000));
    } else {
        uint8_t snd = (r->cls == CLS_NONFE || r->cls == CLS_UNK || r->cls == CLS_GOLD);
        /* Iron Reject: صدا (حتی کلاس قبلی طلا/حفره) از اولین فریم آهن تا IRON_HOLD_FR فریم غیرآهنی پشت‌سرهم قطع است */
        uint8_t imute = cfg.iron_reject && (r->cls == CLS_IRON || s_raw_iron);
        if (!cfg.iron_reject && r->cls == CLS_IRON) snd = 1;
        if (imute) s_t8lev = 0;
        else if (snd) f = g_lo ? 450 : tone_freq(r, x, frame_no);   /* v16.19: Gold Sense ON => غیرآهنی صدای بم */
#if VOID_TONE
        else if (r->cls == CLS_NEGM) f = 500;   /* حفره همراه فلز */
        else if (r->cls == CLS_NEG) f = TONE_F_LO;   /* حفره */
#endif
        else s_t8lev = 0;
    }
    if (f) {
        if (cfg.tone >= 9 && !s_pinpoint && r->cls != CLS_OVL && !g_lo) {
            /* VCO: هموارسازی نصف‌به‌نصف + گام 25Hz => صدای پایدار بدون لرزش */
            s_vco_f = s_audio_freq ? (uint16_t)((s_vco_f + f + 1U) >> 1) : f;
            f = (uint16_t)(((s_vco_f + 12U) / 25U) * 25U);
        }
        if (r->cls == CLS_GOLD && (cfg.tone >= 11 || cfg.gold_mode == 1) && (frame_no & 1)) {
            f = (uint16_t)(f + (f >> 2));       /* دوصدایی مشخص طلا پس از فیلتر VCO تا محو نشود */
            if (f > 4000U) f = 4000U;
        }
        if (f != s_audio_freq || s_volume != s_audio_vol) audio_tone(f);
    } else {
        s_t8lev = 0;
        if (s_audio_freq) audio_stop();
    }
}

static void system_init(void) {
    MCUSR = 0;
    wdt_disable();
    PORTD = 0;
    PORTC = 0;
    PORTB = 0;
#if TX_POLARITY_INVERTED
    PORTB |= (1<<TX_PIN);
#endif
    DDRD |= (1<<LCD_E_PIN) | (1<<LCD_RS_PIN) | (1<<LCD_D4_PIN) | (1<<LCD_D5_PIN) |
            (1<<LCD_D6_PIN) | (1<<LCD_BACKLIGHT_PIN);
    LCD_D7_DDR |= (1<<LCD_D7_PIN);
#if BOARD_VARIANT == BOARD_FLEZJOO5
    DDRD |= (1<<LCD_CONTRAST_PIN);
#ifdef SCOPE_TEST
    DDRD |= (1<<7);
#endif
#else
    DDRB |= (1<<LCD_CONTRAST_PIN);
#endif
    DDRB |= (1<<TX_PIN) | (1<<AUDIO_PIN);
    DDRC  &= ~((1<<PC0) | (1<<PC1));
    PORTC &= ~((1<<PC0) | (1<<PC1));
    DIDR0 |= (1<<ADC0D) | (1<<ADC1D);
}

/* ---------------------------- Balance ------------------------------- */

static void balance_run(uint8_t soil) {
    char l[17];
    uint8_t p;
    audio_stop();
    lcd_msg_P(k_s_adly, NULL);
    p = auto_delay_run();
    if (!p) {
        s_coil_err = 1;
        lcd_msg_P(PSTR("Coil Error !"), PSTR("Press DOWN"));
        audio_beep(300, 600);
        return;
    }
    s_coil_err = 0;
    if (p == 2) {
        lcd_msg_P(PSTR("Signal unstable"), PSTR("Lift coil, retry"));
        audio_beep(600, 150);
        wdt_delay_ms(900);
    }
    line_clr(l);
    p = fmt_P(l, PSTR("Delay: "));
    p += fmt_u(l + p, s_auto_delay);
    fmt_P(l + p, PSTR("us"));
    lcd_line(0, l);
    lcd_line_P(1, k_s_bal);
    zero_run(ZERO_FRAMES, 0);
    if (soil) {
        acc_t a;
        lcd_msg_P(PSTR("Soil Calibrate"), PSTR("Pump coil..."));
        wdt_delay_ms(600);
        capture_run(&a);
        if (a.n >= CAP_MIN_HITS) {
            model_fit(&a, &cfg.soil);
            settings_save();
            line_clr(l);
            p = fmt_P(l, PSTR("Soil ID:"));
            p += fmt_u(l + p, (uint16_t)(cfg.soil.c_id / 10));
            lcd_line(0, l);
            lcd_line_P(1, PSTR("Saved"));
        } else {
            lcd_msg_P(PSTR("Low mineral soil"), PSTR("No soil signal"));
        }
        wdt_delay_ms(900);
        lcd_msg_P(k_s_bal, NULL);
        zero_run(ZERO_FRAMES, 0);
    }
    audio_beep(1500, 80);
    lcd_clear();
}

/* تنظیم اولیه کنتراست (مثل اورجینال): شمارنده کنتراست را عوض می‌کند؛
 * به محض خوانا شدن نوشته OK بزنید */
static void contrast_setup(void) {
    char l[17];
    keys_wait_release();
    for (;;) {
        for (uint8_t c = 0; c <= CONTRAST_MAX; c++) {
            lcd_set_contrast(c);
            lcd_line_P(0, PSTR("Press OK !"));
            line_clr(l);
            fmt_u(l, c);
            lcd_line(1, l);
            for (uint8_t t = 0; t < 15; t++) {
                if (keys_get(0) == KEY_OK) {
                    cfg.contrast = c;
                    keys_wait_release();
                    return;
                }
                wdt_delay_ms(20);
            }
        }
        wdt_delay_ms(1000);
    }
}

int main(void) {
    system_init();
    lcd_init();
    keys_init();
    adc_init();
    audio_init();
    wdt_enable(WDTO_2S);
    settings_load();
    lcd_set_contrast(cfg.contrast);
    lcd_set_backlight(cfg.backlight);
    sei();   /* PWM نرم‌افزاری کنتراست (برد 77x70)؛ وقفه نمونه‌برداری هنوز فعال نیست */
    s_pol = cfg.metal_sign;
    { uint8_t vv = eeprom_read_byte((const uint8_t *)(uintptr_t)EEPROM_VOL_ADDR); s_volume = (vv <= 10) ? vv : 10; }
    s_bat_mv = battery_read_direct();
#if POWER_LIMIT
    demo_init();              /* پیش از TX/صدا/هرگونه تعامل: قابل دور زدن نیست */
#endif

    audio_beep(1200, 60);
    if (s_settings_reset) {
        contrast_setup();
        settings_save();
    }
#ifdef SCOPE_TEST
    lcd_msg_P(PSTR("   SCOPE TEST"), PSTR("  PD7 = ADC"));
#else
    lcd_msg_P(PSTR(" FelezJoo " FW_VERSION_STR), PSTR("  PI / ATmega328"));
#endif
    wdt_delay_ms(400);

    tx_apply();
    sei();
    wdt_delay_ms(200);
#ifdef DIAG_BUILD
    /* HEX تست سخت‌افزار: مقدار خام ADC در 5/15/30/60us بعد از پالس + وضعیت کلیدها */
    {
        static const uint8_t dl[4] PROGMEM = { 5, 15, 30, 60 };
        uint16_t v[4];
        int32_t base = -1;
        char l[17];
        for (;;) {
            wdt_reset();
            uint8_t sat = 0;
            for (uint8_t i = 0; i < 4; i++) {
                frame_t g;
                s_isr_delay_us = pgm_read_byte(&dl[i]);
                frame_wait(&g);
                if (!frame_wait(&g) || g.n[0] == 0) { v[i] = 9999; continue; }
                if (g.sat) sat = 1;
                v[i] = (uint16_t)(((uint32_t)g.sum[0] + (g.n[0] >> 1)) / g.n[0]);
            }
            line_clr(l);
            for (uint8_t i = 0; i < 3; i++) {
                uint16_t x = v[i]; char *q = l + i * 5 + 3;
                do { *q-- = (char)('0' + x % 10); x /= 10; } while (x && q >= l + i * 5);
            }
            if (sat) l[15] = 'S';
            lcd_line(0, l);
            line_clr(l);
            { uint16_t x = v[3]; char *q = l + 3; do { *q-- = (char)('0' + x % 10); x /= 10; } while (x && q >= l); }
            l[5] = 'K'; l[6] = ':';
            l[7]  = (PINB & (1<<KEY_OK_PIN))    ? '-' : 'O';
            l[8]  = (PINC & (1<<KEY_LEFT_PIN))  ? '-' : 'L';
            l[9]  = (PINC & (1<<KEY_UP_PIN))    ? '-' : 'U';
            l[10] = (PINC & (1<<KEY_RIGHT_PIN)) ? '-' : 'R';
            l[11] = (PINC & (1<<KEY_DOWN_PIN))  ? '-' : 'D';
            { uint16_t b = (uint16_t)(s_bat_mv / 100U);
              l[12] = (char)('0' + (b / 100) % 10); l[13] = (char)('0' + (b / 10) % 10);
              l[14] = '.'; l[15] = (char)('0' + b % 10); }
            lcd_line(1, l);
            if (v[2] < 1024) {
                int32_t x16 = (int32_t)v[2] * 16;
                if (base < 0) base = x16;
                int32_t dd = abs32(x16 - base) / 16;
                base += (x16 - base) / 64;
                if (dd >= 3) audio_tone((uint16_t)(500 + ((dd > 100) ? 100 : dd) * 20));
                else audio_stop();
            }
        }
    }
#endif
    balance_run(0);

    frame_t f;
    dsp_t   d;
    det_t   r;
    uint16_t eb[ET_N];
    memset(&r, 0, sizeof(r));
    uint8_t  frame_no = 0, blink = 0;
    uint16_t disp_ms = 0, msg_ms = 0, bat_beep_ms = 0, starve = 0, dn_ms = 0;

    for (;;) {
        wdt_reset();

        if (s_coil_err) {
            key_t k = keys_get(0);
            if (k == KEY_DOWN) balance_run(0);
            else if (k == KEY_OK) { menu_run(); balance_run(0); }
            wdt_delay_ms(10);
            continue;
        }

        if (frame_get(&f)) {
            starve = 0;
#if POWER_LIMIT
            demo_add_ms(s_frame_ms);
#endif
            dsp_frame(&f, &d);
            detect_run(&d, &r);
            warn_update(&r);
            if (s_blk_n < 255) { s_blk_st += r.strength; s_blk_n++; }
            else { s_blk_st >>= 1; s_blk_n >>= 1; s_blk_st += r.strength; s_blk_n++; }
            if (et_get(eb)) et_search_block(eb, &d, &r);
            audio_update(&r, frame_no);
            frame_no++;
            battery_poll();
            if (dn_ms && dn_ms < 60000U) dn_ms += s_frame_ms;

            if (r.cls != s_cls_shown) { s_cls_shown = r.cls; disp_ms = 200; }   /* v16.16: تغییر نوع هدف فوراً دیده شود */
            uint8_t metal = (r.cls == CLS_IRON || r.cls == CLS_NONFE || r.cls == CLS_GOLD || r.cls == CLS_NS);
            if (metal && r.id10 >= 0 && r.strength >= r.thr + (r.thr >> 1)) {
                if (!s_disc_hold || r.strength > s_disc_pk) s_disc_pk = r.strength;
                disp_ms = 200;
                s_disc = r;
                s_disc_hold = DISC_HOLD_MS;
            } else if (s_disc_hold) {
                s_disc_hold = (s_disc_hold > s_frame_ms) ? (uint16_t)(s_disc_hold - s_frame_ms) : 0;
            }
            if (s_pinpoint && r.cls != CLS_OVL && r.strength > (int32_t)s_pp_peak) s_pp_peak = (uint32_t)r.strength;

            if (s_dirty) {
                s_idle_ms += s_frame_ms;
                if (s_idle_ms >= AUTOSAVE_IDLE_MS) settings_save();
            }

            disp_ms += s_frame_ms;
            if (msg_ms) msg_ms = (msg_ms > s_frame_ms) ? (uint16_t)(msg_ms - s_frame_ms) : 0;
            if (msg_ms == 0 && disp_ms >= 200) {
                disp_ms = 0;
                blink ^= 1;
                show_search(&r, blink);
            }
            if (BAT_LOW()) {
                bat_beep_ms += s_frame_ms;
                if (bat_beep_ms >= 30000U) {
                    bat_beep_ms = 0;
                    audio_beep(2000, 60); wdt_delay_ms(60); audio_beep(1500, 60);
                }
            }
        } else {
            _delay_us(100);
            if (++starve > (uint16_t)(s_frame_ms * 30U + 2000U)) {
                starve = 0;
                lcd_msg_P(PSTR("TX restart"), NULL);
                tx_apply();
                msg_ms = 500;
            }
        }

        key_t k = keys_get(0);
        if (k == KEY_OK) {
            audio_stop();
            if (menu_run()) balance_run(0);
            else {
                dsp_reset(); detect_reset();
            }
            memset(&r, 0, sizeof(r));
            s_disc_hold = 0;
            disp_ms = 200;
            msg_ms = 0;
        } else if (k == KEY_LEFT || k == KEY_RIGHT) {
            if (k == KEY_LEFT  && cfg.sens > SENS_MIN) cfg.sens--;
            if (k == KEY_RIGHT && cfg.sens < SENS_MAX) cfg.sens++;
            s_dirty = 1;
            s_idle_ms = 0;
            {   /* نمایش کوتاه حساسیت بدون تابع/رشتهٔ جدا (کم‌کردن فلش Full) */
                char l[17]; uint8_t p = fmt_P(l, PSTR("Sens "));
                p += fmt_u(l + p, cfg.sens);
                lcd_line_P(0, PSTR("Sensitivity"));
                l[p] = 0; lcd_line(1, l);
            }
            msg_ms = 1500;
        } else if (k == KEY_DOWN) {
            if (!dn_ms) dn_ms = 1;
        }
        /* DOWN کوتاه = بالانس، DOWN نگه‌داشته = پین‌پوینت تا رها شدن */
        if (dn_ms) {
            if (keys_raw() == KEY_DOWN) {
                if (!s_pinpoint && dn_ms >= PINPOINT_HOLD_MS) {
                    s_pinpoint = 1;
                    {   /* سقف میتر پین‌پوینت: 4 برابر هدف فعلی یا قله جارو، حداقل 4 برابر آستانه */
                        int32_t th = r.thr ? r.thr : threshold_now();
                        int32_t b = (s_disc_hold && s_disc_pk > 4 * th) ? s_disc_pk : 4 * (r.strength > th ? r.strength : th);
                        s_pp_peak = (uint32_t)((b < 8) ? 8 : b);
                    }
                    s_gt_frz = 0;
                    audio_beep(1500, 40);
                    disp_ms = 200;
                }
            } else {
                if (s_pinpoint) { s_pinpoint = 0; dsp_reset(); detect_reset(); }
                else balance_run(0);
                dn_ms = 0;
                s_disc_hold = 0;
                disp_ms = 200;
                msg_ms = 0;
            }
        }
    }
    return 0;
}
