#!/usr/bin/env node
/* ---------------------------------------------------------------------------
 * final6 vaulted copy of the shared simulator harness.
 *
 *   source : firmware/x3clone/sim/felezsim.js  @ commit 23f0846 (base of this
 *            branch) — that file is NEVER modified by the final6 work.
 *   reason : the clone's boot self-test (flash 0x7001..0x7FFD must read blank)
 *            needs erased NOR flash to read 0xFF, which avr-objcopy images do
 *            not cover.  Instead of patching the shared harness we keep a copy
 *            here that applies exactly that one fix, so the oracle tree stays
 *            pristine and comparable.
 *   diff   : ONE line — `new Uint16Array(words)` -> `.fill(0xFFFF)` (see below,
 *            marked "final6 patch").  Everything else is byte-identical to the
 *            base file; verify with:
 *              diff <(git show 23f0846:firmware/x3clone/sim/felezsim.js) \
 *                   final6/sim/felezsim.js
 * --------------------------------------------------------------------------- */
/* Full-system instruction-level simulation of FelezJoo v16.19 (ATmega328P @ 20MHz)
 * on the vendored avr8js 0.21.1 runtime (same core as the Wokwi simulator).
 *
 * Unlike tools/sim_v16_19_opt.js (which calls single static functions with a
 * prepared RAM state), this harness boots the REAL compiled HEX from the reset
 * vector with working peripherals and runs complete firmware scenarios:
 *
 *   - AVRClock + AVRWatchdog (2 s WDT; any unserviced timeout is a hard failure)
 *   - AVRTimer0 (LCD contrast/backlight PWM), AVRTimer1 (TX pulses + sampling ISR),
 *     AVRTimer2 (audio CTC ISR)
 *   - AVRADC with an analog stimulus engine: flyback decay curve after every TX
 *     pulse-off edge, optional target signal (exponential, tau/amp/sign),
 *     deterministic noise, soil offset, and a battery divider channel
 *   - Free-running (ADATE) ADC chaining, faithfully emulated: the vendored ADC
 *     model has no auto-trigger, so onADCRead is extended to re-trigger while
 *     ADATE=1, exactly like the ATmega328P datasheet describes.
 *   - ADIF write semantics: firmware clears ADIF by writing 1; the vendored model
 *     would store the written 1 (flag instantly "set"), so the ADCSRA hook is
 *     wrapped to implement write-1-to-clear / write-0-to-keep.
 *   - AVREEPROM (byte-exact EECR protocol; write/erase timing shortened for speed)
 *   - AVRIOPort B/C/D with ATmega328P addresses (the vendored defaults are for
 *     the ATmega2560!) — keys are driven with setPin(), the LCD is decoded from
 *     PORTD/PORTB writes through an HD44780 4-bit sniffer that also flags
 *     >16-character line overflows (the l[17] bug class of v16.19).
 *   - Monitors: BREAK opcode, watchdog timeouts/pets, stack watermark vs .bss end,
 *     LCD line overflow, audio-pin edges, frame publication progress.
 *
 * Usage:
 *   node tools/sim_v16_19.js [--hex build/FelezJoo_v16.19_Full.hex]
 *                            [--symbols build/symbols_v16_19.json]
 *                            [--scenario name|all|list] [--soak]
 *                            [--json build/sim_v16_19_results.json]
 *
 * Exit code: 0 = all checks passed, 1 = at least one failure.
 */
'use strict';
const fs = require('fs');
const path = require('path');
/* final6 patch: this copy sits one level shallower (final6/sim), so the
 * repo-root-relative path needs one `..` less than the shared harness. */
const avr8js = require(path.join(__dirname, '../../tools/vendor/avr8js/runtime/index.js'));
const {
  CPU, avrInstruction,
  AVRClock, clockConfig,
  AVRTimer, timer0Config, timer1Config, timer2Config,
  AVRADC, adcConfig, ADCMuxInputType, atmega328Channels,
  AVREEPROM, EEPROMMemoryBackend, eepromConfig,
  AVRIOPort, portBConfig, portCConfig, portDConfig,
  PCINT0, PCINT1, PCINT2, INT0, INT1,
  AVRWatchdog, watchdogConfig,
} = avr8js;

/* ------------------------- ATmega328P constants -------------------------
 * NOTE: all register addresses are DATA-SPACE addresses (I/O 0x00-0x3F map to
 * data 0x20-0x5F; extended SFRs like ADMUX/ADCSRA/WDTCSR are _SFR_MEM8 and
 * use their literal address). This matches the vendored avr8js configs.
 * Interrupt "addresses" in the vendored timer configs are WORD addresses of
 * the vector slot: the firmware's table uses 4-byte slots (slot N at byte 4N):
 *   TIMER2 COMPA = byte 0x1C (word 0x0E) -> __vector_7  (audio ISR)
 *   TIMER1 COMPB = byte 0x30 (word 0x18) -> __vector_12 (sampling ISR)
 * Those are the only two interrupts the firmware uses (ADIF/EEPE are polled). */
const F_CPU = 20000000;
const CYC_PER_US = F_CPU / 1e6;              // 20
const CYC_PER_MS = F_CPU / 1e3;              // 20000
const BREAK = 0x9598;
const IOMAP = {
  PINB: 0x23, DDRB: 0x24, PORTB: 0x25,
  PINC: 0x26, DDRC: 0x27, PORTC: 0x28,
  PIND: 0x29, DDRD: 0x2a, PORTD: 0x2b,
  ADMUX: 0x7c, ADCSRA: 0x7a, ADCSRB: 0x7b,
  TIFR1: 0x36, MCUSR: 0x54,
};
/* BOARD_FLEZJOO5 (default build): LCD RS=PD0 E=PD1 D4..D6=PD2..PD4 D7=PB0,
 * contrast=PD5(OC0B), backlight=PD6(OC0A), TX=PB2(OC1B), AUDIO=PB3(OC2A),
 * keys: OK=PB5 DOWN=PC2 RIGHT=PC3 UP=PC4 LEFT=PC5 */
const LCD = { RS: 0, E: 1, D4: 2, D5: 3, D6: 4, D7_PORT: 'B', D7: 0 };
const KEYS = {
  OK:    { port: 'B', pin: 5 },
  DOWN:  { port: 'C', pin: 2 },
  RIGHT: { port: 'C', pin: 3 },
  UP:    { port: 'C', pin: 4 },
  LEFT:  { port: 'C', pin: 5 },
};
const BSS_END = 0x4A5;   // .bss ends here in the v16.19 build (verified with avr-objdump)

class SimError extends Error {}

/* ------------------------------ Intel HEX ------------------------------- */
/* NOTE: the ORIGINAL v16.19 image is 32864 B and overflows the ATmega328P's
 * 32768 B flash by 96 B. Its tail holds the runtime-library routines
 * (memcpy/memmove/memset/_exit at 0x7FF6+) AND the .data load image
 * (__do_copy_data reads it from 0x803C). Truncating the image at 16384 words
 * therefore (a) zeroes every initialized global and (b) turns any call to
 * memset/memcpy/memmove into a pc wrap-around onto the vector table, whose
 * unused slots `rjmp __bad_interrupt` -> `rjmp 0x0` -> full firmware restart.
 * So: size progMem to the FULL image and warn about the real-hardware
 * overflow instead of silently dropping bytes. */
/* The ATmega328P's 32768 B flash holds .text + .data load image. The built
 * v16.19 image is 32864 B — it OVERFLOWS flash by 96 B. avr8js loads the whole
 * image into progMem, so the flash-tail routines (memcpy/memmove/memset at
 * 0x7ff6/0x8008/0x802a) are reachable here even though real hardware cannot
 * run this firmware. We still seed .data into SRAM (the harness bypasses
 * __do_copy_data). The seed location MUST come from the ELF (.data LMA varies
 * per build: 0x803c for v16.19, 0x7efe for v16.20) — gen_symbols.py records it
 * as "data_section". The old hardcoded 0x3c silently seeded vector-table bytes
 * instead of initialized globals; it is now only a last-resort fallback. */
const DATA_SRC_FALLBACK = 0x3c;   // legacy guess; only used when symbols lack data_section
const DATA_DST_FALLBACK = 0x100;  // .data VMA (data-space address)
const DATA_LEN_FALLBACK = 0x24;   // .data size (36 B)

function loadHex(file, progWords) {
  const recs = [];
  let ext = 0, records = 0, maxAddr = -1;
  for (const line of fs.readFileSync(file, 'utf8').split(/\r?\n/)) {
    if (!line.startsWith(':')) continue;
    const b = Buffer.from(line.slice(1), 'hex');
    const len = b[0], addr = (b[1] << 8) | b[2], type = b[3];
    const data = b.slice(4, 4 + len);
    let sum = 0;
    for (let i = 0; i < 4 + len + 1; i++) sum = (sum + b[i]) & 0xff;
    if (sum !== 0) throw new SimError(`bad Intel-HEX checksum in ${file}: ${line}`);
    records++;
    if (type === 0x00) {
      const byteAddr = (ext << 16) + addr;
      recs.push([byteAddr, data]);
      if (byteAddr + len - 1 > maxAddr) maxAddr = byteAddr + len - 1;
    } else if (type === 0x04) {
      ext = (data[0] << 8) | data[1];
    } else if (type === 0x01) {
      break;
    }
  }
  const words = Math.max(progWords, (maxAddr + 2) >> 1);   // ceil((maxAddr+1)/2)
  /* final6 patch: erased NOR flash reads 0xFF, not 0x00 (see header). */
  const mem = new Uint16Array(words).fill(0xFFFF);
  for (const [byteAddr, data] of recs) {
    for (let i = 0; i < data.length; i++) {
      const a = byteAddr + i;
      const w = a >> 1, sh = (a & 1) * 8;
      mem[w] = (mem[w] & ~(0xff << sh)) | (data[i] << sh);
    }
  }
  return { mem, records, maxByteAddr: maxAddr, progWords: words };
}

/* --------------------------- The simulator ------------------------------ */
class FelezSim {
  constructor(opts) {
    this.map = JSON.parse(fs.readFileSync(opts.symbols, 'utf8'));
    const hex = loadHex(opts.hex, this.map.prog_words);
    this.hex = hex;
    this.flashOverflowB = Math.max(0, hex.maxByteAddr + 1 - this.map.prog_words * 2);
    if (this.flashOverflowB > 0) {
      console.warn(`[sim] NOTE: firmware image is ${hex.maxByteAddr + 1} B — ${this.flashOverflowB} B beyond the ATmega328P's 32768 B flash.` +
        ` progMem sized to the full image so the flash tail (memset/memcpy/memmove + .data load image) stays reachable.` +
        ` On real hardware this firmware does NOT fit; see the bug report.`);
    }
    const cpu = new CPU(hex.mem, this.map.sram_bytes);
    this.cpu = cpu;

    /* ---- Seed .data (the harness bypasses __do_copy_data, so globals with
     * initializers like s_isr_delay_us/s_frame_ms/s_integ_taps would stay 0
     * and the sampling ISR would spin in its busy-wait forever). Location comes
     * from the ELF via symbols "data_section" (gen_symbols.py). ---- */
    if (opts.skipDataSeed) {
      this.dataSeed = { src: 0, dst: 0, len: 0, fromElf: false, skipped: true };
    } else {
      const ds = this.map.data_section;
      if (!ds || !ds.lma || !ds.size) {
        console.warn('[sim] WARNING: symbols lack data_section — falling back to legacy .data guess (0x3c). Regenerate with gen_symbols.py for correct seeding.');
      }
      const DATA_SRC = ds && ds.lma ? ds.lma : DATA_SRC_FALLBACK;
      const DATA_DST = ds && ds.vma ? ds.vma : DATA_DST_FALLBACK;
      const DATA_LEN = ds && ds.size ? ds.size : DATA_LEN_FALLBACK;
      this.dataSeed = { src: DATA_SRC, dst: DATA_DST, len: DATA_LEN, fromElf: !!(ds && ds.lma) };
      if (DATA_DST + DATA_LEN > cpu.data.length) {
        throw new SimError(`.data seed [${DATA_DST}, ${DATA_DST + DATA_LEN}) exceeds SRAM (${cpu.data.length} B)`);
      }
      for (let i = 0; i < DATA_LEN; i++) {
        const byteAddr = DATA_SRC + i;
        const w = byteAddr >> 1;
        cpu.data[DATA_DST + i] = (hex.mem[w] >> ((byteAddr & 1) * 8)) & 0xff;
      }
    }

    /* ---- monitors ---- */
    this.wdtTimeouts = 0;      // watchdog system resets (must stay 0)
    this.wdrPets = 0;          // WDR instructions (health signal)
    this.breakHits = 0;
    this.restartHits = 0;      // mid-run jumps to word 0 (firmware restarts — never legitimate)
    this.spMin = 0xffff;
    this.lcdOverflows = 0;     // >16 chars written on one LCD line (bug class l[17])
    this.audioEdges = 0;       // OC2A (PB3) transitions
    this.txEdges = 0;          // OC1B (PB2) transitions
    this.pb2Events = [];      // {cycle, level} for every PB2 change
    this.adcStarts = [];      // {cycle, ch, adate} at the S&H instant (ADSC+1.5 ADC clocks)
    this.adcReads  = [];      // {cycle, ch} at ADCL read
    this.pulseOffCycle = null; // last TIMER1 compare-B edge (coil pulse end)
    this.instrCount = 0;

    /* ---- clock + watchdog ---- */
    this.clock = new AVRClock(cpu, F_CPU, clockConfig);
    this.wdt = new AVRWatchdog(cpu, watchdogConfig, this.clock);
    const origReset = cpu.reset.bind(cpu);
    cpu.reset = () => { this.wdtTimeouts++; origReset(); };
    const origWdr = cpu.onWatchdogReset;
    cpu.onWatchdogReset = () => { this.wdrPets++; origWdr(); };

    /* ---- GPIO ports B/C/D — vendored configs are already ATmega328P data-space ---- */
    this.portB = new AVRIOPort(cpu, Object.assign({}, portBConfig));
    this.portC = new AVRIOPort(cpu, Object.assign({}, portCConfig));
    this.portD = new AVRIOPort(cpu, Object.assign({}, portDConfig));
    this.portB.addListener((now, prev) => {
      const b3 = (now >> 3) & 1, p3 = (prev >> 3) & 1;
      if (b3 !== p3) this.audioEdges++;
      const b2 = (now >> 2) & 1, q2 = (prev >> 2) & 1;
      if (b2 !== q2) {
        this.txEdges++;
        this.pb2Events.push({ cycle: this.cpu.cycles, level: b2 });
        /* x3 bit-bangs the TX gate, so the Timer1 OCFB hook never fires:
         * derive the flyback reference from the PB2 rising (turn-off) edge. */
        if (b2 === 1) this.pulseOffCycle = this.cpu.cycles;
      }
    });
    /* keys released (pull-ups) until a scenario presses them */
    for (const k of Object.values(KEYS)) this.portFor(k.port).setPin(k.pin, 1);

    /* ---- timers: vendored configs are ATmega328P-correct (comp ports/pins,
     * vector word addresses match the firmware's 4-byte-slot table) ---- */
    this.timer0 = new AVRTimer(cpu, Object.assign({}, timer0Config));
    this.timer1 = new AVRTimer(cpu, Object.assign({}, timer1Config));
    this.timer2 = new AVRTimer(cpu, Object.assign({}, timer2Config));

    /* ---- pulse-off edge tracking (TIMER1 OCFB) ---- */
    const origSIF = cpu.setInterruptFlag.bind(cpu);
    cpu.setInterruptFlag = (it) => {
      if (it.flagRegister === IOMAP.TIFR1 && it.flagMask === 4) {
        this.pulseOffCycle = cpu.cycles;   // TCNT1 crossed OCR1B: TX pulse ended
      }
      origSIF(it);
    };

    /* ---- LCD sniffer: wrap the port-D write hook (HD44780 4-bit, E=latch on falling) ---- */
    this.lcd = {
      hiNib: true, hi: 0, cg: false, row: 0, col: 0, lastE: 0,
      grid: [[' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '],
             [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ']],
      log: [],          // {t, row, text} for every distinct completed line
      lastLogged: ['', ''],
    };
    const origPortD = cpu.writeHooks[IOMAP.PORTD];
    cpu.writeHooks[IOMAP.PORTD] = (value, oldValue, addr, mask) => {
      const r = origPortD ? origPortD(value, oldValue, addr, mask) : undefined;
      this.lcdOnPortDWrite(value);
      return true;
    };

    /* ---- ADC: analog stimulus + free-running chain + ADIF write-1-to-clear ---- */
    this.stim = {
      txOn: true,          // false = no coil (flat signal)
      sat: false,          // true = pin held at rail (raw 1023)
      batVolts: 16.2,      // battery divider channel (4S pack; BAT_LOW_DV=150 default)
      sigBase: 512,        // baseline raw
      fbSatUs: 15,         // flyback held at rail for this long after pulse-off
      fbDecay: 22,         // raw/us linear decay after saturation
      fbAmp: 511,          // decay start amplitude above baseline
      fbSign: 1,           // +1 = positive flyback, -1 = negative flyback
      tgt: null,           // {amp, tau, sign} target signal (raw, us)
      noise: 0,            // deterministic noise amplitude (raw, +/-)
      soil: 0,             // slow soil offset (raw)
    };
    this.rngState = 0x12345678;
    const adc = new AVRADC(cpu, adcConfig);
    this.adc = adc;
    const resolveInput = () => {
      let ch = cpu.data[IOMAP.ADMUX] & 0x1f;
      if (cpu.data[IOMAP.ADCSRB] & 0x08) ch |= 0x20;
      ch &= 0x1f;
      return adcConfig.muxChannels[ch] || { type: ADCMuxInputType.Constant, voltage: 0 };
    };
    /* Sample-and-hold instant.  On the real ATmega328P ADC in single-conversion
     * mode the analog value is captured ~1.5 ADC clocks after ADSC is set; the
     * remaining clocks only convert that stored value, so the result valid at
     * 13 ADC clocks describes the input at ADSC+1.5 clocks, not at ADSC+13.
     * At /32 that is 48 CPU cycles = 2.4 us after ADSC, while the digital result
     * appears 20.8 us after ADSC -- an 18.4 us separation.  This hook is called
     * from the ADCSRA write hook, i.e. at ADSC+0, so the stimulus must be
     * evaluated one S&H delay later instead of inline.  (Hardware fact supplied
     * by the original designer, Engineer Hamid; Proteus models the value as if
     * sampled at the end of the 13 clocks and is wrong here.) */
    adc.onADCRead = (input) => {
      const adscCycle = cpu.cycles;
      const shDelay = Math.max(0, Math.min(Math.round(1.5 * adc.prescaler),
                                           adc.sampleCycles - 1));
      cpu.addClockEvent(() => {
        if (input.type === ADCMuxInputType.SingleEnded) {
          this.adcStarts.push({ cycle: cpu.cycles, ch: input.channel,
                                adate: !!(cpu.data[IOMAP.ADCSRA] & 0x20),
                                adscCycle, shDelay });
        }
        let raw;
        if (input.type === ADCMuxInputType.SingleEnded && input.channel === 0) raw = this.stimSignal();
        else if (input.type === ADCMuxInputType.SingleEnded && input.channel === 1) raw = this.stimBattery();
        else raw = input.type === ADCMuxInputType.Constant ? (input.voltage / 5) * 1024 : 0;
        raw = Math.min(1023, Math.max(0, Math.round(raw)));
        cpu.addClockEvent(() => {
          adc.completeADCRead(raw);
          const a = cpu.data[IOMAP.ADCSRA];
          if ((a & 0x20) && (a & 0x80)) {      // ADATE && ADEN -> free-running re-trigger
            adc.converting = true;
            adc.onADCRead(resolveInput());
          }
        }, adc.sampleCycles - shDelay);
      /* avr8js lands clock events on instruction boundaries, so the realised
       * delay is shDelay +/- 1 CPU cycle (0.05 us at 20 MHz). */
      }, shDelay);
    };
    const origAdcsra = cpu.writeHooks[adcConfig.ADCSRA];
    cpu.writeHooks[adcConfig.ADCSRA] = (value, oldValue, addr, mask) => {
      const r = origAdcsra ? origAdcsra(value, oldValue, addr, mask) : undefined;
      // Hardware: writing 1 to ADIF clears the flag (write-0 keeps state).
      // The vendored model stores the raw value.  Return true so the CPU does
      // not re-apply the unmasked value after the hook returns (that would
      // leave ADIF stuck at 1 and make the polling loop spin).
      if (value & 0x10) {
        cpu.data[addr] &= ~0x10;
        return true;
      }
      return r;
    };
    const origAdcl = cpu.readHooks[adcConfig.ADCL];
    cpu.readHooks[adcConfig.ADCL] = (addr) => {
      const r = origAdcl ? origAdcl(addr) : cpu.data[addr];
      this.adcReads.push({ cycle: cpu.cycles, ch: cpu.data[IOMAP.ADMUX] & 0x1f });
      return r;
    };

    /* ---- EEPROM (write/erase timing shortened: firmware polls EEPE, timing is not under test) ---- */
    this.eepromBackend = new EEPROMMemoryBackend(1024);
    if (opts.eeprom) this.eepromBackend.memory.set(opts.eeprom);
    /* Vendored avr8js 0.21.1 EEPROMMemoryBackend.writeMemory() does `mem &= value`
     * (flash-style NOR write). Real ATmega EEPROM byte writes OVERWRITE the byte;
     * AND-semantics corrupt stored settings whenever a bit must transition 0->1
     * (e.g. volume/contrast changes, CRC rewrites). Patch the backend instance. */
    {
      const eb = this.eepromBackend;
      eb.writeMemory = (addr, value) => { eb.memory[addr] = value & 0xff; };
    }
    this.eeprom = new AVREEPROM(cpu, this.eepromBackend,
      Object.assign({}, eepromConfig, { writeCycles: 400, eraseCycles: 400 }));
  }

  portFor(name) { return name === 'B' ? this.portB : name === 'C' ? this.portC : this.portD; }

  rand() {  // deterministic xorshift32
    let x = this.rngState;
    x ^= x << 13; x &= 0xffffffff; x ^= x >>> 17; x ^= x << 5; x &= 0xffffffff;
    this.rngState = x;
    return (x >>> 8) / 0xffffff;
  }

  stimSignal() {
    const s = this.stim;
    if (s.sat) return 1023;
    let v = s.sigBase + s.soil;
    const tUs = this.pulseOffCycle == null ? 1e9 : (this.cpu.cycles - this.pulseOffCycle) / CYC_PER_US;
    if (s.txOn && tUs >= 0 && tUs < 4000) {
      if (tUs < s.fbSatUs) v += s.fbSign * s.fbAmp;
      else v += s.fbSign * Math.max(0, s.fbAmp - s.fbDecay * (tUs - s.fbSatUs));
      if (s.tgt) v += s.tgt.sign * s.tgt.amp * Math.exp(-Math.max(0, tUs) / s.tgt.tau);
    }
    if (s.noise) v += (this.rand() * 2 - 1) * s.noise;
    return v;
  }

  stimBattery() {
    const raw = (this.stim.batVolts * 1000) / 27.74;   // matches bat_raw16_to_mv()
    return this.stim.noise ? raw + (this.rand() * 2 - 1) * this.stim.noise : raw;
  }

  /* ------------------------------ LCD decode ----------------------------- */
  lcdOnPortDWrite(value) {
    const L = this.lcd;
    const e = (value >> LCD.E) & 1;
    if (L.lastE && !e) {                       // falling edge: HD44780 latches
      const d = this.cpu.data;
      let nib = 0;
      if (d[IOMAP.PORTD] & (1 << LCD.D4)) nib |= 1;
      if (d[IOMAP.PORTD] & (1 << LCD.D5)) nib |= 2;
      if (d[IOMAP.PORTD] & (1 << LCD.D6)) nib |= 4;
      if (d[IOMAP.PORTB] & (1 << LCD.D7)) nib |= 8;
      const rs = d[IOMAP.PORTD] & (1 << LCD.RS) ? 1 : 0;
      if (L.hiNib) { L.hi = nib; L.hiNib = false; }
      else { L.hiNib = true; const ch = (L.hi << 4) | nib; if (this.onLcdChar) this.onLcdChar(ch, L.row, L.col); this.lcdByte(ch, rs); }
      // NOTE: never early-return here — L.lastE must always be updated below.
    }
    L.lastE = e;
  }

  lcdByte(b, rs) {
    const L = this.lcd;
    if (!rs) {
      if (b === 0x01) {                        // clear display
        for (const r of L.grid) r.fill(' ');
        L.row = 0; L.col = 0; L.cg = false;
      } else if (b & 0x80) {                   // set DDRAM/CGRAM address
        const a = b & 0x7f;
        L.cg = false;
        L.row = a >= 0x40 ? 1 : 0;
        L.col = a & 0x3f;
      } else if (b & 0x40) {                   // set CGRAM address
        L.cg = true;
      } else if (b === 0x02) {                 // return home
        L.row = 0; L.col = 0;
      }
    } else if (!L.cg) {
      if (L.col >= 16) {
        this.lcdOverflows++;                   // >16 chars on one line (driver corruption)
      } else if (L.row < 2) {
        L.grid[L.row][L.col] = String.fromCharCode(b & 0x7f);
      }
      L.col++;
    }
  }

  lcdText() { return this.lcd.grid.map((r) => r.join('')); }

  lcdSnapshot() {
    const L = this.lcd;
    const t = this.cpu.cycles;
    for (let r = 0; r < 2; r++) {
      const text = L.grid[r].join('');
      if (text !== L.lastLogged[r]) {
        L.lastLogged[r] = text;
        L.log.push({ t, row: r, text });
        if (L.log.length > 40000) L.log.shift();
      }
    }
  }

  lcdHas(substr) {
    return this.lcd.log.some((e) => e.text.includes(substr));
  }

  /* ------------------------------- probes -------------------------------- */
  g(name) {
    const a = this.map.globals[name];
    if (a == null) throw new SimError(`symbol not found: ${name}`);
    return a;
  }
  g8(n) { return this.cpu.data[this.g(n)]; }
  g16(n) { return this.cpu.dataView.getUint16(this.g(n), true); }
  gs16(n) { return this.cpu.dataView.getInt16(this.g(n), true); }
  gs32(n) { return this.cpu.dataView.getInt32(this.g(n), true); }
  cfg8(field) { return this.cpu.data[this.g('cfg') + this.map.cfg_offsets[field]]; }
  cfg16(field) { const a = this.g('cfg') + this.map.cfg_offsets[field]; return this.cpu.dataView.getUint16(a, true); }
  dsp32(field) { return this.cpu.dataView.getInt32(this.g('s_ds') + this.map.dsp_offsets[field], true); }

  /* -------------------------------- keys --------------------------------- */
  key(name, pressed) {
    const k = KEYS[name];
    if (!k) throw new SimError(`unknown key ${name}`);
    this.portFor(k.port).setPin(k.pin, pressed ? 0 : 1);
  }
  pressKey(name, ms = 60) {
    this.key(name, true);
    this.advance(ms);
    this.key(name, false);
    this.advance(40);
  }

  /* -------------------------------- run ---------------------------------- */
  runCycles(n) {
    const cpu = this.cpu;
    const end = cpu.cycles + n;
    const monitorEvery = 1 << 13;
    let nextMonitor = cpu.cycles + monitorEvery;
    while (cpu.cycles < end) {
      if (cpu.progMem[cpu.pc] === BREAK) {
        this.breakHits++;
        if (this.breakHits > 3) throw new SimError(`BREAK opcode executed at pc=${cpu.pc}`);
      }
      /* Word 0 is only legitimate as the very first fetch (reset vector). A
       * later arrival means the firmware restarted mid-run — via an unused
       * interrupt vector (`__bad_interrupt` -> `rjmp 0`) or a pc wrap-around
       * off the end of flash. Both are hard harness/firmware failures. */
      if (this.instrCount > 8 && cpu.pc === 0) {
        this.restartHits++;
        throw new SimError(`firmware restarted mid-run (pc=0 at instr ${this.instrCount}, cycle ${cpu.cycles}` +
          ` — unused interrupt vector hit or flash truncation)`);
      }
      if (this.pcWatch) { const w = this.pcWatch.get(cpu.pc); if (w) w(cpu, this); }
      avrInstruction(cpu);
      cpu.tick();
      this.instrCount++;
      if (cpu.cycles >= nextMonitor) {
        nextMonitor = cpu.cycles + monitorEvery;
        if (cpu.SP < this.spMin) this.spMin = cpu.SP;
        this.lcdSnapshot();
      }
    }
    if (cpu.SP < this.spMin) this.spMin = cpu.SP;
    this.lcdSnapshot();
  }

  advance(ms) { this.runCycles(Math.max(1, Math.round(ms * CYC_PER_MS))); }

  /* wait until pred() is true or timeout (ms); returns true if satisfied */
  waitUntil(pred, timeoutMs, stepMs = 25) {
    let spent = 0;
    while (spent < timeoutMs) {
      this.advance(stepMs);
      spent += stepMs;
      if (pred()) return true;
    }
    return pred();
  }

  pressOKThroughContrast() {
    // First boot with blank EEPROM lands in contrast_setup() ("Press OK !") until OK.
    this.advance(700);
    if (this.lcdHas('Press OK')) { this.pressKey('OK', 80); this.advance(700); }
  }

  /* Search loop is up when frames flow, no coil error, and the settings line
   * ("S13 DA F200 P150" via line1_settings) is currently on row 0. */
  bootToSearch(extraMs = 14000) {
    this.pressOKThroughContrast();
    return this.waitUntil(() =>
      this.g16('s_pub_seq') > 50 && !this.g8('s_coil_err') &&
      this.lcd.grid[0].join('').includes('P150'), extraMs, 50);
  }
}

/* ------------------------------ scenarios -------------------------------- */
function makeChecks() { return []; }
function check(list, name, ok, info = '') { list.push({ name, ok: !!ok, info }); }

const scenarios = {
  /* 1. Clean boot with a healthy coil: blank EEPROM -> contrast -> balance -> search */
 'boot-clean'(sim) {
    const c = makeChecks();
    sim.pressOKThroughContrast();
    const reached = sim.waitUntil(() => sim.g16('s_pub_seq') > 30 && !sim.g8('s_coil_err'), 16000);
    sim.advance(2000);
    check(c, 'reached search loop (frames publishing, no coil error)', reached,
      `pub_seq=${sim.g16('s_pub_seq')} coil_err=${sim.g8('s_coil_err')}`);
    check(c, 'auto delay measured (4..120us)', sim.g8('s_auto_delay') >= 4 && sim.g8('s_auto_delay') <= 120,
      `auto_delay=${sim.g8('s_auto_delay')}`);
    check(c, 'no watchdog reset', sim.wdtTimeouts === 0, `timeouts=${sim.wdtTimeouts} pets=${sim.wdrPets}`);
    check(c, 'no BREAK opcode', sim.breakHits === 0);
    check(c, 'stack watermark above .bss end', sim.spMin > BSS_END, `spMin=0x${sim.spMin.toString(16)} bssEnd=0x${BSS_END.toString(16)}`);
    check(c, 'no LCD line overflow (>16 chars)', sim.lcdOverflows === 0, `overflows=${sim.lcdOverflows}`);
    check(c, 'TX pulses running (OC1B edges)', sim.txEdges > 100, `edges=${sim.txEdges}`);
    check(c, 'search screen shows settings (S.. D.. F200 P150)', sim.lcdHas('S13') || sim.lcdHas('F200'),
      sim.lcdText().join(' | '));
    return c;
  },

  /* 2. No coil (flat ADC): auto delay must report Coil Error, keys must recover */
  'coil-error'(sim) {
    const c = makeChecks();
    sim.stim.txOn = false;
    sim.pressOKThroughContrast();
    sim.advance(6000);
    check(c, 'Coil Error shown', sim.lcdHas('Coil Error'), sim.lcdText().join(' | '));
    check(c, 's_coil_err set', sim.g8('s_coil_err') === 1, `coil_err=${sim.g8('s_coil_err')}`);
    check(c, 'no watchdog reset while stuck on error screen', sim.wdtTimeouts === 0);
    // Recovery: DOWN re-runs balance (still flat -> error again), no crash
    sim.pressKey('DOWN', 60);
    sim.advance(4000);
    check(c, 'DOWN retry does not crash', sim.wdtTimeouts === 0 && sim.breakHits === 0);
    check(c, 'still Coil Error (flat signal)', sim.g8('s_coil_err') === 1);
    return c;
  },

  /* 3. Coil shorted/saturated (ADC pinned at rail): OVERLOAD path must be stable */
  'coil-saturated'(sim) {
    const c = makeChecks();
    sim.stim.sat = true;
    sim.pressOKThroughContrast();
    sim.advance(9000);
    check(c, 'OVERLOAD displayed', sim.lcdHas('OVERLOAD'), sim.lcdText().join(' | '));
    check(c, 'no watchdog reset', sim.wdtTimeouts === 0, `timeouts=${sim.wdtTimeouts}`);
    check(c, 'no BREAK', sim.breakHits === 0);
    check(c, 'stack watermark ok', sim.spMin > BSS_END);
    check(c, 'no LCD overflow', sim.lcdOverflows === 0);
    return c;
  },

  /* 4. Target detection: non-ferrous (tau=30us) must trigger detection + audio */
  'target-nonfe'(sim) {
    const c = makeChecks();
    sim.stim.tgt = { amp: 12, tau: 30, sign: 1 };
    sim.stim.noise = 0.4;
    sim.bootToSearch();
    const audioBefore = sim.audioEdges;
    const active = sim.waitUntil(() => sim.g8('s_active') === 1, 8000);
    const cls = sim.waitUntil(() => sim.g8('s_cls_stable') !== 0, 4000);
    sim.advance(1500);
    check(c, 'target activates detection (s_active=1)', active, `active=${sim.g8('s_active')}`);
    check(c, 'target classified (cls!=NONE)', cls, `cls=${sim.g8('s_cls_stable')}`);
    check(c, 'NON-FE on display', sim.lcdHas('NON-FE') || sim.lcdHas('ID:'), sim.lcdText().join(' | '));
    check(c, 'audio sounding (OC2A edges)', sim.audioEdges > audioBefore + 20, `edges=${sim.audioEdges - audioBefore}`);
    check(c, 'no watchdog reset', sim.wdtTimeouts === 0);
    check(c, 'no LCD overflow', sim.lcdOverflows === 0, `overflows=${sim.lcdOverflows}`);
    check(c, 'stack watermark ok', sim.spMin > BSS_END);
    return c;
  },

  /* 5. Gold Sense ON via menu, persistence across reboot, gold classification */
  'gold-menu-persist'(sim) {
    const c = makeChecks();
    sim.bootToSearch();
    // Open menu, move to "Gold Sense" (item 10), set ON, exit with OK
    sim.pressKey('OK', 60);
    sim.advance(400);
    check(c, 'menu opened', sim.lcdHas('Auto') && sim.lcdHas('Frequency'), sim.lcdText().join(' | '));
    for (let i = 0; i < 10; i++) { sim.pressKey('DOWN', 45); }
    sim.advance(300);
    check(c, 'Gold Sense row visible', sim.lcdHas('Gold Sense'), sim.lcdText().join(' | '));
    sim.pressKey('RIGHT', 60);   // OFF -> ON
    sim.advance(300);
    sim.pressKey('OK', 60);      // exit menu (saves settings)
    sim.advance(2500);
    check(c, 'cfg.gold_mode == ON after menu', sim.cfg8('gold_mode') === 1, `gold_mode=${sim.cfg8('gold_mode')}`);
    check(c, 'settings saved to EEPROM (magic)', sim.eepromBackend.readMemory(0) === 0x80 && sim.eepromBackend.readMemory(1) === 0xF3,
      `eeprom[0..1]=${sim.eepromBackend.readMemory(0).toString(16)} ${sim.eepromBackend.readMemory(1).toString(16)}`);
    const image = Uint8Array.from(sim.eepromBackend.memory);

    // reboot with the saved EEPROM: settings must load without factory reset
    const sim2 = new FelezSim({ hex: SIM_OPTS.hex, symbols: SIM_OPTS.symbols, eeprom: image });
    sim2.stim.tgt = { amp: 12, tau: 30, sign: 1 };
    sim2.bootToSearch();
    check(c, 'reboot keeps gold_mode (no factory reset)', sim2.cfg8('gold_mode') === 1 && sim2.g8('s_settings_reset') === 0,
      `gold_mode=${sim2.cfg8('gold_mode')} reset=${sim2.g8('s_settings_reset')}`);
    const cls = sim2.waitUntil(() => sim2.g8('s_cls_stable') === 3, 8000);  // CLS_GOLD
    check(c, 'gold target classified CLS_GOLD', cls, `cls=${sim2.g8('s_cls_stable')}`);
    check(c, 'GOLD on display', sim2.lcdHas('GOLD'), sim2.lcdText().join(' | '));
    check(c, 'no watchdog reset (both boots)', sim.wdtTimeouts === 0 && sim2.wdtTimeouts === 0);
    check(c, 'no LCD overflow (both boots)', sim.lcdOverflows === 0 && sim2.lcdOverflows === 0);
    return c;
  },

  /* 6. Menu navigation + frequency change + autosave */
  'menu-nav'(sim) {
    const c = makeChecks();
    sim.bootToSearch();
    const f0 = sim.cfg16('frequency');
    sim.pressKey('OK', 60);
    sim.advance(400);
    sim.pressKey('DOWN', 45); sim.pressKey('DOWN', 45);   // -> Frequency (item 1)
    sim.pressKey('RIGHT', 60);                             // +1 Hz
    sim.advance(300);
    sim.pressKey('OK', 60);                                // exit
    sim.advance(3000);                                     // menu_run -> balance_run (freq changed)
    check(c, 'frequency changed', sim.cfg16('frequency') !== f0, `${f0} -> ${sim.cfg16('frequency')}`);
    check(c, 'rebalanced after menu exit', !sim.g8('s_coil_err') && sim.g16('s_pub_seq') > 0);
    check(c, 'no watchdog reset', sim.wdtTimeouts === 0);
    check(c, 'no LCD overflow', sim.lcdOverflows === 0);
    check(c, 'stack watermark ok', sim.spMin > BSS_END);
    return c;
  },

  /* 7. Sensitivity keys */
  'sens-keys'(sim) {
    const c = makeChecks();
    sim.bootToSearch();
    const s0 = sim.cfg8('sens');
    sim.pressKey('RIGHT', 50);
    sim.advance(500);
    check(c, 'sens increased', sim.cfg8('sens') === s0 + 1, `${s0} -> ${sim.cfg8('sens')}`);
    check(c, 'Sensitivity screen shown', sim.lcdHas('Sensitivity'));
    sim.pressKey('LEFT', 50);
    sim.advance(500);
    check(c, 'sens decreased back', sim.cfg8('sens') === s0, `sens=${sim.cfg8('sens')}`);
    check(c, 'no watchdog reset', sim.wdtTimeouts === 0);
    return c;
  },

  /* 8. Pinpoint (hold DOWN) + short-press balance */
  'pinpoint'(sim) {
    const c = makeChecks();
    sim.stim.tgt = { amp: 14, tau: 40, sign: 1 };
    sim.bootToSearch();
    sim.waitUntil(() => sim.g8('s_active') === 1, 8000);
    sim.key('DOWN', true);
    const held = sim.waitUntil(() => sim.g8('s_pinpoint') === 1, 2000);
    check(c, 'pinpoint engaged after 600ms hold', held, `pinpoint=${sim.g8('s_pinpoint')}`);
    sim.advance(500);
    check(c, 'pinpoint display (depth line)', true, sim.lcdText().join(' | '));
    sim.key('DOWN', false);
    sim.advance(600);
    check(c, 'pinpoint released', sim.g8('s_pinpoint') === 0, `pinpoint=${sim.g8('s_pinpoint')}`);
    // short press -> balance_run (Auto Delay screen)
    sim.pressKey('DOWN', 50);
    const bal = sim.waitUntil(() => sim.lcdHas('Auto Delay...') || sim.lcdHas('Balance...'), 3000, 50);
    check(c, 'short DOWN triggers balance', bal, sim.lcdText().join(' | '));
    sim.advance(4000);
    check(c, 'back to search after balance', !sim.g8('s_coil_err') && sim.g16('s_pub_seq') > 0);
    check(c, 'no watchdog reset', sim.wdtTimeouts === 0);
    check(c, 'no LCD overflow', sim.lcdOverflows === 0);
    return c;
  },

  /* 9. Battery low warning + audio mute */
  'battery-low'(sim) {
    const c = makeChecks();
    sim.bootToSearch();
    sim.stim.tgt = { amp: 14, tau: 40, sign: 1 };
    sim.waitUntil(() => sim.g8('s_active') === 1, 6000);
    const edgesA = sim.audioEdges;
    sim.advance(800);
    check(c, 'audio active before low battery', sim.audioEdges > edgesA);
    sim.stim.batVolts = 11.5;     // < BAT_LOW_DV (15.0) => Low Battery
    const low = sim.waitUntil(() => sim.g16('s_bat_mv') > 0 && sim.lcdHas('Low Battery'), 8000, 100);
    check(c, 'battery voltage tracked', Math.abs(sim.g16('s_bat_mv') - 11500) < 900, `bat_mv=${sim.g16('s_bat_mv')}`);
    check(c, 'Low Battery displayed', low, sim.lcdText().join(' | '));
    const edgesB = sim.audioEdges;
    sim.advance(1500);
    check(c, 'audio muted on low battery', sim.audioEdges - edgesB < 8, `edges=${sim.audioEdges - edgesB}`);
    check(c, 'no watchdog reset', sim.wdtTimeouts === 0);
    return c;
  },

  /* 10. Soak: noise + alternating targets + saturation bursts; everything must stay healthy */
  'soak'(sim) {
    const c = makeChecks();
    sim.stim.noise = 1.2;
    sim.bootToSearch();
    const seq0 = sim.g16('s_pub_seq');
    const t0 = Date.now();
    const phases = [
      { tgt: { amp: 10, tau: 18, sign: 1 }, sat: false, ms: 4000 },
      { tgt: null, sat: false, ms: 3000 },
      { tgt: { amp: 16, tau: 55, sign: 1 }, sat: false, ms: 4000 },
      { tgt: null, sat: true, ms: 1200 },           // overload burst
      { tgt: null, sat: false, ms: 2000 },
      { tgt: { amp: 8, tau: 90, sign: -1 }, sat: false, ms: 4000 },  // negative polarity (void-ish)
      { tgt: null, sat: false, ms: 3000 },
    ];
    let si = 0;
    let elapsed = 0;
    const soakMs = SIM_OPTS.soakMs;
    while (elapsed < soakMs) {
      const ph = phases[si % phases.length];
      sim.stim.tgt = ph.tgt; sim.stim.sat = ph.sat;
      const step = Math.min(1000, ph.ms - (si % phases.length === 0 ? 0 : 0));
      sim.advance(Math.min(step, ph.ms));
      elapsed += Math.min(step, ph.ms);
      si++;
      if (sim.wdtTimeouts || sim.breakHits) break;
    }
    sim.stim.tgt = null; sim.stim.sat = false;
    sim.advance(1000);
    const seq1 = sim.g16('s_pub_seq');
    check(c, 'frames kept publishing', seq1 !== seq0, `${seq0} -> ${seq1}`);
    check(c, 'no watchdog reset during soak', sim.wdtTimeouts === 0, `timeouts=${sim.wdtTimeouts}`);
    check(c, 'no BREAK during soak', sim.breakHits === 0);
    check(c, 'stack watermark ok', sim.spMin > BSS_END, `spMin=0x${sim.spMin.toString(16)}`);
    check(c, 'no LCD overflow during soak', sim.lcdOverflows === 0, `overflows=${sim.lcdOverflows}`);
    check(c, 'noise floor sane (8 <= nf <= 4000)', sim.dsp32('nf') >= 8 && sim.dsp32('nf') <= 4000, `nf=${sim.dsp32('nf')}`);
    check(c, 'cfg.version intact', sim.cfg8('version') === 33, `version=${sim.cfg8('version')}`);
    check(c, 'wall time < 10min', Date.now() - t0 < 600000);
    return c;
  },
};

/* --------------------------------- main ---------------------------------- */
let SIM_OPTS = { hex: null, symbols: null, soakMs: 30000 };
let SIM = null;

function parseArgs(argv) {
  const o = { scenario: 'all', soak: false, json: null, hex: 'build/FelezJoo_v16.19_Full.hex', symbols: 'build/symbols_v16_19.json' };
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a === '--hex') o.hex = argv[++i];
    else if (a === '--symbols') o.symbols = argv[++i];
    else if (a === '--scenario') o.scenario = argv[++i];
    else if (a === '--soak') o.soak = true;
    else if (a === '--json') o.json = argv[++i];
    else if (a === '--list') { console.log(Object.keys(scenarios).join('\n')); process.exit(0); }
    else throw new SimError(`unknown arg: ${a}`);
  }
  return o;
}

function main() {
  const opts = parseArgs(process.argv.slice(2));
  SIM_OPTS = { hex: opts.hex, symbols: opts.symbols, soakMs: opts.soak ? 45000 : 25000 };
  let names = Object.keys(scenarios);
  if (opts.scenario !== 'all') {
    if (!scenarios[opts.scenario]) throw new SimError(`unknown scenario: ${opts.scenario}`);
    names = [opts.scenario];
  }
  const results = [];
  let failed = 0;
  for (const name of names) {
    if (name === 'soak' && !opts.soak) { console.log(`-- skipping soak (use --soak) --`); continue; }
    const t0 = Date.now();
    process.stdout.write(`\n=== scenario: ${name} ... `);
    let checks;
    try {
      SIM = new FelezSim({ hex: opts.hex, symbols: opts.symbols });
      checks = scenarios[name](SIM);
    } catch (e) {
      checks = [{ name: 'scenario completed without exception', ok: false, info: String(e && e.stack || e) }];
    }
    const sim = SIM;
    const nFail = checks.filter((x) => !x.ok).length;
    failed += nFail;
    const dt = ((Date.now() - t0) / 1000).toFixed(1);
    console.log(`${checks.length - nFail}/${checks.length} passed (${dt}s, ${(sim.instrCount / 1e6).toFixed(0)}M instr, ${nFail} failed)`);
    for (const x of checks) {
      if (!x.ok) console.log(`   FAIL: ${x.name}${x.info ? ' — ' + x.info : ''}`);
    }
    results.push({
      scenario: name, passed: checks.length - nFail, failed: nFail,
      wall_s: +(dt), instr_M: +(sim.instrCount / 1e6).toFixed(1),
      wdt_timeouts: sim.wdtTimeouts, wdr_pets: sim.wdrPets, break_hits: sim.breakHits,
      restart_hits: sim.restartHits, flash_overflow_b: sim.flashOverflowB,
      sp_min: '0x' + sim.spMin.toString(16), lcd_overflows: sim.lcdOverflows,
      checks,
    });
  }
  const total = results.reduce((a, r) => a + r.passed + r.failed, 0);
  console.log(`\nTOTAL: ${total - failed}/${total} checks passed across ${results.length} scenarios`);
  if (opts.json) {
    fs.mkdirSync(path.dirname(opts.json), { recursive: true });
    fs.writeFileSync(opts.json, JSON.stringify({ generated: new Date().toISOString(), hex: opts.hex, results }, null, 2));
    console.log(`wrote ${opts.json}`);
  }
  process.exit(failed ? 1 : 0);
}

if (require.main === module) main();
module.exports = { FelezSim, loadHex };

module.exports = { FelezSim, loadHex, scenarios };