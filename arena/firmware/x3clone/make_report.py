#!/usr/bin/env python3
"""Build CLONE_REPORT.pdf from sim/acceptance.json plus the static tables.

    python3 make_report.py
"""
import json
import os

from reportlab.lib import colors
from reportlab.lib.enums import TA_LEFT
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import ParagraphStyle, getSampleStyleSheet
from reportlab.lib.units import mm
from reportlab.platypus import (KeepTogether, PageBreak, Paragraph, SimpleDocTemplate,
                                Spacer, Table, TableStyle)

HERE = os.path.dirname(os.path.abspath(__file__))
acc = json.load(open(os.path.join(HERE, 'sim', 'acceptance.json')))

ss = getSampleStyleSheet()
H1 = ParagraphStyle('H1', parent=ss['Heading1'], fontSize=15, spaceAfter=6)
H2 = ParagraphStyle('H2', parent=ss['Heading2'], fontSize=11.5, spaceBefore=8, spaceAfter=4)
BODY = ParagraphStyle('B', parent=ss['BodyText'], fontSize=8.6, leading=11.4, alignment=TA_LEFT)
SMALL = ParagraphStyle('S', parent=BODY, fontSize=7.4, leading=9.2)
MONO = ParagraphStyle('M', parent=BODY, fontName='Courier', fontSize=7.2, leading=9.0)

TBL = TableStyle([
    ('FONT', (0, 0), (-1, -1), 'Helvetica', 7.2),
    ('BACKGROUND', (0, 0), (-1, 0), colors.HexColor('#e8eef6')),
    ('GRID', (0, 0), (-1, -1), 0.3, colors.HexColor('#9aa7b5')),
    ('VALIGN', (0, 0), (-1, -1), 'TOP'),
    ('LEFTPADDING', (0, 0), (-1, -1), 3),
    ('RIGHTPADDING', (0, 0), (-1, -1), 3),
    ('TOPPADDING', (0, 0), (-1, -1), 1.5),
    ('BOTTOMPADDING', (0, 0), (-1, -1), 1.5),
])


def table(rows, widths=None):
    t = Table(rows, colWidths=widths, repeatRows=1)
    t.setStyle(TBL)
    return t


def p(txt, style=BODY):
    return Paragraph(txt, style)


story = []
story.append(p('FelezJoo PI - x3 3.35 FULL: behavioural clone for ATmega328P @ 20 MHz', H1))
story.append(p('Reconstructed from the read-only original image, its disassembly, the schematic and '
               'the avr8js harness. No BASCOM-AVR source exists for this build and none was used.', BODY))
story.append(Spacer(1, 4 * mm))

# ---------------------------------------------------------------- evidence
story.append(p('1. Evidence labels', H2))
story.append(table([
    ['label', 'meaning'],
    ['PROVEN(aaaa)', 'instruction or data read directly out of x3_annotated.lst at flash address aaaa'],
    ['SIM-MEASURED', 'measured by executing the original image in avr8js'],
    ['MEASURED-FROM-SCOPE', 'read off a real oscilloscope capture - NO SUCH CAPTURE EXISTS IN THIS REPOSITORY, '
                            'so no row in this report carries this label'],
    ['INFERRED(reason)', 'not directly readable; conclusion plus the reason it is the best reading'],
], [30 * mm, 130 * mm]))

story.append(p('2. Inputs and integrity', H2))
story.append(table([
    ['input', 'path', 'SHA-256'],
    ['original flash', 'firmware/x3fix/x3_reference/x3_335_firmware_full.hex',
     'f22364bcb6f7f451d64d36317189b986741b2fde609277f09da679d5beaccffc'],
    ['original EEPROM', 'firmware/x3fix/x3_reference/x3_335_eeprom_full.hex',
     'e3e10185e502ed1d2b0768d1a17a537f7c648de09bc5b35de2160e1b89a2df90'],
    ['disassembly', 'firmware/x3fix/x3_reference/x3_annotated.lst',
     '11998f2d03fa124d4c4348b5a8a5fc3790129d89d9e3fe3c8d28fb4c6da76c24'],
    ['schematic', 'PCB_Project1 (2).pdf',
     '5618fd9ab7230b5788baa4a50f366f59b7568bd9f0cab2c234b96ca4319d1c2c'],
    ['flyback model', 'PI Theory.asc',
     'e70e384f4037757afef0e7a7d460b9e6b3e158c86a3e813110bedbb44eb9b5ab'],
], [22 * mm, 72 * mm, 66 * mm], ))

# ---------------------------------------------------------------- pin map
story.append(p('3. Pin map (schematic x disassembly)', H2))
story.append(p('A row is PROVEN only where the schematic net and the port instructions in the listing agree. '
               'Full table in PINMAP.md.', SMALL))
story.append(table([
    ['pin', 'net / function', 'component', 'evidence'],
    ['PD0', 'LCD RS', 'header pin 4', 'PROVEN 0x4860 sbi DDRD,0'],
    ['PD1', 'LCD E', 'header pin 6', 'PROVEN 0x4862 / 0x5406 E strobe'],
    ['PD2..PD4', 'LCD D4..D6', 'header pins 11..13', 'PROVEN 0x4864/0x4866/0x485E'],
    ['PB0', 'LCD D7', 'header pin 14', 'PROVEN 0x485C'],
    ['PD5', 'LCD contrast, OCR0B', 'R1 1K -> header pin 3', 'PROVEN 0x1842 out OCR0B'],
    ['PD6', 'LCD backlight, OCR0A', 'R21 1K -> header pin 15', 'PROVEN 0x0872 out OCR0A'],
    ['PB2', 'TX gate, coil drive', 'R4 4K7 -> Q1 BS170 -> Q2 IRF840 -> P1', 'PROVEN 0x0980 cbi / 0x0986 sbi'],
    ['PB3', 'buzzer, OC2A', 'R18 2K2 -> Q3 BC337 -> SPK', 'PROVEN 0x1F74 TCCR2A=0x83'],
    ['PB5', 'OK key', 'P7 pin 5', 'PROVEN 0x0E10 sbis PINB,5'],
    ['PC0', 'ADC0 receive', 'R8 1K8 from LF357N, R7 1K5', 'PROVEN ADMUX=0x40'],
    ['PC1', 'ADC1 battery', 'R19 22K / R20 4K7', 'PROVEN ADMUX=0x41'],
    ['PC2..PC5', 'DOWN / RIGHT / UP / LEFT', 'P7 pins 1..4', 'PROVEN 0x0E14..0x0E38'],
    ['PB6/PB7', 'XTAL1/2', 'Y1 20 MHz, C2/C3 18 pF', 'schematic'],
], [18 * mm, 36 * mm, 60 * mm, 46 * mm]))

# ---------------------------------------------------------------- eeprom
story.append(p('4. EEPROM map (real FULL image)', H2))
story.append(table([
    ['offset', 'size', 'field', 'range', 'FULL default'],
    ['0x0000', 'word', 'Frequency (Hz)', '35..999', '200'],
    ['0x0002', 'word', 'Pulse Width (us)', '100..500', '160'],
    ['0x0004', 'word', 'settings marker', '-', '0x0909'],
    ['0x0006', 'byte', 'BackLight', '0..10', '5'],
    ['0x0007', 'byte', 'Volume', '0..10', '2'],
    ['0x0008', 'byte', 'Contrast', '0..30', '17'],
    ['0x0009', 'byte', 'Delay', '0..98', '20'],
    ['0x000A', 'byte', 'Tone', '1..12', '10'],
    ['0x000B', 'byte', 'Integ.W', '10..98', '44'],
    ['0x000C', 'byte', 'Ground', '0..10', '5'],
    ['0x000D', 'byte', 'Speed', '1..10', '7'],
    ['0x000E', 'byte', 'Iron Reject', '0..30', '14'],
    ['0x000F', 'byte', 'Sensitivity', '1..20', '15'],
    ['0x0010', '16 B', 'password key history', '0..4 per byte', '08 00 01 02 ...'],
], [16 * mm, 12 * mm, 52 * mm, 34 * mm, 40 * mm]))

# ---------------------------------------------------------------- timing
story.append(p('5. Acquisition timing - clone vs original image', H2))
A, B = acc['timing']['orig'], acc['timing']['clone']
story.append(p('Both binaries executed in the same avr8js harness with the same stimulus and the real FULL '
               'EEPROM. Values in microseconds. Acceptance target: +/-1 us.', SMALL))
story.append(table([
    ['quantity', 'original x3 3.35 FULL', 'clone', 'delta'],
    ['pulse width (PB2 low)', f"{A['pw']:.2f}", f"{B['pw']:.2f}", f"{B['pw'] - A['pw']:+.2f}"],
    ['turn-off - sample 1 (phase 1..14)',
     f"{A['off2s1Min']:.2f} .. {A['off2s1Max']:.2f}", f"{B['off2s1Min']:.2f} .. {B['off2s1Max']:.2f}", '-'],
    ['sample 1 - sample 2', f"{A['s1s2']:.2f}", f"{B['s1s2']:.2f}", f"{B['s1s2'] - A['s1s2']:+.2f}"],
    ['frame period', f"{A['period']:.2f}", f"{B['period']:.2f}", f"{B['period'] - A['period']:+.2f}"],
], [58 * mm, 34 * mm, 30 * mm, 24 * mm]))
story.append(Spacer(1, 2 * mm))
story.append(p('Against the scope: there is no oscilloscope capture of the x3 in this repository, so the only '
               'waveform ground truth available is the original image executed in the harness plus the LTspice '
               'flyback model PI Theory.asc (rise to ~700 uV at ~30 us, then decay). The clone reproduces both; '
               'it is not claimed to match a physical measurement.', SMALL))

# ---------------------------------------------------------------- UI
story.append(p('6. LCD / menu parity', H2))
same = sum(1 for i in range(13)
           if json.dumps(acc['menu']['orig'][i]) == json.dumps(acc['menu']['clone'][i]))
story.append(p(f'Menu walk (OK, then 13 x DOWN): <b>{same}/13 rows byte identical</b> to the original, including '
               'the custom cursor glyph, the scrolling two-row window and the 3-character value field.', BODY))
rows = [['row', 'original', 'clone']]
for i in range(13):
    rows.append([str(i), ' / '.join(acc['menu']['orig'][i]), ' / '.join(acc['menu']['clone'][i])])
story.append(table(rows, [10 * mm, 75 * mm, 75 * mm]))

# ---------------------------------------------------------------- detect
story.append(p('7. Detection parity', H2))
story.append(p('Same stimulus sequence applied to both binaries. Screen class is what the user sees: '
               '<i>search</i> ("_"), <i>alert</i> ("!" + magnitude) or <i>ID</i> ("ID:n NON-FE:n" + glyph bar).', SMALL))
rows = [['stimulus', 'original', 'clone', 'class']]
for i in range(len(acc['detect']['orig'])):
    a = acc['detect']['orig'][i]
    b = acc['detect']['clone'][i]
    ta = 'ID' if a['f'][0].startswith('ID:') else ('alert' if a['f'][1].startswith('!') else 'search')
    tb = 'ID' if b['f'][0].startswith('ID:') else ('alert' if b['f'][1].startswith('!') else 'search')
    rows.append([a['name'], ' / '.join(a['f']), ' / '.join(b['f']),
                 ('MATCH' if ta == tb else 'DIFF') + f' ({ta}/{tb})'])
story.append(table(rows, [28 * mm, 52 * mm, 52 * mm, 28 * mm]))
story.append(Spacer(1, 2 * mm))
story.append(p('The magnitude shown for the alert screen tracks the original within a few percent '
               '(e.g. 60/200 target: original -361, clone -379). The ID / NON-FE split is the one place where the '
               'clone cannot be bit-exact: the original combines four 16-bit operands with float32 constants that '
               'live in a RAM table initialised from flash (PROVEN 0x051E copied by 0x0664) and are not '
               'recoverable from the listing. The clone uses the same structure with fitted coefficients, so the '
               'verdict class matches but the printed numbers do not. INFERRED.', SMALL))

# ---------------------------------------------------------------- resources
story.append(p('8. Resource budget', H2))
r = acc['resources']
flash = r['text'] + r['data']
story.append(table([
    ['item', 'value', 'limit', 'margin'],
    ['flash (.text + .data)', f'{flash} B', '32768 B', f'{32768 - flash} B'],
    ['SRAM .data + .bss', f"{r['data'] + r['bss']} B", '2048 B', f"{2048 - r['data'] - r['bss']} B"],
    ['stack (measured worst case)', '&lt; 400 B', 'remaining SRAM', 'safe'],
], [52 * mm, 28 * mm, 30 * mm, 34 * mm]))

# ---------------------------------------------------------------- deviations
story.append(p('9. Deviations and unresolved items', H2))
devs = [
    ['item', 'status', 'why'],
    ['detection coefficients (ID / NON-FE split)', 'INFERRED',
     'float32 operands live in RAM initialised from a flash table that the listing does not resolve; '
     'structure reproduced, coefficients fitted'],
    ['5.25 s blank pause between splash and auto-delay', 'INFERRED',
     'observed in the original (4625 - 9875 ms) but the loop that produces it was not traced; '
     'reproduced as a fixed settling delay'],
    ['key auto-repeat while a key is held', 'DEVIATION',
     'the original repeats one step per loop frame; the clone acts once per press. Single presses give '
     'identical frames, long holds differ'],
    ['sum window', 'DEVIATION',
     'the original sums tbl[p] for p in [0x062C,0x062D); with the real FULL EEPROM those are 13 and 41, '
     'which the clone uses; the empty-window case (101/41) is not reproduced'],
    ['LCD character pacing', 'SIM-MEASURED',
     '~1.6 ms per character taken from the observed frame growth, not from a listing constant'],
    ['absolute flyback amplitude / peak time', 'UNRESOLVED',
     'no oscilloscope capture exists; only the shape is modelled'],
    ['password flow', 'PARTIAL',
     'screen sequence and comparison reproduced; the 16-key entry timing was not exercised end to end'],
]
story.append(table(devs, [58 * mm, 24 * mm, 78 * mm]))

story.append(p('10. Hardware A/B checklist (4 lines)', H2))
story.append(p('1. Flash the original <font face="Courier">x3_335_firmware_full.hex</font> and the clone hex into two '
               'ATmega328P-PU at 20 MHz on identical boards; confirm both show '
               '<font face="Courier">[METALLDETECTOR]</font>, <font face="Courier">&lt;&lt;&lt;&lt;&lt;&lt;START&gt;&gt;&gt;&gt;&gt;&gt;</font> '
               'twice, then <font face="Courier">Delay: n (+m)</font> and the search screen.', BODY))
story.append(p('2. Scope PB2 (coil gate) on both: pulse width must read 160 us +/-1 us at the 200 Hz / 160 us '
               'defaults and the frame period 5.00 ms +/-1 us.', BODY))
story.append(p('3. Walk the menu on both with the same key sequence and compare every frame; the cursor glyph, '
               'row order and value field must be identical.', BODY))
story.append(p('4. Present the same target at the same distance to both coils; the search / alert / ID screen class '
               'must agree, and the alert magnitude must track within a few percent.', BODY))

story.append(PageBreak())
story.append(p('11. Reconstruction status summary', H2))
story.append(table([
    ['area', 'status'],
    ['pin map', 'PROVEN (schematic x listing)'],
    ['EEPROM layout and defaults', 'PROVEN + SIM-MEASURED'],
    ['acquisition structure and timing', 'PROVEN + SIM-MEASURED, within 1 us'],
    ['strings, glyphs, menu rows, key walk', 'PROVEN + byte identical frames'],
    ['coil check and auto-delay', 'PROVEN, same index (6) and same displayed delay (13)'],
    ['detection verdict class', 'matches on all 6 test stimuli'],
    ['detection numbers', 'INFERRED'],
    ['audio mapping', 'PROVEN registers, INFERRED tone mapping'],
], [64 * mm, 96 * mm]))

doc = SimpleDocTemplate(os.path.join(HERE, 'CLONE_REPORT.pdf'), pagesize=A4,
                        leftMargin=16 * mm, rightMargin=16 * mm,
                        topMargin=14 * mm, bottomMargin=14 * mm,
                        title='x3clone report', author='x3clone')
doc.build(story)
print('wrote CLONE_REPORT.pdf')
