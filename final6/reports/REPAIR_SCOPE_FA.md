# اصلاح دامنه روی شاخهٔ فعلی — کپی محلی هارنس + run_all

## ۱) خلاصهٔ یک‌خطی
روی شاخهٔ `arena/d7a34243-felezjoo-pi` (از `f44713b`، شامل PR #49) هارنس
محلی `final6/sim/felezsim.js` ساخته شد و هر ۸۲ اسکریپت `final6/sim/` به آن
وصل شدند؛ هیچ فایلی در `firmware/` تغییر نکرد.

## ۲) آدرس‌های مرجع
ندارد (تغییر ابزار آزمون است، نه فریم‌ور). مبنای مقایسه: خروجی زندهٔ
`cmp_target.js` قبل و بعد از انتقال هارنس.

## ۳) چه کاری انجام شد
- کپی `firmware/x3clone/sim/felezsim.js` ← `final6/sim/felezsim.js` با دو تفاوت
  مستند در هدر فایل: مسیر `avr8js` یک سطح کم‌عمق‌تر (`../../tools/...`) و
  `.fill(0xFFFF)` فلش پاک‌شده (در فایل مشترکِ درخت `f44713b` از قبل موجود بود).
- بازنویسی `require(X+'/sim/felezsim.js')` ← `require('./felezsim.js')` در ۸۲ اسکریپت.
- حذف فایل زبالهٔ خالی `final6/=`.
- ساخت `final6/sim/run_all.sh` (باتری کامل + لاگ در `final6/reports/logs/`).

## ۴) جدول اندازه‌گیری
| آزمون | قبل (هارنس مشترک) | بعد (هارنس محلی) | لاگ |
|---|---|---|---|
| `cmp_target 400 9.5` | LCD 8 / audio 60 / bar 69=69 | LCD 8 / audio 60 / bar 69=69 | `logs/baseline_pre_scope.log`, `logs/cmp_target.log` |
| `cmp_boot` | 14/14، 8/8، Δ20ms | (در run_all تأیید می‌شود) | `logs/baseline_pre_scope.log` |
| `cmp_search` | tail 10، دوره 69644=69644µs | (در run_all تأیید می‌شود) | `logs/baseline_pre_scope.log` |

## ۵) رگرسیون
خارج از `final6/`: `git diff --stat HEAD -- . ':(exclude)final6'` خالی.

## ۶) UNVERIFIED
- PR #50 روی شاخهٔ `arena/cf3375ab-felezjoo-pi` این اصلاح را از قبل دارد؛
  این نشست روی شاخهٔ دیگری است و طبق قاعدهٔ نشست، شاخه عوض نمی‌شود. اینکه
  PR #50 بعداً با چه ادغامی بسته شود، UNVERIFIED است.

## ۷) درس‌های ابزار
هدر توضیحی را باید **بعد از** خط `#!/usr/bin/env node` گذاشت، وگرنه Node آن را
`SyntaxError` می‌بیند (در همین گام یک بار رخ داد و اصلاح شد).
