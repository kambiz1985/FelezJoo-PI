#!/usr/bin/env python3
import os
import arabic_reshaper
from bidi.algorithm import get_display
from fpdf import FPDF

FONT_REG = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
FONT_BOLD = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
FONT_MONO = "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"
OUT_PDF = "docs/FelezJoo_v17_2_Phase2_Report_and_Build_Guide_FA.pdf"


def fa(text: str) -> str:
    reshaped = arabic_reshaper.reshape(text)
    return get_display(reshaped)


class FaPDF(FPDF):
    def header(self):
        self.set_font("DejaVu", "", 8)
        self.set_text_color(110, 110, 110)
        self.cell(0, 6, fa("گزارش فنی فاز ۲ و راهنمای ساخت فلزیاب پالسی FelezJoo PI v17.2"), align="C", new_x="LMARGIN", new_y="NEXT")
        self.ln(2)

    def footer(self):
        self.set_y(-12)
        self.set_font("DejaVu", "", 8)
        self.set_text_color(120, 120, 120)
        self.cell(0, 8, f"{self.page_no()}", align="C")

    def h1(self, text: str):
        self.set_font("DejaVuB", "", 13)
        self.set_text_color(20, 55, 100)
        self.ln(3)
        self.multi_cell(0, 8, fa(text), align="R", new_x="LMARGIN", new_y="NEXT")
        self.set_draw_color(20, 55, 100)
        self.line(15, self.get_y(), 195, self.get_y())
        self.ln(3)

    def h2(self, text: str):
        self.set_font("DejaVuB", "", 11)
        self.set_text_color(40, 80, 130)
        self.ln(2)
        self.multi_cell(0, 7, fa(text), align="R", new_x="LMARGIN", new_y="NEXT")
        self.ln(1)

    def p(self, text: str):
        self.set_font("DejaVu", "", 9.5)
        self.set_text_color(25, 25, 25)
        self.multi_cell(0, 6, fa(text), align="R", new_x="LMARGIN", new_y="NEXT")
        self.ln(1.5)

    def bullet(self, text: str):
        self.set_font("DejaVu", "", 9.5)
        self.set_text_color(25, 25, 25)
        self.multi_cell(0, 6, fa("• " + text), align="R", new_x="LMARGIN", new_y="NEXT")
        self.ln(0.8)

    def code(self, text: str):
        self.set_font("DejaVuM", "", 8.5)
        self.set_fill_color(242, 244, 247)
        self.set_text_color(20, 20, 20)
        self.multi_cell(0, 5, text, align="L", fill=True, new_x="LMARGIN", new_y="NEXT")
        self.ln(2)


def main():
    os.makedirs(os.path.dirname(OUT_PDF), exist_ok=True)
    pdf = FaPDF(orientation="P", unit="mm", format="A4")
    pdf.set_margins(15, 15, 15)
    pdf.set_auto_page_break(auto=True, margin=15)
    pdf.add_font("DejaVu", "", FONT_REG)
    pdf.add_font("DejaVuB", "", FONT_BOLD)
    pdf.add_font("DejaVuM", "", FONT_MONO)
    pdf.add_page()

    pdf.set_font("DejaVuB", "", 16)
    pdf.set_text_color(15, 45, 90)
    pdf.multi_cell(0, 10, fa("گزارش جامع فاز ۲ و دستورالعمل ساخت FelezJoo PI v17.2"), align="C", new_x="LMARGIN", new_y="NEXT")
    pdf.set_font("DejaVu", "", 10)
    pdf.set_text_color(90, 90, 90)
    pdf.multi_cell(0, 6, fa("معماری دوپردازنده‌ای STM32F411CEU6 + ESP32-C6 | پورت DMA و رفع باگ‌های بحرانی"), align="C", new_x="LMARGIN", new_y="NEXT")
    pdf.ln(5)

    pdf.h1("۱. خلاصه وضعیت و تصمیمات تاییدشده")
    pdf.p("در این مرحله (فاز ۲)، تمامی ایرادات بحرانی و مهم شناسایی‌شده در گزارش فاز ۱ برطرف شدند. مطابق تایید شما، درایور گیت TC4420 و ماسفت IRF840 حفظ شده، فریم‌ورک Arduino برای ESP32-C6 ادامه یافته و پل BLE به فاز بعدی موکول شده است.")

    pdf.h1("۲. تغییرات مهندسی اعمال‌شده در فایل‌ها")

    pdf.h2("۲.۱. هسته پردازش سیگنال (DSP) — fj_dsp.h و fj_dsp.cpp")
    pdf.bullet("رفع سرریز ۳۲ بیتی (P1-02): نوع PulseFrame::sum از uint16_t به uint32_t تغییر یافت تا جمع ۴۴ نمونه ۱۲ بیتی (حداکثر ۱۸۰٬۱۸۰) سرریز نکند.")
    pdf.bullet("رفع بایاس محاسبه تائو (P1-03): مقدار ثابت قدیمی 1.6 میکروثانیه (AVR) با c.bin_width_us = 1.0f (تیک ۱ مگاهرتز TIM3) جایگزین شد.")
    pdf.bullet("نرمال‌سازی بالانس زمین NLMS (P1-11): ورودی‌های GroundBalance::update بر ۱۰۰۰ تقسیم شدند تا مخرج 1 + ref^2 قفل نشود.")
    pdf.bullet("ناچ ۵۰/۶۰ هرتز پویا (P1-10): با تغییر نرخ پالس (pps)، ضرایب notch50_ و notch60_ مجدداً محاسبه می‌شوند.")
    pdf.bullet("نرمال‌سازی MainsDetector و رأی‌گیری واقعی ScanMap (Boyer-Moore) برای نقشه سه‌بعدی.")

    pdf.h2("۲.۲. لایه سخت‌افزاری STM32F411 — hw.cpp، board.h و FelezJoo_Blackpill.ino")
    pdf.bullet("حذف وقفه ۱ مگاهرتزی ADC و جایگزینی با DMA2 Stream 0 Channel 0 (حلقوی): نمونه‌های ADC1->DR مستقیماً در بافر ۵۱۲تایی ذخیره می‌شوند.")
    pdf.bullet("رفع باگ تریگر ADC (P1-01): مقدار EXTSEL از 8 (TIM4_TRGO بدون کلاک) به 6 (TIM3_TRGO) اصلاح شد.")
    pdf.bullet("کلاک پویا از SystemCoreClock: تایمر TIM3 بر اساس فرکانس واقعی APB1 تنظیم می‌شود (سازگار با ۸۴ و ۱۰۰ مگاهرتز).")
    pdf.bullet("بافر دوتایی بدون قفل (Lock-free Double Buffer): حذف __disable_irq() هنگام کپی فریم.")
    pdf.bullet("واچ‌داگ سخت‌افزاری (IWDG ~۱ ثانیه) و تایم‌اوت محدود در fj_read_aux() برای جلوگیری از هنگ.")
    pdf.bullet("محدودسازی (Clamp) تمام پارامترهای دریافتی در MSG_SETTINGS و به‌روزرسانی همزمان frame_rate_hz.")

    pdf.h2("۲.۳. فریم‌ور ESP32-C6 — FelezJoo_ESP32C6_LCD.ino")
    pdf.bullet("جداسازی تسک ارتباطی UART: خواندن پورت سریال ۹۲۱۶۰۰ به تسک مستقل FreeRTOS (link_task) منتقل شد تا وب‌سرور و نمایشگر باعث افت بسته نشوند.")
    pdf.bullet("محدودسازی ورودی‌های وب (clamp_i): جلوگیری از سرریز مقادیر منفی به ۲۵۵ در handle_settings().")

    pdf.h1("۳. فهرست فایل‌های جدید و تغییریافته در مخزن")
    pdf.code(
        "firmware/v17.0/common/fj_dsp.h\n"
        "firmware/v17.0/common/fj_dsp.cpp\n"
        "firmware/v17.0/stm32_blackpill/board.h\n"
        "firmware/v17.0/stm32_blackpill/hw.cpp\n"
        "firmware/v17.0/stm32_blackpill/FelezJoo_Blackpill.ino\n"
        "firmware/v17.0/esp32c6_lcd/FelezJoo_ESP32C6_LCD.ino\n"
        "firmware/v17.0/tests/test_phase2.cpp\n"
        "docs/Phase1_Bug_Report_and_Technical_Justification.md\n"
        "docs/FelezJoo_v17_2_Phase2_Report_and_Build_Guide_FA.pdf"
    )

    pdf.h1("۴. دستورالعمل گام‌به‌گام ساخت، تست و فلش کردن")

    pdf.h2("۴.۱. پیش‌نیازها")
    pdf.bullet("نصب PlatformIO Core (CLI) یا افزونه PlatformIO در VS Code.")
    pdf.bullet("کامپایلر g++ با پشتیبانی از C++17 برای اجرای تست‌های میزبان.")
    pdf.bullet("پروگرامر ST-Link V2 برای STM32F411CEU6 و کابل USB-C برای ESP32-C6.")

    pdf.h2("۴.۲. اجرای تست‌های میزبان (تأیید صحت DSP و پروتکل)")
    pdf.code(
        "cd /path/to/FelezJoo-PI\n"
        "mkdir -p build\n"
        "g++ -std=gnu++17 -O2 -Wall -Wextra -Werror -Ifirmware/v17.0/common \\\n"
        "    firmware/v17.0/tests/test_phase2.cpp \\\n"
        "    firmware/v17.0/common/fj_dsp.cpp \\\n"
        "    firmware/v17.0/common/fj_protocol.cpp -lm -o build/test_phase2\n"
        "./build/test_phase2"
    )

    pdf.h2("۴.۳. کامپایل و فلش STM32F411CEU6 (BlackPill)")
    pdf.code(
        "cd firmware/v17.0\n"
        "pio run -e blackpill_f411\n"
        "pio run -e blackpill_f411 -t upload"
    )

    pdf.h2("۴.۴. کامپایل و فلش ESP32-C6 (نمایشگر 1.47 اینچ ST7789)")
    pdf.code(
        "cd firmware/v17.0\n"
        "pio run -e esp32c6_lcd\n"
        "pio run -e esp32c6_lcd -t upload"
    )

    pdf.h2("۴.۵. اتصالات حیاتی بین دو برد")
    pdf.bullet("PA2 (USART2_TX در STM32) به GPIO17 (U0RXD در ESP32-C6).")
    pdf.bullet("PA3 (USART2_RX در STM32) به GPIO16 (U0TXD در ESP32-C6).")
    pdf.bullet("زمین مشترک (GND) بین هر دو برد و تغذیه ۳.۳ ولت / ۵ ولت پایدار.")

    pdf.output(OUT_PDF)
    print(f"Generated {OUT_PDF} ({os.path.getsize(OUT_PDF)} bytes)")


if __name__ == "__main__":
    main()
