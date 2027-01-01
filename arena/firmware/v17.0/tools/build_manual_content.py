"""build_manual_content.py — the actual Persian content of the v17 build
manual.  Kept separate from the PDF writer so the text can be edited
without touching layout code.

Every page is laid out top-down in points on an A5 page (419.53 x 595.28).
RTL text is always right-aligned at the page margin; numbers and pin names
are drawn as LTR latin runs so they read correctly inside Persian text.
"""

M = 34.0                      # page margin
W = 419.53
H = 595.28
CONTENT_W = W - 2 * M

INK = (0.07, 0.09, 0.11)
DIM = (0.38, 0.43, 0.47)
CYAN = (0.180, 0.902, 0.902)
GREEN = (0.243, 0.878, 0.537)
YELLOW = (1.0, 0.811, 0.302)
ORANGE = (1.0, 0.604, 0.235)
RED = (1.0, 0.365, 0.365)
PANEL = (0.043, 0.086, 0.122)
LINE = (0.086, 0.196, 0.247)
WHITE = (1, 1, 1)


class Page:
    def __init__(self, pdf, fa, number, title=None, kicker=None):
        self.p = pdf
        self.fa = fa
        self.number = number
        pdf.new_page()
        # page frame
        pdf.rect(M - 12, M - 12, W - 2 * (M - 12), H - 2 * (M - 12),
                 stroke=LINE, width=0.7, r=10)
        if kicker:
            self.p.text(W - M, H - M - 2, fa(kicker), 6.5, "F2", DIM)
        if title:
            self.p.text(W - M, H - M - 20, fa(title), 15, "F2", INK)
            self.p.rect(W - M - 46, H - M - 30, 46, 2.2, fill=CYAN, r=1)
        self.y = H - M - (48 if title else 16)

    def gap(self, v=8):
        self.y -= v

    def h2(self, text, color=INK, size=10.5):
        self.gap(6)
        self.p.text(W - M, self.y - size, self.fa(text), size, "F2", color)
        self.y -= size + 6

    def para(self, text, size=8.6, lead=13.2, color=INK, indent=0):
        # naive wrap: reshape per line so ligatures stay correct
        words = text.split()
        line, lines = "", []
        max_w = CONTENT_W - indent
        for wd in words:
            cand = (line + " " + wd).strip()
            if self._w(cand, size) <= max_w:
                line = cand
            else:
                if line:
                    lines.append(line)
                line = wd
        if line:
            lines.append(line)
        for ln in lines:
            self.p.text(W - M - indent, self.y - size, self.fa(ln), size, "F1", color)
            self.y -= lead
        self.y -= 1.5

    def _w(self, s, size):
        f = self.p.fonts["F1"]
        return sum(f.advance(c) for c in self.fa(s)) * size

    def bullet(self, text, size=8.4, lead=12.6):
        self.p.circle(W - M - 2.5, self.y - size + 2.4, 1.5, fill=CYAN)
        words = text.split()
        line, lines = "", []
        max_w = CONTENT_W - 12
        for wd in words:
            cand = (line + " " + wd).strip()
            if self._w(cand, size) <= max_w:
                line = cand
            else:
                if line:
                    lines.append(line)
                line = wd
        if line:
            lines.append(line)
        for i, ln in enumerate(lines):
            self.p.text(W - M - 12, self.y - size, self.fa(ln), size, "F1", INK)
            self.y -= lead
        self.y -= 1.0

    def code(self, text, size=7.6):
        lines = text.split("\n")
        hh = len(lines) * (size + 3.2) + 8
        self.p.rect(M, self.y - hh, CONTENT_W, hh, fill=(0.94, 0.96, 0.97), stroke=LINE, r=4)
        yy = self.y - size - 4
        for ln in lines:
            self.p.latin(M + 6, yy, ln, size, "F1", (0.12, 0.20, 0.26))
            yy -= size + 3.2
        self.y -= hh + 6

    def table(self, cols, rows, size=7.6, row_h=15.0, head_fill=CYAN):
        """cols: list of (header, width).  RTL table: first column at right."""
        total = sum(c[1] for c in cols)
        scale = CONTENT_W / total
        x = W - M
        self.p.rect(M, self.y - row_h, CONTENT_W, row_h, fill=head_fill, r=3)
        for name, cw in cols:
            cw *= scale
            self.p.text(x - cw / 2, self.y - row_h + 4.6, self.fa(name), size, "F2",
                        (0.02, 0.15, 0.17), align="center")
            x -= cw
        self.y -= row_h
        for i, row in enumerate(rows):
            if i % 2 == 1:
                self.p.rect(M, self.y - row_h, CONTENT_W, row_h, fill=(0.965, 0.975, 0.98))
            x = W - M
            for (name, cw), cell in zip(cols, row):
                cw *= scale
                txt = cell
                is_latin = all(ord(ch) < 128 for ch in txt)
                if is_latin:
                    tw = self._latin_w(txt, size)
                    self.p.latin(x - cw / 2 - tw / 2, self.y - row_h + 4.6,
                                 txt, size, "F1", (0.10, 0.16, 0.20))
                else:
                    self.p.text(x - cw / 2, self.y - row_h + 4.6, self.fa(txt), size,
                                "F1", (0.10, 0.16, 0.20), align="center")
                x -= cw
            self.p.line(M, self.y - row_h, W - M, self.y - row_h, LINE, 0.35)
            self.y -= row_h
        self.y -= 8

    def _latin_w(self, s, size):
        f = self.p.fonts["F1"]
        return sum(f.advance(c) for c in s) * size

    def steps(self, items, size=8.2, lead=12.8, badge=14.0):
        """Numbered steps with a cyan badge on the left and wrapped RTL text."""
        for i, text in enumerate(items, 1):
            words = text.split()
            line, lines = "", []
            max_w = CONTENT_W - badge
            for wd in words:
                cand = (line + " " + wd).strip()
                if self._w(cand, size) <= max_w:
                    line = cand
                else:
                    if line:
                        lines.append(line)
                    line = wd
            if line:
                lines.append(line)
            cy = self.y - lead / 2 - 0.6
            self.p.circle(M + 4.2, cy, 5.2, fill=CYAN)
            self.p.text(M + 4.2, cy - 2.4, str(i), 6.3, "F2", (0.01, 0.10, 0.12), align="center")
            yy = self.y - size
            for ln in lines:
                self.p.text(W - M, yy, self.fa(ln), size, "F1", INK)
                yy -= lead
            self.y = yy - 2.5

    def note(self, text, color=ORANGE):
        words = text.split()
        size, lead = 8.2, 12.4
        line, lines = "", []
        max_w = CONTENT_W - 16
        for wd in words:
            cand = (line + " " + wd).strip()
            if self._w(cand, size) <= max_w:
                line = cand
            else:
                if line:
                    lines.append(line)
                line = wd
        if line:
            lines.append(line)
        hh = len(lines) * lead + 8
        self.p.rect(M, self.y - hh, CONTENT_W, hh, fill=(1.0, 0.96, 0.90), r=4)
        self.p.rect(M, self.y - hh, 2.6, hh, fill=color)
        yy = self.y - size - 3
        for ln in lines:
            self.p.text(W - M - 8, yy, self.fa(ln), size, "F1", (0.32, 0.20, 0.04))
            yy -= lead
        self.y -= hh + 8


# ---------------------------------------------------------------------------
def cover(pdf, fa):
    pdf.new_page()
    pdf.rect(0, 0, W, H, fill=(0.02, 0.04, 0.06))
    pdf.rect(0, H - 6, W, 6, fill=CYAN)
    # brand tile
    pdf.rect(M, H - 96, 40, 40, fill=CYAN, r=10)
    pdf.latin(M + 8, H - 78, "FJ", 16, "F2", (0.02, 0.05, 0.07))
    pdf.text(W - M, H - 82, fa("فلزجو"), 26, "F2", WHITE)
    pdf.text(W - M, H - 104, fa("نسخه ۱۷ — پالس القایی دو پردازنده‌ای"), 11, "F1", CYAN)
    pdf.line(M, H - 128, W - M, H - 128, LINE, 0.8)

    pdf.text(W - M, H - 170, fa("کتابچهٔ ساخت"), 22, "F2", WHITE)
    pdf.text(W - M, H - 192, fa("و راهنمای جانمایی قطعات"), 14, "F1", CYAN)

    pdf.text(W - M, H - 230, fa("STM32F411 BlackPill  +  ESP32-C6 LCD 1.47 اینچ"), 9, "F1", (0.75, 0.82, 0.86))
    pdf.text(W - M, H - 246, fa("برد ۱۰۰ × ۷۰ میلی‌متر — دو لایه — تمام سوراخ‌دار (THT)"), 9, "F1", (0.75, 0.82, 0.86))

    # dashboard preview strip
    y = H - 300
    pdf.rect(M, y - 70, CONTENT_W, 70, fill=(0.03, 0.07, 0.10), stroke=LINE, r=6)
    pdf.text(W - M - 10, y - 16, fa("صفحهٔ اول دستگاه: گیج نیم‌دایره، طبقه‌بندی هدف، عمق و اطمینان"), 8, "F1", CYAN)
    pdf.text(W - M - 10, y - 32, fa("همین چیدمان در مرورگر گوشی هم اجرا می‌شود (کاکپیت وب)"), 7.6, "F1", (0.62, 0.72, 0.78))
    pdf.text(W - M - 10, y - 48, fa("متن دستگاه انگلیسی است؛ کتابچه و اپ فارسی"), 7.6, "F1", (0.62, 0.72, 0.78))

    pdf.text(W - M, M + 44, fa("این سند یک طرح مرجع است؛ دستگاه تأییدیهٔ رسمی ندارد."), 7, "F1", (0.55, 0.62, 0.66))
    pdf.text(W - M, M + 32, fa("قبل از حفاری، قوانین محلی را رعایت کنید."), 7, "F1", (0.55, 0.62, 0.66))


def toc(pdf, fa):
    p = Page(pdf, fa, 2, "فهرست", "CONTENTS")
    items = [
        ("۱", "معرفی و نگاه کلی به معماری v17"),
        ("۲", "فهرست قطعات و قطعات جدید این نسخه"),
        ("۳", "نقشهٔ جانمایی و چیدمان برد"),
        ("۴", "دستور عمل ساخت مرحله‌به‌مرحله"),
        ("۵", "سیم‌کشی و اتصال ماژول‌ها"),
        ("۶", "راه‌اندازی نرم‌افزار و آزمون اولیه"),
        ("۷", "عیب‌یابی و نکات ایمنی"),
        ("۸", "ارتقای آینده: قطعاتی که دقت را بیشتر می‌کنند"),
        ("۹", "واقع‌بینی: چه چیزی را نمی‌توان انتظار داشت"),
    ]
    for num, title in items:
        p.p.text(W - M, p.y - 9, fa(title), 9, "F1", INK)
        p.p.text(M, p.y - 9, num, 9, "F2", CYAN)
        p.p.line(M, p.y - 14, W - M, p.y - 14, LINE, 0.3, dash=[1.2, 2.4])
        p.y -= 22
    p.gap(10)
    p.note("هدف این کتابچه این است که یک نفر با وسایل کارگاهی ساده بتواند برد را بسازد، "
           "آزمون کند و بداند هر قطعه دقیقاً چه کاری انجام می‌دهد.")


def architecture(pdf, fa):
    p = Page(pdf, fa, 3, "۱ — معماری v17", "ARCHITECTURE")
    p.para("در نسخهٔ ۱۷ دو میکروکنترلر داریم. پردازندهٔ STM32F411 تمام کارهای زمان‌بندی دقیق "
           "پالس، نمونه‌برداری ADC با نرخ یک مگاهرتز، فیلترها و طبقه‌بندی را انجام می‌دهد. "
           "پردازندهٔ ESP32-C6 وظیفهٔ نمایشگر رنگی، وای‌فای و وب‌اپ گوشی را دارد. "
           "این جداسازی باعث می‌شود نویز وای‌فای هرگز وارد مسیر آنالوگ نشود.")

    p.table([("قطعه", 40), ("وظیفه", 90), ("نکته", 70)],
            [("STM32F411", "پالس، ADC، فیلتر، عمق", "۱۰۰ مگاهرتز + FPU"),
             ("ESP32-C6", "نمایش، وای‌فای، وب‌اپ", "WiFi 6 + BLE5"),
             ("TC4420", "درایور گیت ماسفت", "لبهٔ سریع، محافظ MCU"),
             ("IRF840", "کلید کویل", "نیاز به هیت‌سینک"),
             ("MCP6002", "تقویت سیگنال", "rail-to-rail ۳.۳ ولت"),
             ("ST7789", "صفحهٔ ۱۷۲×۳۲۰", "SPI، روشنایی PWM")])

    p.h2("چرا دو پردازنده؟")
    p.bullet("وای‌فای در لحظهٔ ارسال بسته، جریان پالسی می‌کشد؛ در معماری تک‌پردازنده‌ای این نویز روی ADC می‌افتد.")
    p.bullet("پردازندهٔ STM32 می‌تواند بدون وقفه پالس‌ها را با دقت میکروثانیه تولید کند.")
    p.bullet("صفحهٔ رنگی و وب‌اپ به حافظهٔ زیادی نیاز دارند که در AVR قدیمی وجود نداشت.")
    p.bullet("اگر ESP32 قطع شود، فلزیاب همچنان کار می‌کند و فقط نمایش/اپ قطع می‌شود.")
    p.note("لینک بین دو برد UART با سرعت ۹۲۱۶۰۰ است و فریم‌ها SLIP + CRC16 دارند؛ "
           "یعنی اگر یک بایت خراب شود، فریم دور ریخته می‌شود و دادهٔ غلط نمایش داده نمی‌شود.")


def bom(pdf, fa):
    p = Page(pdf, fa, 4, "۲ — قطعات", "BILL OF MATERIALS")
    p.para("جدول زیر همان BOM رسمی برد v17 است. هر ردیف حرف مرجع روی برد (Ref) را نشان می‌دهد "
           "تا هنگام لحیم‌کاری گم نشوید.", size=8.4)
    p.table([("Ref", 22), ("قطعه", 78), ("توضیح", 82)],
            [("Q1", "IRF840", "ماسفت کلید + هیت‌سینک"),
             ("U1", "TC4420/4427", "درایور گیت DIP-8"),
             ("D1", "TVS 18V", "حفاظت گرهٔ SW"),
             ("C1", "4n7 / 1kV", "اسنابر"),
             ("D2", "1N5408", "محافظ قطبیت باتری"),
             ("C2", "470uF / 25V", "خازن ذخیرهٔ باتری"),
             ("J8", "ماژول buck 5V", "LM2596 یا MP1584"),
             ("U2", "MCP6002 / TLV9302", "آپ‌امپ آنالوگ"),
             ("R2/R3", "22k / 4k7", "تقسیم ولتاژ باتری"),
             ("J7", "پتانسیومتر 10k", "سنسور زاویه ۳۶۰°"),
             ("J2", "باتری ۱۲ ولت", "ترمینال پیچی"),
             ("J1", "کویل HV", "ترمینال پیچی"),
             ("J9", "کویل حسگر", "ورودی سیگنال")], size=7.4, row_h=14.2)

    p.h2("قطعات جدیدی که در v17 اضافه شده‌اند", CYAN)
    p.table([("قطعه", 56), ("مال کدام نسخه بود", 46), ("چرا اضافه شد", 80)],
            [("BlackPill F411", "ATmega328P", "ADC سریع‌تر، RAM و FPU"),
             ("ESP32-C6-LCD", "LCD 16×2", "صفحهٔ رنگی + وای‌فای"),
             ("TC4420", "درایور مستقیم", "لبهٔ تیز و ایمنی MCU"),
             ("MCP6002", "LF357 ±12V", "سازگار با ADC ۳.۳ ولت"),
             ("Buck 5V", "7805 خطی", "گرمای کمتر، باتری بیشتر"),
             ("پتانسیومتر زاویه", "نداشت", "اسکن سه‌بعدی واقعی")], size=7.4, row_h=14.2)


def layout(pdf, fa):
    p = Page(pdf, fa, 5, "۳ — نقشهٔ جانمایی", "PLACEMENT")
    p.para("برد ۱۰۰ × ۷۰ میلی‌متر است و عمداً به دو نیمهٔ چپ و راست تقسیم شده: "
           "سمت چپ قدرت و کویل، سمت راست کنترل و ارتباطات. این کار نویز کلیدزنی را از "
           "مسیر سیگنال دور نگه می‌دارد.")

    # --- schematic placement drawing (top view) ---
    bx, by = M + 6, p.y - 132
    bw, bh = CONTENT_W - 12, 126
    p.p.rect(bx, by, bw, bh, fill=(0.96, 0.975, 0.98), stroke=(0.55, 0.62, 0.66), width=0.9, r=3)
    # divide line
    p.p.line(bx + bw * 0.46, by + 4, bx + bw * 0.46, by + bh - 4, (0.80, 0.84, 0.86), 0.8, dash=[2, 2])

    def blk(x, y, w, h, label, sub, col):
        p.p.rect(x, y, w, h, fill=(1, 1, 1), stroke=col, r=3)
        p.p.text(x + w - 4, y + h - 8.5, fa(label), 6.6, "F2", (0.10, 0.15, 0.18), align="right")
        if sub:
            p.p.latin(x + 4, y + 4, sub, 4.6, "F1", (0.42, 0.48, 0.52))

    # left half: power / HV
    blk(bx + 8, by + bh - 34, 62, 26, "باتری ۱۲ ولت", "J2  D2  1N5408", ORANGE)
    blk(bx + 8, by + 62, 62, 26, "کویل HV", "J1  TVS  C1", RED)
    blk(bx + 82, by + 62, 56, 26, "IRF840", "Q1 + heatsink", RED)
    blk(bx + 82, by + bh - 34, 56, 26, "درایور گیت", "U1 TC4420", ORANGE)
    blk(bx + 8, by + 22, 62, 26, "باک ۵ ولت", "J8 buck", YELLOW)
    blk(bx + 82, by + 22, 56, 26, "سیگنال", "U2 MCP6002", CYAN)

    # right half: control
    blk(bx + bw * 0.50, by + bh - 36, 74, 28, "BlackPill F411", "J4 / J5  STM32F411CE", GREEN)
    blk(bx + bw * 0.50, by + 56, 74, 28, "ESP32-C6 LCD", "J6 ST7789", CYAN)
    blk(bx + bw * 0.50 + 82, by + 56, 48, 28, "زاویه", "J7 pot", (0.55, 0.45, 0.85))
    blk(bx + bw * 0.50 + 82, by + bh - 36, 48, 28, "بیزر/LED", "J3 D3 R4", (0.55, 0.45, 0.85))

    # UART link arrow
    x0 = bx + bw * 0.50 + 37
    p.p.line(x0, by + bh - 8, x0, by + 84, GREEN, 1.0)
    p.p.latin(x0 - 26, by + 76, "UART 921600", 4.8, "F1", (0.16, 0.50, 0.34))

    p.p.latin(bx + 6, by + bh + 3, "HV / POWER", 5.4, "F2", (0.75, 0.35, 0.20))
    p.p.latin(W - M - 8 - 44, by + bh + 3, "CONTROL", 5.4, "F2", (0.10, 0.55, 0.40))
    p.y = by - 8

    p.h2("قانون‌های جانمایی")
    p.bullet("کویل و مسیر ولتاژ بالا در سمت چپ؛ ESP32 و آنتن وای‌فای در سمت راست، حداقل ۲.۵ سانتی‌متر فاصله.")
    p.bullet("مسیر گیت IRF840 کوتاه و ضخیم (۰.۹ میلی‌متر)؛ حلقهٔ گیت-سورس تا حد امکان کوچک.")
    p.bullet("زمین آنالوگ U2 را فقط از یک نقطه به زمین قدرت وصل کنید تا جریان پالس از آن عبور نکند.")
    p.bullet("فید تغذیهٔ ESP32 با فریت بید + خازن ۱۰۰ نانوفاراد جدا شود.")
    p.bullet("زیر آنتن ESP32 هیچ مسیر مسی نگذارید؛ ماژول را تا لبهٔ برد جلو بیاورید.")


def assembly(pdf, fa):
    p = Page(pdf, fa, 6, "۴ — دستور عمل ساخت", "ASSEMBLY STEPS")
    p.para("دو مسیر ساخت دارید: ساخت خانگی با اتو داغ، یا سفارش PCB. هر دو مسیر با همین فایل‌ها "
           "کار می‌کنند. اگر تجربهٔ اول شماست، مسیر دوم را انتخاب کنید.")

    p.h2("۴.۱ — ساخت برد به روش اتو داغ")
    steps = [
        "فایل B_Cu.gbr را در KiCad یا GerbView باز کنید و آینه‌شده با مقیاس دقیق ۱:۱ روی کاغذ براق چاپ کنید.",
        "فیبر مسی را با اسکاچ نرم و استون تمیز کنید تا آب روی آن یکنواخت پهن شود.",
        "اتو را روی ۱۸۰ درجه بدون بخار گرم کنید؛ کاغذ را روی مس بگذارید و ۴۰ تا ۶۰ ثانیه فشار یکنواخت بدهید.",
        "بعد از خنک شدن، فیبر را در آب گرم بخیسانید و کاغذ را آرام جدا کنید؛ اگر تونر کنده شد، مرحله را تکرار کنید.",
        "سوراخ‌ها را با متهٔ ۰.۸ و ۱.۰ و ۱.۲ میلی‌متر بزنید و مسیرها را با لاک محافظ بپوشانید.",
        "لایهٔ F_Cu را با علامت ثبت گوشه‌ها منتقل کنید؛ یا فقط B_Cu را بسازید و مسیرهای F_Cu را با سیم جامپر ببندید.",
    ]
    p.steps(steps)

    p.h2("۴.۲ — ترتیب لحیم‌کاری (همه THT)")
    p.table([("مرحله", 24), ("قطعات", 66), ("دلیل ترتیب", 78)],
            [("۱", "مقاومت‌ها R1..R4", "کم‌ارتفاع، مانع بقیه نیستند"),
             ("۲", "دیودها D1..D3", "جهت مهم است، اول چک شود"),
             ("۳", "سوکت DIP: U1, U2", "آی‌سی‌ها بعداً نصب شوند"),
             ("۴", "خازن‌ها C1, C2", "C2 قطبیت دارد"),
             ("۵", "هدرهای J4/J5/J6", "ماژول‌ها روی هدر می‌نشینند"),
             ("۶", "ترمینال‌های J1/J2/J9", "مکانیکی، آخر نصب شود"),
             ("۷", "ماژول buck و پتانسیومتر", "جدا از حرارت")], size=7.4, row_h=14.0)

    p.note("ماژول‌های BlackPill و ESP32 را هرگز مستقیم لحیم نکنید؛ روی هدر زن‌ومرده نصب کنید تا "
           "در صورت خرابی قابل تعویض باشند.")


def wiring(pdf, fa):
    p = Page(pdf, fa, 7, "۵ — سیم‌کشی", "WIRING")
    p.para("اگر برد v17 را نساختید و می‌خواهید روی بردبورد کار کنید، دقیقاً همین جدول را ببندید. "
           "نام پایه‌ها همان چیزی است که روی سیلک BlackPill چاپ شده.")

    p.table([("پایه BlackPill", 34), ("به کجا", 88), ("کاربرد", 50)],
            [("PA1", "خروجی U2 (سیگنال)", "ورودی ADC"),
             ("PA4", "وسط R2 22k / R3 4k7", "اندازه‌گیری باتری"),
             ("PA5", "وایپر پتانسیومتر", "زاویهٔ اسکن"),
             ("PA6", "پین ۲ درایور U1", "پالس کویل"),
             ("PA2", "RXD / GPIO17 ESP32", "ارسال داده"),
             ("PA3", "TXD / GPIO16 ESP32", "دریافت فرمان"),
             ("PB10", "مقاومت 1k به بیس NPN", "بیزر"),
             ("PC13", "LED + مقاومت 1k", "چراغ وضعیت"),
             ("5V", "خروجی باک", "تغذیه"),
             ("3V3", "VCC آپ‌امپ U2", "مرجع آنالوگ")], size=7.2, row_h=13.6)

    p.h2("اتصال ESP32-C6-LCD-1.47")
    p.para("از هدر ماژول فقط چهار سیم لازم است: 5V، GND، TXD (GPIO16) و RXD (GPIO17). "
           "پین‌های LCD از قبل داخل ماژول سیم‌کشی شده‌اند و لازم نیست کاری کنید.")
    p.code("ESP32 5V   -> buck 5V\n"
           "ESP32 GND  -> GND مشترک دو برد\n"
           "ESP32 TXD  -> PA3  (UART_RX)\n"
           "ESP32 RXD  -> PA2  (UART_TX)\n"
           "LCD: MOSI=6  SCLK=7  CS=14  DC=15  RST=21  BL=22")

    p.note("پایهٔ PA0 روی BlackPill به دکمهٔ داخلی وصل است و فقط ۳.۳ ولت تحمل می‌کند؛ هرگز آن را "
           "به عنوان ورودی آنالوگ استفاده نکنید. برای دکمهٔ کاربری روی خود ماژول ESP32، پایهٔ "
           "GPIO9 (دکمهٔ BOOT) را استفاده کنید.")


def bringup(pdf, fa):
    p = Page(pdf, fa, 8, "۶ — راه‌اندازی", "FIRST POWER-UP")
    p.h2("۶.۱ — آزمون بدون کویل")
    p.bullet("ابتدا فقط باک را با باتری ۱۲ ولت تست کنید و ولتاژ خروجی را روی ۵.۰ ولت تنظیم کنید.")
    p.bullet("BlackPill را با USB به کامپیوتر بزنید و فریمور را فلش کنید؛ باید در سریال پیام شروع را ببینید.")
    p.bullet("ESP32 را با USB فلش کنید؛ روی صفحه ابتدا لوگوی فلزجو و بعد صفحهٔ آماده را می‌بینید.")
    p.bullet("گوشی را به شبکهٔ FLEZJOO-17 (رمز 12345678) وصل کنید و آدرس 192.168.4.1 را باز کنید.")
    p.bullet("همهٔ سیم‌های GND را چک کنید؛ اختلاف زمین بین دو برد باعث فریم خراب می‌شود.")

    p.h2("۶.۲ — اولین روشن‌شدن با کویل")
    p.bullet("کویل را از بدنهٔ فلزی و از برد فاصله بدهید؛ دست خود را نزدیک نکنید.")
    p.bullet("کالیبراسیون هوا را از منو یا اپ اجرا کنید و صبر کنید تا آستانهٔ نویز تثبیت شود.")
    p.bullet("یک تکه فلز کوچک (مثلاً درپوش) را در فاصلهٔ ۱۰ سانتی‌متری بگیرید و عدد سیگنال را ببینید.")
    p.bullet("اگر عددها قفل روی ۱۰۰ هستند، آستانه را بالا ببرید؛ اگر صفر می‌مانند، ضریب تقویت U2 را چک کنید.")

    p.h2("۶.۳ — منوی دستگاه")
    p.para("با دکمهٔ GPIO9 (BOOT) در ESP32: فشار کوتاه = تغییر ردیف / تغییر مقدار، فشار بلند = بازگشت. "
           "منو انگلیسی و داده‌محور است، یعنی برای تغییر متن یا ترتیب گزینه‌ها فقط یک جدول در "
           "fj_menu.h عوض می‌شود و کد رندر دست نمی‌خورد.")
    p.note("صفحهٔ اول انگلیسی است چون فونت دستگاه ۵×۷ لاتین است. اگر منوی فارسی لازم دارید، "
           "باید فونت فارسی ۱۲ تا ۱۶ پیکسلی (حدود ۴۰ تا ۶۰ کیلوبایت) در حافظهٔ فلش قرار گیرد.")


def troubleshooting(pdf, fa):
    p = Page(pdf, fa, 9, "۷ — عیب‌یابی و ایمنی", "TROUBLESHOOTING & SAFETY")
    p.table([("نشانه", 70), ("احتمال", 62), ("راه‌حل", 60)],
            [("صفحه سفید", "کدورت BL یا آدرس SPI", "BL=22 را HIGH کنید"),
             ("فریم‌های گم‌شده", "Baud یا GND مشترک", "۹۲۱۶۰۰ و GND را چک کنید"),
             ("عدد سیگنال ثابت", "U2 اشباع یا ADC گیر", "PA1 را اسکوپ کنید"),
             ("عمق ناپایدار", "خاک معدنی", "NLMS و ناچ ۵۰ هرتز"),
             ("باتری خالی", "تقسیم R2/R3", "۲۲k/۴.۷k لحیم باشد"),
             ("ری‌ست شدن ESP32", "افت ولتاژ باک", "خازن ۴۷۰ میکرو اضافه")], size=7.2, row_h=14.4)

    p.h2("ایمنی — این را جدی بگیرید", RED)
    p.bullet("کویل هنگام کار می‌تواند ده‌ها ولت پالس تولید کند؛ هرگز با دست لخت به ترمینال J1 نزنید.")
    p.bullet("هنگام تست، باتری را از مدار جدا کنید و با منبع محدودشده کار کنید.")
    p.bullet("اسیلوسکوپ را فقط با پروب ضریب ۱۰ یا بیشتر به گرهٔ SW وصل کنید.")
    p.bullet("عینک ایمنی هنگام دریل کاری و لحیم‌کاری الزامی است.")
    p.bullet("حفاری و کاوش تابع قوانین کشور شماست؛ این پروژه نهایتاً یک ابزار الکترونیکی است.")


def future(pdf, fa):
    p = Page(pdf, fa, 10, "۸ — ارتقای آینده", "FUTURE UPGRADES")
    p.para("این بخش صادقانه است: هر قطعه‌ای که اضافه می‌کنیم یک محدودیت واقعی را کم می‌کند، "
           "ولی هیچ قطعه‌ای فلزیاب پالس القایی را به دستگاه تصویربرداری تبدیل نمی‌کند.")

    p.h2("ارتقاهای با بیشترین اثر — به ترتیب اولویت")
    p.table([("قطعهٔ پیشنهادی", 56), ("اثر واقعی", 78), ("سختی", 26)],
            [("ADC بیرونی ADS8881", "نمونه‌برداری ۱۸ بیت، عمق و ID پایدارتر", "متوسط"),
             ("آپ‌امپ کم‌نویز OPA2301", "حداقل نویز ورودی، اهداف ریزتر", "آسان"),
             ("DAC تنظیم Delay", "کنترل نرم Delay به‌جای مقاومت ثابت", "متوسط"),
             ("انکودر مطلق AS5600", "زاویهٔ دقیق برای نقشهٔ سه‌بعدی", "آسان"),
             ("ماژول SD کارت", "ذخیرهٔ لاگ خام و آموزش مدل ID", "متوسط"),
             ("ژیروسکوپ MPU6050", "کامپانس زاویهٔ کویل در دست", "سخت"),
             ("بلوتوث ESP32", "اتصال مستقیم اپ بدون وای‌فای", "آسان")], size=7.2, row_h=14.4)

    p.h2("چه چیزی را باید دست‌نخورده نگه داریم؟")
    p.bullet("مسیر آنالوگ U2 و تقسیم باتری: هر تغییری در این دو، کالیبراسیون همهٔ حالت‌ها را عوض می‌کند.")
    p.bullet("زمان‌بندی پالس در STM32: افزایش فرکانس بدون تغییر کویل، فقط نویز را بالا می‌برد.")

    p.h2("پیشنهاد برای کار دقیق‌تر در آینده", CYAN)
    p.para("اگر هدف، رسیدن به دقت دستگاه‌های تجاری است، سه کار بیشتر از عوض کردن قطعه اثر دارد: "
           "اول، تعویض کویل با یک کویل سرامیکی-لامینت با Q بالا؛ دوم، گیرندهٔ هم‌زمان (synchronous) "
           "با سوییچ آنالوگ؛ سوم، مجموعه‌دادهٔ واقعی از خاک خودتان برای آموزش طبقه‌بند.")


def realism(pdf, fa):
    p = Page(pdf, fa, 11, "۹ — واقع‌بینی", "WHAT NOT TO EXPECT")
    p.para("فلزیاب پالس القایی ذاتاً محدودیت دارد. این محدودیت‌ها با نرم‌افزار حل نمی‌شوند:")
    p.bullet("تخمین عمق به اندازه، شکل و جنس هدف بستگی دارد و معمولاً ۲۰ تا ۳۰ درصد خطا دارد.")
    p.bullet("طلای ریز خیلی عمیق در خاک معدنی از خاک «داغ» جدا نمی‌شود، هیچ فیلتری معجزه نمی‌کند.")
    p.bullet("نقشهٔ سه‌بعدی گوشی از زاویه و عمق تخمینی بازسازی می‌شود؛ اسکن پزشکی نیست.")
    p.bullet("تشخیص آهن از غیرآهن با یک کویل ساده تقریبی است، نه قطعی.")
    p.gap(6)
    p.para("در عوض، چیزی که واقعاً به دست می‌آورید: صفحهٔ رنگی که همه‌چیز را یک‌جا نشان می‌دهد، "
           "وب‌اپی که بدون نصب و بدون اینترنت کار می‌کند، و یک بستر نرم‌افزاری قابل تغییر که "
           "می‌توانید روی آن الگوریتم و قطعهٔ جدید اضافه کنید.")
    p.note("همهٔ فایل‌های ساخت، BOM، نقشهٔ جانمایی، فریمور و وب‌اپ در مخزن پروژه هستند؛ "
           "این کتابچه فقط مسیر را نشان می‌دهد.")


def build_book(pdf, fa):
    cover(pdf, fa)
    toc(pdf, fa)
    architecture(pdf, fa)
    bom(pdf, fa)
    layout(pdf, fa)
    assembly(pdf, fa)
    wiring(pdf, fa)
    bringup(pdf, fa)
    troubleshooting(pdf, fa)
    future(pdf, fa)
    realism(pdf, fa)
