# x3 3.35 FULL pin map

The MCU port-bit behavior below is **PROVEN(address)** by the annotated x3
listing. Physical net/component names are taken from the tracked
schematic-derived reference sketch and the referenced schematic PDFs. The
v17 KiCad designs are not evidence for the x3.

| ATmega328P pin | MCU signal | Net / component | Firmware evidence | Status |
|---|---|---|---|---|
| U8-2 | PD0 / Arduino D0 | LCD RS, header P? pin 4 | LCD RS set/clear at `0x4780..0x4786` | **PROVEN(0x4780..0x4786; schematic)** |
| U8-3 | PD1 / Arduino D1 | LCD E, header P? pin 6 | LCD enable set/clear at `0x474E..0x4756` | **PROVEN(0x474E..0x4756; schematic)** |
| U8-4 | PD2 / Arduino D2 | LCD D4, header P? pin 11 | LCD data bit set at `0x471E..0x4722`; direction at `0x485A` | **PROVEN(0x471E..0x4722; schematic)** |
| U8-5 | PD3 / Arduino D3 | LCD D5, header P? pin 12 | LCD data bit set at `0x472A..0x472E`; direction at `0x485C` | **PROVEN(0x472A..0x472E; schematic)** |
| U8-6 | PD4 / Arduino D4 | LCD D6, header P? pin 13 | LCD data bit set at `0x4736..0x473A`; direction at `0x485E` | **PROVEN(0x4736..0x473A; schematic)** |
| U8-14 | PB0 / Arduino D8 | LCD D7, header P? pin 14 | LCD data bit set at `0x4742..0x4746`; direction at `0x4860` | **PROVEN(0x4742..0x4746; schematic)** |
| U8-11 | PD5 / OC0B | LCD contrast PWM, header pin 3 via R1 | Output mode at `0x2316..0x2318`; Timer0 PWM stopped/restored at `0x09B0..0x0AA0` | **PROVEN(0x2316..0x2318; schematic)** |
| U8-12 | PD6 / OC0A | LCD backlight PWM, header pin 15 via R21 | Output mode/toggle at `0x2312..0x2314`, `0x0954..0x095C` | **PROVEN(0x2312..0x2314; schematic)** |
| U8-25 | PC2 / Arduino A2 | DOWN key, P7-1, active low | Pull-up/input at `0x232A..0x232C`; key reads include `0x127A`, `0x12C4` | **PROVEN(0x232A..0x232C; schematic)** |
| U8-26 | PC3 / Arduino A3 | RIGHT key, P7-2, active low | Pull-up/input at `0x2326..0x2328`; reads include `0x0E1E`, `0x1408`, `0x1C02` | **PROVEN(0x2326..0x2328; schematic)** |
| U8-27 | PC4 / Arduino A4 | UP key, P7-3, active low | Pull-up/input at `0x232E..0x2330`; reads include `0x0E28`, `0x129E`, `0x12C8`, `0x1C1C` | **PROVEN(0x232E..0x2330; schematic)** |
| U8-28 | PC5 / Arduino A5 | LEFT key, P7-4, active low | Pull-up/input at `0x2322..0x2324`; reads include `0x0E32`, `0x1404`, `0x1418`, `0x1C5C` | **PROVEN(0x2322..0x2324; schematic)** |
| U8-19 | PB5 / Arduino D13 | OK key, P7-5, active low | Pull-up/input at `0x231E..0x2320`; reads at `0x0E10`, `0x0E96` | **PROVEN(0x231E..0x2320; schematic)** |
| U8-16 | PB2 / Arduino D10 | TX gate -> Q1 BS170 -> Q2 IRF840 -> coil switch | Output idle-high `0x205C..0x205E`; pulse low/high at `0x0980`, `0x0986` | **PROVEN(0x0980, 0x0986; schematic)** |
| U8-17 | PB3 / OC2A / Arduino D11 | Buzzer driver Q3 BC337 and associated resistor/capacitor network | Output direction/initial low `0x231A..0x231C`; Timer2 setup elsewhere | **PROVEN(0x231A..0x231C; schematic)** |
| U8-23 | PC0 / ADC0 | Op-amp U4 output through R8/R7 divider | Acquisition `ADMUX=0x40` at `0x0858..0x085A` | **PROVEN(0x0858..0x085A; schematic)** |
| U8-24 | PC1 / ADC1 | Battery sense divider R19/R20 and C18 | Schematic net is identified; ADC0 acquisition does not select ADC1 | **PROVEN(schematic); INFERRED(firmware use)** |
| U8-9 | PB6 / XTAL1 | 20 MHz crystal Y1 | Schematic crystal connection; target identified in listing header | **PROVEN(schematic)** |
| U8-10 | PB7 / XTAL2 | 20 MHz crystal Y1 | Schematic crystal connection; target identified in listing header | **PROVEN(schematic)** |

## ADC channels

| Channel | Pin | Connected signal | Status |
|---|---|---|---|
| ADC0 | PC0 / U8-23 | op-amp signal output with input divider | **PROVEN(0x0858..0x085A; schematic)** |
| ADC1 | PC1 / U8-24 | battery divider | **PROVEN(schematic); INFERRED(actual runtime use)** |
| ADC2..ADC5 | PC2..PC5 | These pins are configured as active-low key inputs; no analog acquisition use is established | **PROVEN(0x2322..0x2330)** |
| ADC6..ADC7 | Not present on the schematic's ATmega328-PU DIP package | No connection on this board package | **PROVEN(schematic/package)** |

`0x0858..0x0A96` is the acquisition path and only selects ADC0. Do not infer
that ADC1 is read during each acquisition phase. The schematic-derived
reference records `ADMUX=0x41` for ADC1, but this phase has not located and
verified every caller that may select it.

## Evidence notes

- The original listing uses raw AVR I/O addresses: PINB `0x03`, DDRB `0x04`,
  PORTB `0x05`; PINC `0x06`, DDRC `0x07`, PORTC `0x08`; PIND `0x09`, DDRD
  `0x0A`, PORTD `0x0B`.
- The key-read routine also references PB5 and PC2..PC5 at
  `0x0E10..0x0E32`, `0x0E96`, `0x127A..0x12C8`, and `0x1404..0x1418`.
- LCD wiring and component names are transcribed from the schematic-derived
  tracked reference `felezjoo_v3_35_schematic_exact.ino`; its documented
  source is the `PCB_Project1` schematic/netlist. No x3 native PCB/netlist
  export was found, so board-layout-specific claims remain out of scope.
