# FelezJoo PI — فریمور فلزیاب پالسی فلزجو (طرح مهندس حمید)

میکرو: ATmega328P با کریستال 20MHz — فیوزها: `Low=0xF7  High=0xD9  Ext=0xFC`

## فایل‌ها
| مسیر | توضیح |
|---|---|
| `firmware/v15.6/` | آخرین نسخه: کد `.ino` و HEX برای هر دو برد |
| `firmware/v15.3` … `v15.5` | نسخه‌های قبلی همراه با patch تغییرات |
| `firmware/v15.2_original/` | کد اصلی v15.2 |
| `firmware/FelezJoo_Hamid_v13.8.3.ino` | کد قدیمی v13.8.3 |
| `diag/` | HEX تست سخت‌افزار: مقدار خام ADC در 5، 15، 30 و 60 میکروثانیه + وضعیت کلیدها |
| `docs/FelezJoo_v15.6_Manual_FA.pdf` | کاتالوگ و راهنمای کاربری فارسی |
| `docs/PCB_Project1_schematic.pdf` | شماتیک و PCB |

## انتخاب HEX
- برد **FLEZJOO5** (LCD D7=PB0، VO=PD5): `*_FLEZJOO5.hex`
- برد **PI 77x70** (LCD D7=PD5، VO=PB0): `*_PI_77x70.hex`

## کامپایل
```
avr-g++ -mmcu=atmega328p -DF_CPU=20000000UL -Os -std=gnu++11 -x c++ FelezJoo_v15.6.ino -o fw.elf
avr-objcopy -O ihex -R .eeprom fw.elf fw.hex
```
برد با `BOARD_VARIANT` در ابتدای کد انتخاب می‌شود.
