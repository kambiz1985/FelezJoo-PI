# EEPROM marker lifecycle — addendum (moved out of firmware/x3clone/EEPROM_MAP.md)

> این متن قبلاً داخل فایل مشترک `firmware/x3clone/EEPROM_MAP.md` نوشته شده بود.
> چون تمام تغییرات این قدم باید فقط داخل پوشهٔ `final6/` بماند، فایل مشترک به حالت
> اصلی (کامیت `23f0846`) برگردانده شد و محتوای اضافه‌شده به همین فایل منتقل شد.
> ارجاع در متن: `final6/RESUME_FA.md`.

---

The real FULL image stores `0x0909`; the DEMO image stores a different marker
(`0x07E2` = 2018).

### Marker lifecycle — measured on the running image (2026-12/sim, 2027-01)

Hooking the EEPROM backend of the oracle shows exactly three writes per boot,
and they are **not** conditional on the stored value:

| time | write | pc | meaning |
|---|---|---|---|
| 0 ms | `[0x0004] = 0x08`, `[0x0005] = 0x09` | `0x152`, `0x170` | raw `EEAR/EEDR/EEMPE/EEPE` sequence at `0x0140..0x0174`: every reset forces the marker to `0x0908` |
| 4759 ms | `[0x0004] = 0x09` | `0x5266` | end of the power-up beep → marker becomes `0x0909` |

The second write is outside the `if (Volume)` beep branch: with `Volume = 0` it
lands at 4709 ms instead of 4759 ms (same instant the beep *would* start).

Subtlety: the RAM copy is latched **between** the two writes. `0x20A0` reads
`eeprom_read_word(0x0004)` at ≈4589 ms, i.e. it sees `0x0908` (2312), while the
EEPROM ends up holding `0x0909`. So `[0x0549]` (RAM) = 2312 and EEPROM = 2313.

Consequence: a DEMO EEPROM (`0x07E2`) is converted to `0x0909` by the first
boot of the full image; a blank `0xFFFF` EEPROM likewise ends at `0x0909`, which
makes the `0x07DF` default path above effectively unreachable after reset.

### Where the marker is consumed

The delay-screen epilogue `0x0CBC..0x0D14` treats it as a validity window:

```
B = [0x0549]                      ; = eeprom_read_word(0x0004) latched at 0x20A0
if (B >= 2318 || B + 48 < 2063) -> win1 = 1   ; 0x0D0E: detection disabled
```

so the accepted window is `2015 <= B <= 2315`. FULL (2312) and DEMO (2018) are
both inside it. The clone reproduces the three writes (since `cf91662`) and the
EEPROM image is byte-identical to the oracle for both shipped EEPROMs; the
`win1` guard itself is **not yet implemented** in the clone (see
`final6/RESUME_FA.md`, step 9.3a-7).
