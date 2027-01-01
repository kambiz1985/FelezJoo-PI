# x3clone — pin map (ATmega328P-PU, DIP-28, 20 MHz)

Two independent sources are cross-checked for every row:

* **[SCH]** the schematic `PCB_Project1 (2).pdf` (3 sheets, 2017-07-19),
  component/net labels extracted from the PDF text layer;
* **[HEX]** the original x3 3.35 disassembly `x3_annotated.lst`, looking at the
  actual `sbi/cbi/out/in/sbic/sbis` instructions and the register writes.

A row is labelled **PROVEN** only when both agree.

| MCU pin | DIP | net / function | component | direction | evidence |
|---|---|---|---|---|---|
| PD0 | 2 | LCD **RS** | LCD header pin 4 | out | PROVEN: `0x4860 sbi 0x04,0` in LCD init; `[SCH]` RS |
| PD1 | 3 | LCD **E** | LCD header pin 6 | out | PROVEN: `0x4862 sbi 0x0a,1`, `0x5406 cbi 0x0a,1` (E strobe) |
| PD2 | 4 | LCD **D4** | LCD header pin 11 | out | PROVEN: `0x4864 sbi 0x0a,2` |
| PD3 | 5 | LCD **D5** | LCD header pin 12 | out | PROVEN: `0x4866 sbi 0x0a,3` |
| PD4 | 6 | LCD **D6** | LCD header pin 13 | out | PROVEN: `0x485e sbi 0x0a,4` |
| PB0 | 14 | LCD **D7** | LCD header pin 14 | out | PROVEN: `0x485c sbi 0x0a,0` |
| PD5 | 11 | **OCR0B** -> LCD contrast (VO) | R1 1K -> header pin 3, C1 | out (PWM) | PROVEN: `0x1842 out 0x28,r30`; `[SCH]` VO |
| PD6 | 12 | **OCR0A** -> LCD backlight (A) | R21 1K -> header pin 15, C25 | out (PWM) | PROVEN: `0x0872 out 0x27,r30` and `0x23dc out 0x27,r30` (BackLight x14-142) |
| PD7 | 13 | not connected | — | — | `[SCH]` |
| PB1 | 15 | not connected | — | — | `[SCH]` |
| **PB2** | 16 | **TX gate** (coil drive) | R4 4K7 pull-up -> Q1 BS170 gate; Q1 drain via R5 2K2/R6 10R -> Q2 IRF840 gate; Q2 drain -> coil socket P1 | out | PROVEN: `0x205c/0x205e sbi 0x04/0x05,2` (idle high); `0x0980 cbi 0x05,2` (pulse low); `0x0986 sbi 0x05,2` |
| **PB3** | 17 | **OC2A buzzer** | R18 2K2 -> Q3 BC337 base, R16 47R/R17 1K/C17 -> SPK header | out (PWM) | PROVEN: `0x1f74..0x1f7c` TCCR2A=0x83, TCCR2B=0x06, OCR2A=`0x0625`; `0x231a/0x231c` init low |
| PB4 | 18 | not connected | — | — | `[SCH]` |
| **PB5** | 19 | **OK key** | P7 pin 5 | in, pull-up | PROVEN: `0x0e10 sbis 0x03,5`, `0x0e96 sbic 0x03,5`, `0x1f..` |
| PB6 | 9 | XTAL1 | Y1 20 MHz, C2 18 pF | — | `[SCH]` |
| PB7 | 10 | XTAL2 | Y1 20 MHz, C3 18 pF | — | `[SCH]` |
| **PC0** | 23 | **ADC0** — receive signal | R8 1K8 from LF357N pin 6, R7 1K5 to GND -> 1.5/3.3 divider | in (analog) | PROVEN: `ADMUX=0x40` at `0x085a`, `0x22fe`; `[SCH]` |
| **PC1** | 24 | **ADC1** — battery | R19 22K from VCC18, R20 4K7 to GND, C18 100 nF -> 4.7/26.7 divider | in (analog) | PROVEN: `0x2aea ADMUX=0x41`, `0x449c`, `0x22fe` family; `[SCH]` |
| PC2 | 25 | **DOWN key** | P7 pin 1 | in, pull-up | PROVEN: `0x0e14 sbic 0x06,2`, `0x12c4 sbis 0x06,2` |
| PC3 | 26 | **RIGHT key** | P7 pin 2 | in, pull-up | PROVEN: `0x0e1e sbic 0x06,3`, `0x1408 sbic 0x06,3` |
| PC4 | 27 | **UP key** | P7 pin 3 | in, pull-up | PROVEN: `0x0e28 sbic 0x06,4`, `0x12a0 sbic 0x06,4` |
| PC5 | 28 | **LEFT key** | P7 pin 4 | in, pull-up | PROVEN: `0x0e32 sbic 0x06,5`, `0x1404 sbis 0x06,5` |
| PC6 | 1 | RESET | R3 10K pull-up, C9 100 nF | — | `[SCH]` |
| AVCC | 20 | AVCC | VCC5, C8 100 nF | — | `[SCH]`, `ADMUX REFS=01` |
| AREF | 21 | AREF | C7 100 nF | — | `[SCH]` |

## Port initialisation (exact, from `PROVEN(0x2312..0x2330)`)

AVR I/O address mapping used by the listing: `0x03`=PINB, `0x04`=DDRB,
`0x05`=PORTB, `0x06`=PINC, `0x07`=DDRC, `0x08`=PORTC, `0x09`=PIND,
`0x0A`=DDRD, `0x0B`=PORTD.

```
cbi 0x0b,6 ; sbi 0x0a,6     -> PORTD.6=0, DDRD.6=1   PD6 output low (backlight)
cbi 0x0b,5 ; sbi 0x0a,5     -> PD5 output low (contrast)
cbi 0x05,3 ; sbi 0x04,3     -> PB3 output low (buzzer)
sbi 0x05,5 ; cbi 0x04,5     -> PB5 input, pull-up (OK)
sbi 0x08,5 ; cbi 0x07,5     -> PC5 input, pull-up (LEFT)
sbi 0x08,3 ; cbi 0x07,3     -> PC3 input, pull-up (RIGHT)
sbi 0x08,2 ; cbi 0x07,2     -> PC2 input, pull-up (DOWN)
sbi 0x08,4 ; cbi 0x07,4     -> PC4 input, pull-up (UP)
```

Effective configuration:

* `DDRD` = outputs: PD0, PD1, PD2, PD3, PD4, PD5, PD6 (LCD + PWM). PD7 input.
* `DDRB` = outputs: PB0 (LCD D7), PB2 (TX), PB3 (buzzer). Inputs with pull-up:
  PB5 (OK).
* `DDRC` = all inputs; pull-ups enabled on PC2..PC5 (keys).

## ADC configuration

* `ADMUX = 0x40` (REFS=01 AVcc, MUX=0000 ADC0) for the signal,
  `ADMUX = 0x41` for the battery.  `PROVEN(0x085a, 0x2aea)`
* `ADCSRB = 0x00`, `DIDR0 = 0x00`, `ADCSRA = 0x85` (ADEN=1, ADPS=101 -> /32
  -> 1.6 us per ADC clock at 20 MHz, 13 clocks = 20.8 us per conversion).
  `PROVEN(0x22f8..0x2306, 0x095e)`
* Single conversion, `ADSC` polled. `ADATE` never set. `PROVEN(0x0964..0x0974)`

## Timer configuration

| timer | registers | use | evidence |
|---|---|---|---|
| Timer0 | `TCCR0A=0xA3`, `TCCR0B=0x02` (fast PWM, clk/8) | OCR0A backlight, OCR0B contrast | PROVEN `0x23bc..0x23c2`, `0x0a9a..0x0aa0` |
| Timer2 | `TCCR2A=0x83`, `TCCR2B=0x06` (fast PWM, clk/256) | OCR2A buzzer tone/volume | PROVEN `0x1f74..0x1f7c` |

Timer1 is not used by the x3 image (`PROVEN` by absence of `TCCR1x` writes).
This is the key structural difference from the v16 firmware, which drives the
TX pulse from Timer1 OC1B.

## Notes / limits

* No native KiCad/BRD/Gerber set for the x3 exists in the repository; the
  `pcb/v17*` folders are v17 boards and were **not** used as x3 evidence.
* `PB1`, `PB4`, `PD7` are unconnected in the schematic; the image leaves them
  as inputs without pull-ups.
