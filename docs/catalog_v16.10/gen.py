import os
from pathlib import Path

BASE_DIR = Path(__file__).resolve().parent
DOCS_DIR = BASE_DIR.parent
IMG='img/'
CSS=(DOCS_DIR / 'catalog_v16.4' / 'FelezJoo_v16.4_Catalog_FA.html').read_text(encoding='utf-8')
CSS=CSS[:CSS.index('</style>')]+'''
.scr4{display:grid;grid-template-columns:1fr 1fr;gap:3mm 5mm}.scr4 div{font-size:9.6pt}.scr4 img{width:100%;border-radius:2mm}
.big{font-size:12pt}.kbd{display:inline-block;border:1px solid #889;border-bottom-width:3px;border-radius:2mm;padding:0 2mm;font-family:monospace;direction:ltr;background:#fff}
.steps li{margin-bottom:2mm}.warn{background:#fdecea;border:1px solid #e57373;border-radius:3mm;padding:3mm 4mm;margin-top:3mm;font-size:10pt}
td.m{direction:ltr;font-family:monospace;white-space:nowrap}
</style></head><body>'''
def L(s): return f'<span class="ltr">{s}</span>'
def img(n,w=None): return f'<img src="{IMG}{n}.png"'+(f' style="width:{w}"' if w else '')+'>'
pn=[0]
def page(body,cls=''):
    pn[0]+=1
    foot='' if cls else f'<div class="pn">{pn[0]}</div>'
    return f'<div class="page {cls}">{body}{foot}</div>'
LEG='''<table><tr><th>علامت روی میتر</th><th>معنی</th></tr><tr><td>ستاره توپر</td><td>طلا (GOLD) — فقط وقتی Gold Sense روی ON یا ALL است</td></tr><tr><td>مربع توپر</td><td>غیرآهنی (NONF) و هدف Not Sense</td></tr><tr><td>مربع توخالی</td><td>آهن (IRON)</td></tr><tr><td>نقطه‌چین</td><td>هدف سنس شده ولی هنوز تفکیک نشده (ID آماده نیست). صدا دارد، چون ممکن است طلای ریز باشد</td></tr><tr><td>دایره توخالی</td><td>حفره خالی (VOID)</td></tr><tr><td>دایره توپر</td><td>حفره همراه فلز (VD+M): حفره تا ۱٫۵ ثانیه بعد از یک فلز</td></tr><tr><td>خانه خالی</td><td>بدون سنس (بی‌علامت)</td></tr><tr><td>خانه کاملاً پر</td><td>Overload، کویل را بالاتر ببرید</td></tr></table>'''
TEST='همه تصاویر از شبیه‌ساز simavr با همین فریمور گرفته شده‌اند. این نسخه هنوز روی برد، کویل و خاک واقعی تست نشده است و عدد عمق تشخیص تضمین نمی‌شود.'
KEYS='''<svg viewBox="0 0 300 150" width="100mm" style="display:block;margin:2mm auto">
<rect x="5" y="5" width="290" height="140" rx="12" fill="#0f3b5a"/>
<rect x="20" y="18" width="260" height="38" rx="4" fill="#2a50a8"/><text x="150" y="43" fill="#e8eeff" font-size="15" text-anchor="middle" font-family="monospace">16x2 LCD</text>
<g font-size="13" text-anchor="middle" fill="#0f3b5a">
<rect x="128" y="64" width="44" height="22" rx="5" fill="#f5c542"/><text x="150" y="80">UP</text>
<rect x="78" y="90" width="44" height="22" rx="5" fill="#f5c542"/><text x="100" y="106">LEFT</text>
<rect x="128" y="90" width="44" height="22" rx="5" fill="#fff"/><text x="150" y="106">OK</text>
<rect x="178" y="90" width="44" height="22" rx="5" fill="#f5c542"/><text x="200" y="106">RIGHT</text>
<rect x="128" y="116" width="44" height="22" rx="5" fill="#f5c542"/><text x="150" y="132">DOWN</text></g></svg>'''

# ---------------- Promo catalog ----------------
p=[]
p.append(page(f'''<p class="brand">FelezJoo PI</p><p class="sub">فلزیاب پالسی فلزجو — طرح مهندس حمید</p>
<span class="ver">نسخه v16.10 Full · نمایشگر 16x2 · برد FLEZJOO5</span>
{img('gold','150mm').replace('<img','<img class="hero"')}
<div class="chips"><span class="chip">ضد ضربه BUMP GUARD</span><span class="chip">هشدار BAL! و NOIS</span><span class="chip">Multi Freq</span><span class="chip">Iron Gate 0..30</span><span class="chip">Gold Cal 5 نمونه</span><span class="chip">Pinpoint جذری</span><span class="chip">Depth Cal سه‌نقطه‌ای</span><span class="chip">صدای حفره</span></div>
<div class="foot">ATmega328P @ 20MHz · فیوزها F7 / D9 / FC · تست‌شده فقط در شبیه‌ساز</div>''','cover'))
cards=[('رفع بالا رفتن آستانه','در نسخه‌های قبل، لبه نزدیک شدن هدف و طلای ضعیف در «نویز» جمع می‌شد و آستانه را بالا می‌برد. حالا یادگیری نویز هنگام هر سیگنال متوقف می‌شود و آستانه ثابت می‌ماند.'),('علامت‌های جدید میتر','ستاره توپر طلا، مربع توپر غیرآهنی، مربع توخالی آهن، نقطه‌چین تفکیک‌نشده، دایره توخالی حفره خالی، دایره توپر حفره همراه فلز، خانه خالی بدون سنس.'),('ضد ضربه (BUMP GUARD)','وقتی کویل ناگهان به سنگ یا زمین می‌خورد، دستگاه این پرش را می‌شناسد و صدای کاذب نمی‌دهد. در شبیه‌ساز: v16.4 صدا داد، v16.10 بی‌صدا ماند.'),
('هشدار BAL!','اگر بالانس دستگاه با گرم شدن، افت باتری یا تغییر زمین از دست برود، به‌جای ولتاژ باتری BAL! چشمک می‌زند و دو بوق کوتاه می‌آید.'),
('هشدار NOIS','اگر نویز محیط (برق، موبایل، موتور) زیاد شود، NOIS چشمک می‌زند تا اپراتور حساسیت را کم یا جا را عوض کند.'),
('تشخیص مطمئن حفره','حفره فقط وقتی اعلام می‌شود که چند فریم پشت سر هم دیده شود. صدای بم و آرام مخصوص حفره دارد.'),
('Multi Freq (فقط Full)','پالس بلند برای هدف بزرگ و عمیق و پالس کوتاه برای طلای ریز، یک‌درمیان. از منو روشن یا خاموش می‌شود.'),
('Gold Cal با ۵ نمونه','تا ۵ نمونه طلای واقعی ضبط می‌شود. هدف مشابه با کلمه GOLD و صدای مخصوص طلا مشخص می‌شود.'),
('Iron Gate از 0 تا 30','حذف آهن قابل تنظیم. 0 یعنی همه فلزها صدا می‌دهند و 30 بیشترین حذف آهن است.'),
('Not Sense و NS List','تا ۳ هدف ناخواسته (مثل نوع خاصی آشغال) ضبط و حذف می‌شود. هر کدام جداگانه قابل حذف است.'),
('Pinpoint جذری','میتر ۱۰ خانه با پاسخ ریشه دوم. روی مرکز هدف پر می‌شود و با دور شدن سریع خالی می‌شود.'),
('Depth Cal سه‌نقطه‌ای','کالیبره عمق در 10، 30 و 60 سانتی‌متر. عمق تا 9.9m روی صفحه نمایش داده می‌شود.'),
('Auto و Auto Delay','دستگاه خاک را یاد می‌گیرد و تنظیمات را خودش انجام می‌دهد. تأخیر نمونه‌برداری خودکار برای هر کویل اندازه‌گیری می‌شود.'),
('کالیبره ایمن‌تر','حلقه‌های کالیبره دیگر گیر نمی‌کنند. اگر سیگنال ناپایدار باشد، تنظیم قبلی حفظ می‌شود.')]
p.append(page('<h2>امکانات کلیدی v16.10</h2><div class="grid">'+''.join(f'<div class="card"><b>{a}</b><br>{b}</div>' for a,b in cards)+'</div>'))
scr=[('gold','<b>طلا:</b> میتر با ستاره توپر. 1N-0F یعنی یک عبور غیرآهنی و صفر عبور آهنی.'),
('nonf','<b>غیرآهنی:</b> میتر با مربع توپر.'),
('iron','<b>آهن:</b> میتر با مربع توخالی. 0N-2F یعنی دو عبور آهنی.'),
('unk','<b>تفکیک‌نشده:</b> هدف سنس شده ولی ID هنوز آماده نیست؛ نقطه‌چین.'),
('void','<b>حفره خالی:</b> دایره توخالی و صدای بم.'),
('voidm','<b>حفره همراه فلز:</b> دایره توپر و VD+M.'),
('idle','<b>بدون سنس:</b> میتر خالی. خط بالا تنظیمات، پایین عدد سیگنال و باتری.'),
('pp','<b>Pinpoint:</b> میتر ۱۰ خانه جذری؛ علامت هر خانه همان نوع هدف است.'),
('ovl','<b>Overload:</b> خانه‌های کاملاً پر؛ کویل را بالاتر ببرید.')]
p.append(page('<h2>صفحه نمایش 16x2</h2><div class="scr4">'+''.join(f'<div>{img(a)}<br>{b}</div>' for a,b in scr)+f'</div><div class="note">{TEST} تصاویر تفکیک‌نشده، حفره خالی، حفره همراه فلز و بدون سنس مستقیم از شبیه‌ساز است. تصاویر طلا، غیرآهنی، آهن، Overload و Pinpoint با همان علامت‌های CGRAM فریمور کشیده شده‌اند (شبیه‌ساز هدف آهنی ندارد).</div>'))
cmp=[('آستانه بعد از اولین سنس','بالا می‌رفت و صفر نمی‌شد','ثابت می‌ماند (یادگیری نویز با تأخیر و توقف)'),('سیگنال ضعیف (شبیه‌ساز، tau=10)','۲۵۰: ۱ از ۳ عبور','۵۰: ۳ از ۳ عبور'),('هدف ثابت روی کویل','میتر پر می‌ماند','بعد از ۳ ثانیه صفر می‌شود'),('حدس قطبیت قبل از کالیبره','ممکن بود غلط باشد و فلز را «هیچ» کند','حذف شد؛ هر دو قطبیت فلز است'),('صدا در ولوم ۱ تا ۹','قطع در چند فرکانس (سرریز)','رفع شد'),('علامت میتر','۷ نوع','۸ نوع با حفره همراه فلز و نقطه‌چین'),('حساسیت پیش‌فرض','10','13'),('Auto Cal خاک','وابسته به Sens','مستقل از Sens')]
p.append(page('<h2>v16.10 در برابر v16.9</h2><table><tr><th>مورد</th><th>v16.9</th><th>v16.10</th></tr>'+''.join(f'<tr><td>{a}</td><td>{b}</td><td><b>{c}</b></td></tr>' for a,b,c in cmp)+'''</table>
<h2 style="margin-top:8mm">مشخصات فنی</h2><table>
<tr><td>میکروکنترلر</td><td>ATmega328P با کریستال 20MHz</td></tr><tr><td>برد</td><td>FLEZJOO5 (IRF840، LF357)</td></tr>
<tr><td>نمایشگر</td><td>LCD کاراکتری 16x2 با نور پس‌زمینه و کنتراست نرم‌افزاری</td></tr><tr><td>تغذیه</td><td>باتری حدود 18.5 ولت، هشدار زیر 15 ولت</td></tr>
<tr><td>فرکانس پالس</td><td>35 تا 999 پالس در ثانیه (پیش‌فرض 200)</td></tr><tr><td>پهنای پالس</td><td>100 تا 500 میکروثانیه (پیش‌فرض 150)</td></tr>
<tr><td>تأخیر نمونه‌برداری</td><td>Auto یا دستی تا 250 میکروثانیه</td></tr><tr><td>منو</td><td>۲۳ گزینه، ذخیره خودکار</td></tr>
<tr><td>فیوزها</td><td class="m">L=F7 H=D9 E=FC</td></tr><tr><td>فایل</td><td class="m">FelezJoo_v16.10_FLEZJOO5_16x2_Full.hex</td></tr></table>'''+f'<div class="note">{TEST}</div>'))
(BASE_DIR / 'FelezJoo_v16.10_Catalog_FA.html').write_text(CSS+''.join(p)+'</body></html>', encoding='utf-8')

# ---------------- Operator guide ----------------
pn[0]=0; g=[]
g.append(page(f'''<p class="brand">FelezJoo PI</p><p class="sub">راهنمای اپراتوری و منو</p><span class="ver">نسخه v16.10 Full · نمایشگر 16x2 · برد FLEZJOO5</span>
{img('menu0','150mm').replace('<img','<img class="hero"')}
<div class="chips"><span class="chip">کلیدها و روشن کردن</span><span class="chip">صفحه جستجو</span><span class="chip">بالانس و Pinpoint</span><span class="chip">۲۳ گزینه منو</span><span class="chip">کالیبره‌ها</span><span class="chip">پیام‌ها و رفع اشکال</span></div>
<div class="foot">فلزیاب پالسی فلزجو — طرح مهندس حمید</div>''','cover'))
g.append(page(f'''<h2>۱. کلیدها و روشن کردن</h2>{KEYS}
<table><tr><th>کلید</th><th>در صفحه جستجو</th><th>در منو</th></tr>
<tr><td class="m">OK</td><td>ورود به منو</td><td>خروج از منو (تغییرات ذخیره می‌شود)</td></tr>
<tr><td class="m">DOWN</td><td>کوتاه: بالانس · نگه‌داشتن: Pinpoint</td><td>گزینه بعدی</td></tr>
<tr><td class="m">UP</td><td>صفحه Fe تا GOLD و صفحه عیب‌یابی</td><td>گزینه قبلی</td></tr>
<tr><td class="m">LEFT / RIGHT</td><td>کم و زیاد کردن حساسیت (1 تا 20)</td><td>تغییر مقدار یا اجرای گزینه</td></tr></table>
<h3>روشن کردن</h3><div class="scr">{img('fpi')}<ol class="steps">
<li>کویل را وصل کنید و باتری حدود 18.5 ولت را بزنید.</li>
<li>در اولین روشن شدن پیام {L('Press OK !')} می‌آید. وقتی نوشته‌ها خوانا شد OK بزنید (تنظیم کنتراست).</li>
<li>بعد {L('Hi Kambiz')} و {L('FPI / Design: Hamid')} نمایش داده می‌شود.</li>
<li>کویل را در هوا، حدود ۳۰ سانتی‌متر بالای زمین و دور از فلز نگه دارید تا Auto Delay و بالانس انجام شود.</li></ol></div>
<div class="note">اگر {L('Coil Error !')} آمد، اتصال کویل و کابل را بررسی کنید و DOWN کوتاه بزنید تا دوباره بالانس شود.</div>'''))
g.append(page(f'''<h2>۲. صفحه جستجو</h2>
<div class="scr">{img('idle')}<div><b>خط بالا:</b> {L('S13')} حساسیت · {L('DA')} تأخیر Auto ({L('D')} و عدد = دستی) · {L('F200')} فرکانس · {L('P150')} پهنای پالس.<br><b>خط پایین:</b> میتر ۶ خانه، عدد سیگنال، ولتاژ باتری. اگر تأخیر دستی باشد خط بالا مثل {L('S10 D15 F200P150')} نوشته می‌شود.</div></div>
<div class="scr">{img('goldv')}<div><b>روی هدف:</b> {L('ID:61')} شماره هدف، {L('GOLD')} نوع (GOLD طلا، IRON آهن، NONF غیرآهنی، VOID حفره)، عمق ({L('?')} یعنی Depth Cal انجام نشده). {L('1N-0F')} تعداد عبورهای غیرآهنی (N) و آهنی (F).</div></div>
<h3>علامت‌های میتر</h3><div class="scr">{img('legend')}{LEG}</div>
<div class="scr">{img('void')}<div><b>حفره:</b> دایره توخالی (حفره خالی) یا دایره توپر با VD+M (حفره همراه فلز) و صدای بم. فقط بعد از Gold Cal یا Not Sense (وقتی قطبیت فلز معلوم شده) و چند فریم پشت سر هم اعلام می‌شود.</div></div>
<div class="scr">{img('nois')}<div><b>NOIS:</b> نویز زیاد. از سیم برق، موبایل و ماشین دور شوید، حساسیت را کم کنید یا فرکانس را کمی عوض کنید.</div></div>
<div class="scr">{img('bal')}<div><b>BAL!:</b> بالانس از دست رفته (با دو بوق کوتاه). کویل را بالا ببرید و DOWN کوتاه بزنید.</div></div>
<h3>روش جستجو</h3><ul><li>کویل را موازی و نزدیک زمین با سرعت یکنواخت چپ و راست ببرید.</li><li>چند عبور با نتیجه یکسان یعنی تشخیص مطمئن‌تر. اگر {L('OVERLOAD')} آمد، کویل را بالاتر ببرید.</li><li>ضربه کویل به سنگ صدای کاذب نمی‌دهد (BUMP GUARD)، ولی کویل را به زمین نکوبید.</li></ul>'''))
g.append(page(f'''<h2>۳. بالانس، Pinpoint و صفحه‌های کمکی</h2>
<h3>بالانس</h3><p>کویل را در هوا دور از فلز نگه دارید و DOWN را کوتاه بزنید. پیام {L('Balance...')} می‌آید. هر وقت BAL! آمد، یا دما و زمین عوض شد، دوباره بالانس کنید.</p>
<h3>Pinpoint (مکان‌یابی دقیق)</h3><div class="scr">{img('pp')}<ol class="steps"><li>کویل را کنار هدف نگه دارید و DOWN را نگه دارید تا بوق Pinpoint بیاید.</li><li>کویل را آرام ضربدری روی هدف ببرید. جایی که میتر بیشترین خانه را دارد مرکز هدف است.</li><li>{L(':)')} یعنی طلا یا غیرآهنی و {L(':(')} یعنی آهن. علامت میتر همان جدول بخش ۲ است؛ نقطه‌چین یعنی نوع هدف هنوز معلوم نیست.</li><li>DOWN را رها کنید تا به جستجو برگردید. صدای Pinpoint در حالت Silent هم هست.</li></ol></div>
<h3>حساسیت</h3><div class="scr">{img('sens')}<div>در صفحه جستجو با LEFT و RIGHT از 1 تا 20. حساسیت زیاد در خاک معدنی یا جای پرنویز صدای کاذب می‌دهد.</div></div>
<h3>کلید UP</h3><div class="scr">{img('up')}<div>بار اول: نوار {L('Fe----GOLD')} که جای ID هدف را بین آهن و طلا نشان می‌دهد.<br>بار دوم: صفحه عیب‌یابی با عدد خام نمونه‌ها (برای تعمیرکار). بار سوم: برگشت به صفحه عادی.</div></div>'''))
menu=[('1','Auto','ON / OFF','ON','RIGHT: کویل را ۵ ثانیه روی زمین بالا و پایین ببرید ({L("Pump coil 5s")}). نوع خاک شناخته می‌شود و فرکانس، پهنا، تأخیر، Ground، Speed و Soil Type خودکار تنظیم می‌شوند. LEFT: Auto خاموش. حرف A کنار مقدارها یعنی Auto آن را تنظیم کرده است.'),
('2','Frequency','35..999','200','تعداد پالس در ثانیه. کمتر = عمق بیشتر برای هدف بزرگ؛ بیشتر = جستجوی سریع‌تر. نگه‌داشتن کلید ۱۰تا۱۰تا.'),
('3','Pulse Width','100..500µs','150','پهنای پالس با گام 5. بلندتر = انرژی بیشتر برای هدف بزرگ و عمیق؛ کوتاه‌تر = بهتر برای طلای ریز. حداکثر با فرکانس محدود می‌شود.'),
('4','Delay','Auto / 1..250µs','Auto','تأخیر نمونه‌برداری بعد از پالس. Auto برای هر کویل اندازه‌گیری می‌شود ({L("Auto20")}). با LEFT تا 0، دوباره اندازه‌گیری می‌شود (کویل در هوا). عدد کمتر = حساسیت بیشتر به طلای ریز.'),
('5','Ground','OFF, 1..10','5','حذف اثر خاک. در خاک معدنی بیشتر کنید.'),
('6','Speed','1..10','6','سرعت ردیابی. عدد بیشتر برای حرکت سریع‌تر کویل.'),
('7','Soil Type','Wet / Norm / Rock','Norm','نوع خاک: خیس، معمولی، سنگلاخ. با انتخاب، تنظیمات مناسب آن خاک بار می‌شود.'),
('8','Hot Soil','ON / OFF','OFF','حذف سنگ و خاک داغ (قرمز، پخته). تأخیر کمی بیشتر می‌شود.'),
('9','Multi Freq','ON / OFF','OFF','پالس بلند و کوتاه یک‌درمیان. بعد از خروج از منو بالانس خودکار انجام می‌شود (کویل در هوا). اگر {L("Multi Freq fail")} آمد، با یک پالس کار می‌کند.'),
('10','Integ.W','10..200µs','44','پنجره جمع سیگنال. بزرگ‌تر = سیگنال پایدارتر و عمیق‌تر؛ کوچک‌تر = بهتر برای هدف ریز.'),
('11','Iron Gate','0..30','20','حذف آهن. 0 = همه فلزها صدا می‌دهند. عدد بیشتر = آهن بیشتری بی‌صدا می‌شود.'),
('12','Audio Mode','Normal / Gold SP / Silent','Gold SP','Normal: همه یک صدا. Gold SP: طلا صدای زیرتر و مخصوص دارد. Silent: جستجو بی‌صدا (فقط Pinpoint صدا دارد).')]
menu2=[('13','Gold Sense','OFF / ON / ALL','OFF','OFF: بدون تشخیص طلا. ON: فقط طلا و آهن (اگر Iron Gate خاموش باشد) صدا می‌دهند؛ غیرآهنی بی‌صدا. ALL: همه صدا می‌دهند و طلا با GOLD مشخص می‌شود. بدون Gold Cal، بازه پیش‌فرض ID طلا استفاده می‌شود.'),
('14','Gold Cal','0/5..5/5','0/5','RIGHT: ضبط نمونه طلا (بخش ۵). LEFT: پاک کردن آخرین نمونه.'),
('15','Not Sense','0/3..3/3','0/3','RIGHT: ضبط یک هدف ناخواسته تا بی‌صدا شود. حداکثر ۳ هدف.'),
('16','NS List','تعداد','0','RIGHT: دیدن هدف‌های ضبط‌شده با ID. UP/DOWN جابه‌جایی، OK حذف، LEFT برگشت.'),
('17','Clear NS','اجرا','—','RIGHT و تأیید با OK: پاک کردن همه Not Senseها.'),
('18','Tone','1..12','5','زیر و بمی صدا. با هر تغییر بوق نمونه پخش می‌شود.'),
('19','Volume','OFF, 1..10','10','بلندی صدا.'),
('20','Depth Cal','اجرا','—','کالیبره عمق سه‌نقطه‌ای (بخش ۵). * یعنی انجام شده است.'),
('21','BackLight','OFF, 1..10','7','نور صفحه. کمتر = مصرف باتری کمتر.'),
('22','Contrast','0..50','0','وضوح نوشته‌ها.'),
('23','Factory Rst','اجرا','—','RIGHT و تأیید: برگشت تنظیمات به کارخانه. کالیبره‌ها جداگانه پاک می‌شوند.')]
def mt(rows): return '<table><tr><th>#</th><th>گزینه</th><th>مقدار</th><th>پیش‌فرض</th><th>کاربرد</th></tr>'+''.join(f'<tr><td>{a}</td><td class="m">{b}</td><td class="m">{c}</td><td class="m">{d}</td><td>{e}</td></tr>' for a,b,c,d,e in rows)+'</table>'
g.append(page(f'''<h2>۴. منو (۱ از ۲)</h2><div class="scr">{img('menu0')}<div>OK در صفحه جستجو = ورود. UP و DOWN = حرکت (علامت لوزی کنار گزینه انتخاب‌شده). LEFT و RIGHT = تغییر یا اجرا. OK = خروج. هر تغییر خودکار ذخیره می‌شود. بعد از تغییر Frequency، Pulse Width، Delay، Integ.W، Hot Soil یا Multi Freq، هنگام خروج بالانس خودکار انجام می‌شود.</div></div>{mt(menu)}'''))
g.append(page(f'<h2>۴. منو (۲ از ۲)</h2>{mt(menu2)}<div class="scr4" style="margin-top:4mm">{img("menu4")}{img("menu5")}{img("menu6")}{img("menu9")}</div>'))
g.append(page(f'''<h2>۵. کالیبره‌ها</h2>
<h3>Auto (یادگیری خاک)</h3><ol class="steps"><li>در منو روی Auto بروید و RIGHT بزنید. پیام {L('Lift coil 30cm')} می‌آید؛ DOWN بزنید.</li><li>پیام {L('Pump coil 5s')}: کویل را ۵ ثانیه روی زمین تمیز بالا و پایین ببرید.</li><li>نتیجه مثل {L('Soil: Medium')} نمایش داده می‌شود و تنظیمات اعمال می‌شود. بعد دستگاه بالانس می‌کند.</li></ol>
<h3>Gold Cal (ضبط نمونه طلا)</h3><ol class="steps"><li>RIGHT روی Gold Cal. {L('Lift coil/target')}: کویل و هدف را دور کنید، OK.</li><li>{L('Sweep target')}: OK بزنید و نمونه طلا را چند بار از زیر کویل رد کنید.</li><li>{L('Saved ID:58 F..')} و {L('Gold 1/5')} یعنی ذخیره شد. {L('Weak signal!')} یعنی هدف را نزدیک‌تر بیاورید؛ {L('Overload! raise')} یعنی دورتر؛ {L('No valid ID!')} یعنی دوباره با عبور یکنواخت‌تر.</li><li>{L('Remove target')}: هدف را بردارید و OK.</li></ol>
<h3>Not Sense (حذف هدف ناخواسته)</h3><p>مثل Gold Cal، ولی با هدفی که نمی‌خواهید صدا بدهد. اگر {L('NS list full')} آمد، از NS List یکی را حذف کنید یا Clear NS بزنید.</p>
<h3>Depth Cal (کالیبره عمق)</h3><ol class="steps"><li>RIGHT روی Depth Cal. {L('Depth Cal: lift')}: کویل در هوا، OK.</li><li>{L('Target @10cm')}: هدف را در ۱۰ سانتی‌متر زیر کویل چند بار رد کنید. بعد از بوق، همین کار در ۳۰ و ۶۰ سانتی‌متر.</li><li>{L('Depth saved')} و {L('10-60cm r=25cm')} (r شعاع موثر کویل).</li></ol>
<div class="note">عمق نمایش‌داده برای همان اندازه هدف کالیبره‌شده درست‌تر است. هدف بزرگ‌تر کم‌عمق‌تر و هدف کوچک‌تر عمیق‌تر نشان داده می‌شود.</div>'''))
msgs=[('Coil Error !','کویل وصل نیست یا سیگنال ندارد','اتصال کویل، کابل و فیوز را بررسی کنید'),('Signal unstable','نویز یا حرکت هنگام Auto Delay','کویل را ثابت و دور از فلز نگه دارید، دوباره بالانس'),('Lift coil, retry','فلز یا زمین نزدیک کویل','کویل را بالاتر ببرید'),('Low Battery','ولتاژ زیر 15 ولت؛ صدای جستجو قطع می‌شود','باتری را شارژ یا عوض کنید'),('Multi Freq fail','کالیبره پالس کوتاه ناموفق','کویل در هوا، دوباره از منو روشن کنید'),('No soil signal','در Auto خاک دیده نشد','کویل را نزدیک‌تر به زمین پمپ کنید'),('Low mineral soil','خاک کم‌معدن است','تنظیم معمولی کافی است'),('NS list full','۳ هدف ضبط شده','از NS List حذف کنید'),('BAL!','بالانس از دست رفته','DOWN کوتاه با کویل در هوا'),('NOIS','نویز محیط زیاد','دور شدن از منبع نویز، حساسیت کمتر')]
g.append(page('<h2>۶. پیام‌ها و رفع اشکال</h2><table><tr><th>پیام</th><th>معنی</th><th>کار لازم</th></tr>'+''.join(f'<tr><td class="m">{a}</td><td>{b}</td><td>{c}</td></tr>' for a,b,c in msgs)+f'''</table>
<h3>نکات</h3><ul><li>بعد از ریختن HEX v16.10، همه تنظیمات و کالیبره‌ها یک بار به پیش‌فرض برمی‌گردند (EEPROM نسخه 30). Gold Cal، Not Sense و Depth Cal را دوباره انجام دهید.</li><li>فیوزها: {L('L=F7 H=D9 E=FC')}، پروگرام با ISP بدون بوت‌لودر.</li><li>Factory Rst فقط تنظیمات را برمی‌گرداند؛ Gold Cal و Not Sense را جداگانه پاک کنید.</li></ul>
<div class="warn">{TEST}</div>'''))
(BASE_DIR / 'FelezJoo_v16.10_Operator_Guide_FA.html').write_text(CSS+''.join(g)+'</body></html>', encoding='utf-8')
