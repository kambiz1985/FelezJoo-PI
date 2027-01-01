# x3clone — EEPROM map (real FULL image)

Source: `firmware/x3fix/x3_reference/x3_335_eeprom_full.hex`, decoded to
`firmware/x3clone/x3_reference/eeprom_x3_335_full.eep` (1024 bytes,
SHA256 `a9c3d64e...06d3a927`). Field meaning was cross-checked two ways:

1. the loader/validator in `PROVEN(0x2052..0x22E0)`;
2. a differential experiment: each menu row was stepped with RIGHT and the
   resulting in-RAM value was read back (`sim/menu_walk.js`).

| offset | size | meaning | range | FULL default | evidence |
|---|---|---|---|---|---|
| `0x0000` | word | **Frequency** (Hz) | 35..999 | `0x00C8` = 200 | PROVEN(0x20F8..0x2106) |
| `0x0002` | word | **Pulse Width** (us) | 100..500 | `0x00A0` = 160 | PROVEN(0x20D4..0x20F6) |
| `0x0004` | word | settings marker | — | `0x0909` | PROVEN(0x2052..0x20A8) |
| `0x0006` | byte | **BackLight** (OCR0A) | 0..10 | 5 | PROVEN(0x2108..0x2116) |
| `0x0007` | byte | **Volume** (OCR2A) | 0..10 | 2 | PROVEN(0x2116..0x2128) |
| `0x0008` | byte | **Contrast** (OCR0B) | 0..30 | 17 | PROVEN(loader) + menu probe |
| `0x0009` | byte | **Delay** | 0..98 | 20 | PROVEN(0x2128..) |
| `0x000A` | byte | **Tone** | 1..12 | 10 | PROVEN |
| `0x000B` | byte | **Integ.W** | 10..98 | 44 | PROVEN |
| `0x000C` | byte | **Ground** | 0..10 | 5 | PROVEN |
| `0x000D` | byte | **Speed** | 1..10 | 7 | PROVEN |
| `0x000E` | byte | **Iron Reject** | 0..30 | 14 | PROVEN |
| `0x000F` | byte | **Sensitivity S** | 1..20 | 15 | PROVEN(0x2052..0x2088) |
| `0x0010` | 16 B | **Password** key history | key codes 0..4 | `08 00 01 02 00…` (invalid → "OFF") | PROVEN(0x0ECA) |
| `0x0020` | 104 B | calibration / reserved block | — | preserved, not used by the clone | observed: never written by the menu |
| `0x0088` | … | unused | — | `0xFF` | observed |
| `0x03E8` | byte | **FULL build marker** = 1 | — | 1 | observed in image |

## Marker logic

`PROVEN(0x2052..0x209C)`:

```
w04 = eeprom_read_word(0x0004)
if (w04 == 0x0000 || w04 == 0xFFFF) and not (35 <= w00 <= 999):
        eeprom_write_word(0x0004, 0x07DF)      # "blank" marker
```

The real FULL image stores `0x0909`; the DEMO image stores a different marker.

## Load-time validation

`PROVEN(0x2052..0x22E0)` rejects out-of-range cells and leaves the previous
value in place. Ranges are listed in the table above; they are identical to the
menu clamp ranges, so the two paths agree.

## Write-back

`PROVEN(0x0FC0)` rewrites every field when the menu is exited. The clone writes
the same bytes at the same offsets, so a menu walk produces a byte-identical
EEPROM image (verified by `sim/eeprom_diff.js`).

## Not touched by the clone

* `0x0010..0x001F` — only written by the password flow.
* `0x0020..0x0087` — never written by the original; the clone preserves it.
* `0x0088..0x03E7`, `0x03E9..0x03FF` — preserved.
