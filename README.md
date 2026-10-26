# FelezJoo PI — فریمور فلزیاب پالسی فلزجو (طرح مهندس حمید)

میکرو: ATmega328P با کریستال 20MHz — فیوزها: `Low=0xF7  High=0xD9  Ext=0xFC`

## فایل‌ها
| مسیر | توضیح |
|---|---|
| `firmware/v15.8/` | آخرین نسخه: نمایشگر 20x4، کد `.ino` و HEX هر دو برد (20x4 و 16x2) + تصویر شبیه‌ساز |
| `firmware/v15.6/` | نسخه قبلی (16x2) |
| `firmware/v15.3` … `v15.5` | نسخه‌های قبلی همراه با patch تغییرات |
| `firmware/v15.2_original/` | کد اصلی v15.2 |
| `firmware/FelezJoo_Hamid_v13.8.3.ino` | کد قدیمی v13.8.3 |
| `diag/` | HEX تست سخت‌افزار: مقدار خام ADC در 5، 15، 30 و 60 میکروثانیه + وضعیت کلیدها |
| `docs/FelezJoo_v15.8_Manual_FA.pdf` | کاتالوگ مصور v15.8 (صفحه‌ها و منوها با تصویر) |
| `docs/FelezJoo_v15.6_Manual_FA.pdf` | کاتالوگ v15.6 |
| `docs/PCB_Project1_schematic.pdf` | شماتیک و PCB |

## انتخاب HEX
- برد **FLEZJOO5** (LCD D7=PB0، VO=PD5): `*_FLEZJOO5.hex`
- برد **PI 77x70** (LCD D7=PD5، VO=PB0): `*_PI_77x70.hex`
- v15.8: `*_20x4.hex` برای نمایشگر 20x4 و `*_16x2.hex` برای نمایشگر 16x2

## کامپایل
```
avr-g++ -mmcu=atmega328p -DF_CPU=20000000UL -Os -std=gnu++11 -x c++ FelezJoo_v15.6.ino -o fw.elf
avr-objcopy -O ihex -R .eeprom fw.elf fw.hex
```
برد با `BOARD_VARIANT` در ابتدای کد انتخاب می‌شود.

v15.8 فقط با این تنظیمات در 32KB جا می‌شود (نمایشگر با `-DLCD_ROWS=4` یا `2`):
```
avr-g++ -mmcu=atmega328p -Os -std=gnu++11 -x c++ -ffunction-sections -fdata-sections -Wl,--gc-sections -flto -mcall-prologues -mrelax -Wl,--relax -DBOARD_VARIANT=1 -DLCD_ROWS=4 FelezJoo_v15.8.ino -o fw.elf
```
