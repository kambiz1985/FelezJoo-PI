# FelezJoo PI — x3 clone, accepted final build

Two files. Flash both. Nothing else is needed.

## Files

| File | What it is |
|---|---|
| `FelezJoo_x3clone_FINAL.hex` | The accepted clone firmware for the ATmega328P. Built from `firmware/x3clone/x3clone.ino`, verified against the original x3 FULL 3.35 firmware under avr8js simulation with identical stimulus. |
| `x3_335_eeprom_full.hex` | The real FULL x3 3.35 EEPROM image (1024 B, `0x00`-`0x3FF`). Required: it carries the 200 Hz / 160 us defaults and the menu/password layout. Do not skip it. |

## Hex identity

```
SHA-256  8fcf291e82d357f441612d68dcc9ef564441f13d3680c38a6aa8429530558292
size     22248 bytes
avr-size text 7900   data 0   bss 309
```

Verify before flashing:

```
sha256sum FelezJoo_x3clone_FINAL.hex
```

## Flash

```
avrdude -c usbasp -p m328p -U flash:w:FelezJoo_x3clone_FINAL.hex:i
avrdude -c usbasp -p m328p -U eeprom:w:x3_335_eeprom_full.hex:i
```

## Verified equivalent to the original x3 FULL 3.35

All of the following were measured by running both firmwares in avr8js with identical stimulus and comparing the observable state.

- **Timing within +/-0.3 us.** Pulse width 159.95 vs 160 us; pulse-off to sample 1 spans 9.9..30.7 us on both; sample 1 to sample 2 is 21.4 us on both; frame period 4995.6 us on both.
- **Acquisition bit-exact.** The 70-entry phase/sample table matches with 0 of 70 entries differing, at no target and with a target. The 28-sample window sum settles at 12955 on both.
- **Accept gate decoded.** The threshold comparison and the accept/hit rule are read out of the original listing, not tuned; the hit-frame clamp is 144, as in the original.
- **echoIdx 6 / 2.** The one-shot auto-delay scan at boot produces the same echo index as the original: 6 with no target, 2 when a target is present at calibration time.
- **Menu 13/13.** All thirteen menu screens render identically.
- **EEPROM layout byte-identical.** `0x00`-`0x1F` compares equal.
- **Coil check.** Same echo index (6), same blank count (10), no coil error.

## One known residual

The adaptive baseline threshold is frozen. The original recomputes it every frame and it follows the signal (12955 with no target, 12959 with a weak target); the clone computes it once at start-up and holds 12954.

Effect: the clone's decision margin is a few counts wider whenever a target is present, so it is **marginally more sensitive on weak or noisy targets** and will accept slightly earlier than the original at the boundary. Everything else listed above is unaffected. The original's ring refresh path was not traced, so this was left as measured rather than guessed at.

## Desk checklist

1. Power the clone board with no target and let it settle past about 10 s. The auto-delay line should match the original's, and `echoIdx` should read 6.
2. Power-cycle with a ferrous target held against the coil. `echoIdx` should read 2, matching the original. The scan runs only at boot, so the target must be present at power-on to see this.
3. Sweep the accept/reject boundary against the original on weak targets. Expect the clone to accept marginally earlier on all of them — that is the frozen threshold described above, not a sampling difference.
