# x3 3.35 FULL LCD, menu, keys, and audio evidence

## Display hardware and image strings

- **PROVEN(0x4716..0x47A8; schematic)**: LCD data, RS, and enable are
  bit-banged; the schematic-derived pin map identifies a 16x2, 4-bit LCD with
  RW tied low. See `PINMAP.md`.
- **PROVEN(flash 0x0004..0x004B)**: custom character bitmaps are stored in the
  image.
- **PROVEN(flash data; read-only reference sketch)**: image contains
  `" METALLDETECTOR0"`, `"   FULL v3.35   "`, `" Hamid ( IRAN ) "`,
  `"  Designed By:  "`, `"[METALDETECTOR]"`, and `"<<<<<<START>>>>>>"`.
- **PROVEN(flash data; read-only reference sketch)**: menu text strings are
  `"Frequency      "`, `"Pulse Width    "`, `"Delay          "`,
  `"Integ.W        "`, `"Ground         "`, `"Speed          "`,
  `"Iron Reject    "`, `"BackLight      "`, `"Contrast       "`,
  `"Volume         "`, `"Tone           "`, `"Password       "`, and
  `"About          "`.

The exact full sequence of LCD frames, dynamic values, cursor positions, and
refresh timing has not yet been verified against a booted original FULL unit.
The image strings establish that text is present, not when each string is
displayed.

## Keys

| Key | MCU input | Active state | Status |
|---|---|---|---|
| DOWN | PC2 | Low | **PROVEN(0x232A..0x232C; schematic)** |
| RIGHT | PC3 | Low | **PROVEN(0x2326..0x2328; schematic)** |
| UP | PC4 | Low | **PROVEN(0x232E..0x2330; schematic)** |
| LEFT | PC5 | Low | **PROVEN(0x2322..0x2324; schematic)** |
| OK | PB5 | Low | **PROVEN(0x231E..0x2320; schematic)** |

**UNKNOWN**: debounce intervals, short/long press thresholds, key combinations,
navigation wraparound, edit/save semantics, and the precise key-walk sequence
for an identical-frame test.

## Menu names and EEPROM associations

The 13 menu labels above are **PROVEN(image strings)**. Their associations to
EEPROM cells and exact value ranges are **UNKNOWN** except where the original
loader is directly visible: EEPROM word `0x0000` is frequency (35..999) and
word `0x0002` is pulse width (100..500), **PROVEN(0x104A..0x106D)**. See
`ARCHITECTURE.md` for the FULL image defaults and remaining raw EEPROM data.
Do not treat guessed settings in v16 code as x3 menu behavior.

## Audio

- **PROVEN(0x231A..0x231C)**: PB3 is configured as an output and initialized
  low.
- **PROVEN(Timer2 control writes in the listing)**: the firmware configures
  Timer2 waveform modes.
- **INFERRED(schematic-derived reference)**: PB3/OC2A drives the buzzer
  transistor stage.
- **UNKNOWN**: menu-to-tone mapping, note/frequency lookup, volume mapping,
  detection-to-audio mapping, and original-device audio waveform. No scope
  capture is available.

## Clone comparison status

No original FULL-image LCD/key-walk or audio trace is available in the
repository. Identical LCD frames and same accept/reject key behavior are
therefore **NOT VERIFIED**; a string table alone cannot establish behavioral
equivalence.
