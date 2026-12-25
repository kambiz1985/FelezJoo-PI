#!/usr/bin/env node
/* Regression test for the ATmega328P ADC sample-and-hold model.
 *
 * The original designer, Engineer Hamid, reported that the analog value is
 * captured about 1.5 ADC clocks after ADSC, while the conversion completes
 * after 13 ADC clocks. At F_CPU=20 MHz and ADC prescaler /32 this is:
 *   S/H:  1.5 * 32 = 48 CPU cycles = 2.4 us
 *   done: 13  * 32 = 416 CPU cycles = 20.8 us
 *
 * This test runs the original x3 image in the corrected avr8js harness and
 * locks the event timing so a future refactor cannot silently sample at the
 * conversion-completion instant (the known Proteus-style error).
 */
'use strict';

const assert = require('assert');
const fs = require('fs');
const path = require('path');
const { FelezSim } = require('./felezsim.js');

const HERE = __dirname;
const hex = path.join(HERE, '..', 'x3_reference', 'x3_335_firmware_full.hex');
const symbols = path.join(HERE, 'symbols_x3.json');
const eep = path.join(HERE, '..', '..', 'x3fix', 'x3_reference', 'eeprom_x3_335_full.eep');

const F_CPU = 20_000_000;
const ADC_PRESCALER = 32;
const SH_CYCLES = 1.5 * ADC_PRESCALER;
const CONVERSION_CYCLES = 13 * ADC_PRESCALER;
const CYC_PER_US = F_CPU / 1_000_000;

const sim = new FelezSim({
  hex,
  symbols,
  eeprom: Uint8Array.from(fs.readFileSync(eep)),
  skipDataSeed: true,
});

/* Startup includes auto-delay. Fifteen seconds is deliberately bounded and
 * is the same wall-clock envelope used by existing timing probes. */
sim.advance(15_000);

const starts = sim.adcStarts.filter((e) => e.ch === 0);
const reads = sim.adcReads.filter((e) => e.ch === 0);
assert(starts.length >= 10, `expected ADC0 starts, got ${starts.length}`);
assert(reads.length >= 5, `expected ADC0 reads, got ${reads.length}`);

for (const e of starts.slice(0, 40)) {
  assert.strictEqual(e.shDelay, SH_CYCLES,
    `unexpected S/H delay: ${JSON.stringify(e)}`);
  assert(Math.abs((e.cycle - e.adscCycle) - SH_CYCLES) <= 1,
    `S/H event is not ADSC+48 cycles: ${JSON.stringify(e)}`);
  assert(e.cycle < e.adscCycle + CONVERSION_CYCLES,
    `S/H event was delayed to conversion completion: ${JSON.stringify(e)}`);
}

/* ADCL reads must occur after the 13-clock conversion window. We do not pair
 * every read with a start because the firmware may begin a later conversion
 * while the previous result is being consumed; the event-order invariant is
 * sufficient for this regression. */
const firstStart = starts[0];
const firstReadAfter = reads.find((r) => r.cycle > firstStart.adscCycle);
assert(firstReadAfter, 'no ADC read after first ADC0 start');
assert(firstReadAfter.cycle >= firstStart.adscCycle + CONVERSION_CYCLES,
  `ADC result became readable before 13 ADC clocks: start=${JSON.stringify(firstStart)} read=${JSON.stringify(firstReadAfter)}`);

const shUs = SH_CYCLES / CYC_PER_US;
const doneUs = CONVERSION_CYCLES / CYC_PER_US;
const gapUs = doneUs - shUs;
assert(Math.abs(shUs - 2.4) < 1e-12);
assert(Math.abs(doneUs - 20.8) < 1e-12);
assert(Math.abs(gapUs - 18.4) < 1e-12);

console.log(`ADC S/H regression: PASS (${starts.length} ADC0 starts, ${reads.length} reads)`);
console.log(`  ADSC -> S/H: ${SH_CYCLES} cycles = ${shUs.toFixed(1)} us`);
console.log(`  ADSC -> result: ${CONVERSION_CYCLES} cycles = ${doneUs.toFixed(1)} us`);
console.log(`  S/H -> result: ${gapUs.toFixed(1)} us`);
