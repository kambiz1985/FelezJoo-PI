#!/usr/bin/env node
/* Instruction-level AVR simulation of FelezJoo v16.19P vs original v16.19.
 *
 * Uses avr8js 0.21.1 (vendored CommonJS runtime under tools/vendor/avr8js/runtime)
 * to execute the REAL compiled HEX on an ATmega328P CPU model: Intel-HEX ->
 * progMem, then each static C function is invoked directly by setting
 * PC/registers/stack and running avrInstruction() until RET.  Cycle counts are
 * exact AVR cycle counts, not host wall time.
 *
 * Output: firmware/v16.19-Opt/sim_results.json
 */
'use strict';
const fs = require('fs');
const path = require('path');
const avr8js = require(path.join(__dirname, 'vendor/avr8js/runtime/index.js'));
const { CPU, avrInstruction } = avr8js;

const ROOT = path.resolve(__dirname, '..');
const OUT = path.join(ROOT, 'firmware/v16.19-Opt');
const BREAK = 0x9598;

const BUILDS = [
  { name: 'baseline_v16.19', hex: 'baseline_v16.19_Full.hex', map: 'symbols_baseline.json', kind: 'baseline' },
  { name: 'v16.19P_Full',     hex: 'FelezJoo_v16.19P_Full.hex',     map: 'symbols_Full.json',     kind: 'opt' },
  { name: 'v16.19P_Demo100',  hex: 'FelezJoo_v16.19P_Demo100.hex',  map: 'symbols_Demo100.json',  kind: 'opt' },
];

/* ------------------------------------------------------------------ helpers */
function loadHex(file, progWords) {
  const mem = new Uint16Array(progWords);
  let ext = 0, records = 0;
  for (const line of fs.readFileSync(file, 'utf8').split(/\r?\n/)) {
    if (!line.startsWith(':')) continue;
    const b = Buffer.from(line.slice(1), 'hex');
    const len = b[0], addr = (b[1] << 8) | b[2], type = b[3];
    const data = b.slice(4, 4 + len), chk = b[4 + len];
    let sum = 0;
    for (let i = 0; i < 4 + len + 1; i++) sum = (sum + b[i]) & 0xff;
    if (sum !== 0) throw new Error(`bad Intel-HEX checksum in ${file}: ${line}`);
    records++;
    if (type === 0x00) {
      const byteAddr = (ext << 16) + addr;
      for (let i = 0; i < len; i++) {
        const a = byteAddr + i;
        if (a >= progWords * 2) continue;
        const w = a >> 1, sh = (a & 1) * 8;
        mem[w] = (mem[w] & ~(0xff << sh)) | (data[i] << sh);
      }
    } else if (type === 0x04) {
      ext = (data[0] << 8) | data[1];
    } else if (type === 0x01) {
      break;
    }
  }
  return { mem, records };
}

function makeCtx(hexPath, map) {
  const { mem, records } = loadHex(hexPath, map.prog_words);
  const cpu = new CPU(mem, map.sram_bytes);
  const ctx = { cpu, map, hexRecords: records, wdr: 0 };
  cpu.onWatchdogReset = () => { ctx.wdr++; };
  cpu.data.fill(0);
  return ctx;
}

function resetCpuState(ctx) {
  const { cpu, map } = ctx;
  cpu.pendingInterrupts.fill(null);
  cpu.nextInterrupt = -1;
  cpu.maxInterrupt = 0;
  cpu.nextClockEvent = null;
  cpu.data[95] = 0;                 // SREG: interrupts disabled
  cpu.SP = map.scratch.stack;
  cpu.cycles = 0;
  ctx.wdr = 0;
}

function callFunction(ctx, name, args = [], maxInstr = 200000) {
  const { cpu, map } = ctx;
  const f = map.functions[name];
  if (!f) throw new Error(`missing function symbol: ${name}`);
  resetCpuState(ctx);
  const ret = map.scratch.sentinel;          // word address inside progMem
  // emulate AVR CALL's stack frame (low byte at SP, high byte at SP-1)
  cpu.data[cpu.SP] = ret & 0xff;
  cpu.data[cpu.SP - 1] = (ret >> 8) & 0xff;
  cpu.SP = (cpu.SP - 2) & 0xffff;
  // AVR-GCC argument registers: r24:r25, r22:r23, r20:r21, ...
  const pairs = [[24, 25], [22, 23], [20, 21], [18, 19], [16, 17], [14, 15], [12, 13], [10, 11]];
  for (const [lo, hi] of pairs) { cpu.data[lo] = 0; cpu.data[hi] = 0; }
  args.forEach((v, i) => {
    const [lo, hi] = pairs[i];
    cpu.data[lo] = v & 0xff;
    cpu.data[hi] = (v >> 8) & 0xff;
  });
  cpu.pc = f.pc;
  let instr = 0;
  while (instr < maxInstr) {
    if (cpu.progMem[cpu.pc] === BREAK) throw new Error(`BREAK opcode in ${name}`);
    avrInstruction(cpu);
    cpu.tick();
    instr++;
    if (cpu.pc === ret) break;
  }
  if (cpu.pc !== ret) throw new Error(`${name} did not return after ${instr} instructions`);
  return { cycles: cpu.cycles, instructions: instr, ret8: cpu.data[24], wdr: ctx.wdr };
}

function bootSmoke(ctx, maxInstr = 100000) {
  const { cpu } = ctx;
  resetCpuState(ctx);
  cpu.pc = 0;
  const seen = new Set();
  for (let i = 0; i < maxInstr; i++) {
    if (cpu.progMem[cpu.pc] === BREAK) throw new Error('BREAK during boot');
    seen.add(cpu.pc);
    avrInstruction(cpu);
    cpu.tick();
  }
  return { instructions: maxInstr, cycles: cpu.cycles, unique_pcs: seen.size, wdr: ctx.wdr };
}

const w8  = (cpu, a, v) => { if (a != null) cpu.data[a] = v & 0xff; };
const w16 = (cpu, a, v) => { if (a != null) cpu.dataView.setUint16(a, v & 0xffff, true); };
const s16 = (cpu, a, v) => { if (a != null) cpu.dataView.setInt16(a, v | 0, true); };
const s32 = (cpu, a, v) => { if (a != null) cpu.dataView.setInt32(a, v | 0, true); };
const r8  = (cpu, a) => cpu.data[a];
const r16 = (cpu, a) => cpu.dataView.getUint16(a, true);
const s16r = (cpu, a) => cpu.dataView.getInt16(a, true);
const s32r = (cpu, a) => cpu.dataView.getInt32(a, true);

function g(map, k) { return map.globals[k] != null ? map.globals[k] : null; }
function sds(map, k) {
  const o = map.dsp_offsets[k];
  return o == null ? null : map.globals.s_ds + o;
}
function bumpAddr(map) {
  return g(map, 's_bump') != null ? g(map, 's_bump') : sds(map, 'bump');
}
function bpPrevAddr(map) {
  return g(map, 's_bp_prev') != null ? g(map, 's_bp_prev') : sds(map, 'bp_prev');
}
function bpNoiseAddr(map) {
  return g(map, 's_bp_noise') != null ? g(map, 's_bp_noise') : sds(map, 'bp_noise');
}

function overrideCfg(cpu, map, ground) {
  const c = map.globals.cfg, o = map.cfg_offsets;
  w8(cpu, c + o.gold_mode, 1);
  w8(cpu, c + o.iron_reject, 14);
  w8(cpu, c + o.soil_reject, 2);
  w8(cpu, c + o.hot_soil, 0);
  w8(cpu, c + o.ns_count, 0);
  w8(cpu, c + o.soil_valid, 0);
  w8(cpu, c + 41, 0); w8(cpu, c + 62, 0); w8(cpu, c + 83, 0);   // gold[].valid
  w8(cpu, c + o.metal_sign, 0);
  w8(cpu, c + o.ground, ground);
  w8(cpu, c + o.speed, 6);
  w8(cpu, c + o.integral, 44);
  w8(cpu, c + o.sens, 13);
  w8(cpu, c + o.delay_us, 0);
}

function applyCommonGlobals(cpu, map, opts = {}) {
  const base = 512, ni = 8;
  // scratch area (above .bss, below stack)
  cpu.data.fill(0, map.scratch.frame, map.scratch.etbuf + 80);
  // DSP state
  for (let i = 0; i < 4; i++) s32(cpu, sds(map, 'base') + i * 4, base << 12);
  s32(cpu, sds(map, 'nf'), 32);
  w8(cpu, sds(map, 'pos'), 0);
  w8(cpu, sds(map, 'fill'), 0);
  for (let i = 0; i < 4; i++) s16(cpu, sds(map, 'gb_k') + i * 2, 0);
  if (sds(map, 'raw') != null) for (let i = 0; i < 4; i++) s32(cpu, sds(map, 'raw') + i * 4, 0);
  if (sds(map, 'lp') != null) for (let i = 0; i < 4; i++) s32(cpu, sds(map, 'lp') + i * 4, 0);
  s16(cpu, bumpAddr(map), 0);
  s16(cpu, bpPrevAddr(map), 0);
  s16(cpu, bpNoiseAddr(map), opts.bpNoise != null ? opts.bpNoise : 0);
  // detection / timing
  w16(cpu, g(map, 's_frame_ms'), 65);
  w8(cpu, g(map, 's_learn'), 0);
  w8(cpu, g(map, 's_pol'), 0);
  w8(cpu, g(map, 's_pinpoint'), 0);
  w8(cpu, g(map, 's_active'), 0);
  w16(cpu, g(map, 's_nf_hold'), 0);
  w16(cpu, g(map, 's_nf_cont'), 0);
  w8(cpu, g(map, 's_fe_init'), 0);
  w8(cpu, g(map, 's_tid_init'), 0);
  w8(cpu, g(map, 's_cls_stable'), 0);
  w8(cpu, g(map, 's_cls_cand'), 0);
  w8(cpu, g(map, 's_cand_cnt'), 0);
  w8(cpu, g(map, 's_negc'), 0);
  w8(cpu, g(map, 's_negst'), 0);
  w16(cpu, g(map, 's_mt_ms'), 0);
  w16(cpu, g(map, 's_act_ms'), 0);
  w8(cpu, g(map, 's_raw_iron'), 0);
  s32(cpu, g(map, 's_blk_st'), 0);
  w8(cpu, g(map, 's_blk_n'), 0);
  w8(cpu, g(map, 's_gt_frz'), 0);
  w8(cpu, g(map, 's_gt_hc'), 0);
  w8(cpu, g(map, 's_oob'), 0);
  w16(cpu, g(map, 's_oob_ms'), 0);
  w8(cpu, g(map, 's_noisy'), 0);
  w16(cpu, g(map, 's_noisy_ms'), 0);
  // ET curve state
  s32(cpu, g(map, 's_et_peak'), opts.etPeak != null ? opts.etPeak : 80);
  s16(cpu, g(map, 's_et_id_raw'), opts.etId != null ? opts.etId : 350);
  s16(cpu, g(map, 's_et_visc16'), opts.visc != null ? opts.visc : 16);
  w8(cpu, g(map, 's_et_skip'), 0);
  w8(cpu, g(map, 's_et_seen'), 0);
  w8(cpu, g(map, 's_et_seq'), 2);
  for (let i = 0; i < 40; i++) w16(cpu, g(map, 's_et_pub') + i * 2, 100 + i);
  // seqlock publishers
  w8(cpu, g(map, 's_seen_seq'), 0);
  w8(cpu, g(map, 's_pub_seq'), 2);
  w8(cpu, g(map, 's_bat_seen'), 0);
  w8(cpu, g(map, 's_bat_seq'), 2);
  w16(cpu, g(map, 's_bat_pub'), 512);
  // optimized-only confirmation / ID median / v16.20 lift-window steady state
  w8(cpu, g(map, 's_det_conf'), 0);
  w8(cpu, g(map, 's_id_n'), 0);
  w8(cpu, g(map, 's_lift_hold'), 0);
  w8(cpu, g(map, 's_lift_fr'), 0);
  w8(cpu, g(map, 's_lift_mv'), 0);
  w8(cpu, g(map, 's_gb_fr'), 255);
  if (g(map, 's_id_hist') != null) for (let i = 0; i < 3; i++) s16(cpu, g(map, 's_id_hist') + i * 2, 0);
  if (g(map, 's_base_ref') != null) for (let i = 0; i < 4; i++) s32(cpu, g(map, 's_base_ref') + i * 4, base << 12);
}

function setupState(ctx, ground = 5, opts = {}) {
  callFunction(ctx, 'settings_defaults');
  overrideCfg(ctx.cpu, ctx.map, ground);
  callFunction(ctx, 'dsp_reset');
  callFunction(ctx, 'detect_reset');
  applyCommonGlobals(ctx.cpu, ctx.map, opts);
}

function writeFrame(cpu, map, amps, base = 512, ni = 8) {
  const f = map.scratch.frame;
  for (let i = 0; i < 4; i++) {
    const sum = Math.round(ni * (base + amps[i]) / 4);
    w16(cpu, f + i * 2, sum);
    w8(cpu, f + 8 + i, ni);
  }
  w8(cpu, f + 12, 0);   // sat
  w8(cpu, f + 13, 0);   // ch
}

function writeDsp(cpu, map, A, id10 = 350, fe = 100) {
  const d = map.scratch.dsp;
  w8(cpu, d + 0, 0);    // ovl
  w8(cpu, d + 1, 1);    // sign
  s32(cpu, d + 2, A);
  s32(cpu, d + 6, A);
  s32(cpu, d + 10, A * 4);
  s16(cpu, d + 14, id10);
  s16(cpu, d + 16, fe);
  if (map.kind === 'opt') w8(cpu, d + 18, 0);   // lift (v16.20)
}

function writeNoiseDsp(cpu, map, noise, sign) {
  const d = map.scratch.dsp;
  w8(cpu, d + 0, 0);
  w8(cpu, d + 1, sign);
  s32(cpu, d + 2, noise);
  s32(cpu, d + 6, noise);
  s32(cpu, d + 10, noise * 4 * sign);
  s16(cpu, d + 14, -1);
  s16(cpu, d + 16, -1);
  if (map.kind === 'opt') w8(cpu, d + 18, 0);   // lift (v16.20)
}

function readDspStrength(cpu, map) { return s32r(cpu, map.scratch.dsp + 2); }
function readDet(cpu, map) {
  const d = map.scratch.det;
  return {
    cls: r8(cpu, d + 0), strength: s32r(cpu, d + 1), thr: s32r(cpu, d + 5),
    id10: s16r(cpu, d + 9), fe: s16r(cpu, d + 11), s4: s32r(cpu, d + 13),
  };
}

/* --------------------------------------------------------------- benchmarks */
function benchFunctions(ctx) {
  const out = {};
  for (const n of ['settings_defaults', 'dsp_reset', 'detect_reset', 'dsp_frame',
                   'detect_run', 'frame_get', 'et_get_ex', 'battery_poll']) {
    let best = null;
    for (let k = 0; k < 3; k++) {
      setupState(ctx);
      writeFrame(ctx.cpu, ctx.map, [10, 8, 5, 2]);
      writeDsp(ctx.cpu, ctx.map, 20);
      let args = [];
      if (n === 'dsp_frame') args = [ctx.map.scratch.frame, ctx.map.scratch.dsp];
      if (n === 'detect_run') args = [ctx.map.scratch.dsp, ctx.map.scratch.det];
      if (n === 'frame_get') args = [ctx.map.scratch.frame];
      if (n === 'et_get_ex') args = [ctx.map.scratch.etbuf, 0];
      const r = callFunction(ctx, n, args);
      if (!best || r.cycles < best.cycles) best = r;
    }
    out[n] = { cycles: best.cycles, instructions: best.instructions };
  }
  return out;
}

function benchSeqlock(ctx) {
  const { cpu, map } = ctx;
  setupState(ctx);
  // valid even publication
  w8(cpu, g(map, 's_seen_seq'), 0);
  w8(cpu, g(map, 's_pub_seq'), 2);
  writeFrame(cpu, map, [10, 8, 5, 2]);
  // publish into s_pub directly
  const p = g(map, 's_pub');
  for (let i = 0; i < 4; i++) {
    w16(cpu, p + i * 2, 1024 + i);
    w8(cpu, p + 8 + i, 8);
  }
  w8(cpu, p + 12, 0); w8(cpu, p + 13, 0);
  const fg = callFunction(ctx, 'frame_get', [map.scratch.frame]);
  const fgRet = fg.ret8;
  // odd publication => guarded retry, must fail closed
  w8(cpu, g(map, 's_pub_seq'), 1);
  const fgOdd = callFunction(ctx, 'frame_get', [map.scratch.frame]);
  // ET reader
  w8(cpu, g(map, 's_et_seen'), 0);
  w8(cpu, g(map, 's_et_seq'), 2);
  w8(cpu, g(map, 's_et_skip'), 0);
  const et = callFunction(ctx, 'et_get_ex', [map.scratch.etbuf, 0]);
  w8(cpu, g(map, 's_et_seq'), 1);
  const etOdd = callFunction(ctx, 'et_get_ex', [map.scratch.etbuf, 0]);
  // battery reader
  w8(cpu, g(map, 's_bat_seen'), 0);
  w8(cpu, g(map, 's_bat_seq'), 2);
  const bp = callFunction(ctx, 'battery_poll');
  w8(cpu, g(map, 's_bat_seq'), 1);
  const bpOdd = callFunction(ctx, 'battery_poll');
  return {
    frame_get_valid: { ret: fgRet, cycles: fg.cycles },
    frame_get_odd:   { ret: fgOdd.ret8, cycles: fgOdd.cycles },
    et_get_valid:    { ret: et.ret8, cycles: et.cycles },
    et_get_odd:      { ret: etOdd.ret8, cycles: etOdd.cycles },
    battery_valid:   { ret: bp.ret8, cycles: bp.cycles },
    battery_odd:     { ret: bpOdd.ret8, cycles: bpOdd.cycles },
  };
}

function benchGround(ctx) {
  const { cpu, map } = ctx;
  const run = (target, active, learnedK) => {
    setupState(ctx, 8, { bpNoise: 16000 });
    if (learnedK) {
      for (let i = 0; i < 4; i++) s16(cpu, sds(map, 'gb_k') + i * 2, learnedK[i]);
    }
    let st = 0, cycles = 0;
    for (let t = 0; t < 200; t++) {
      const drift = 18;            // constant common-mode soil/hum offset
      const amps = [0, 1, 2, 3].map((i) => drift + target[i]);
      // isolate ground balance: no coil-bump adaptation; target phase has s_active=1
      // exactly as the real main loop sets it, so LMS does not learn the target away.
      s16(cpu, bumpAddr(map), 0);
      s16(cpu, bpPrevAddr(map), 0);
      s16(cpu, bpNoiseAddr(map), 16000);
      w8(cpu, g(map, 's_active'), active ? 1 : 0);
      w16(cpu, g(map, 's_nf_hold'), active ? 1 : 0);
      writeFrame(cpu, map, amps);
      const r = callFunction(ctx, 'dsp_frame', [map.scratch.frame, map.scratch.dsp]);
      st = readDspStrength(cpu, map);
      cycles = r.cycles;
    }
    const k = [];
    for (let i = 0; i < 4; i++) k.push(s16r(cpu, sds(map, 'gb_k') + i * 2));
    return { strength_q2: st, cycles, gb_k: k };
  };
  const ground = run([0, 0, 0, 0], false, null);
  const withTarget = run([12, 9, 6, 3], true, ground.gb_k);
  const snr = (withTarget.strength_q2 - ground.strength_q2) / Math.max(1, ground.strength_q2);
  return {
    ground_only_strength_q2: ground.strength_q2,
    ground_plus_target_strength_q2: withTarget.strength_q2,
    target_to_ground_ratio: Number(snr.toFixed(3)),
    learned_gb_k_q8: ground.gb_k,
    dsp_frame_cycles_last: withTarget.cycles,
  };
}

function benchNoise(ctx) {
  const { cpu, map } = ctx;
  setupState(ctx, 5, { visc: 16, etPeak: 0, etId: -1 });
  s16(cpu, g(map, 's_et_visc16'), 16);
  let seed = 0x12345678;
  const rnd = () => {
    seed ^= seed << 13; seed ^= seed >>> 17; seed ^= seed << 5; seed >>>= 0;
    return seed;
  };
  let alarms = 0, overThr = 0;
  const N = 1000;
  for (let i = 0; i < N; i++) {
    const noise = rnd() % 7;                 // 0..6 Q2, mean ~3
    const sign = (rnd() & 1) ? 1 : -1;
    writeNoiseDsp(cpu, map, noise, sign);
    callFunction(ctx, 'detect_run', [map.scratch.dsp, map.scratch.det]);
    const det = readDet(cpu, map);
    if (det.cls !== 0) alarms++;
    if (det.strength > det.thr) overThr++;
  }
  return { frames: N, cls_non_none: alarms, strength_over_threshold: overThr,
           false_alarm_rate: Number((alarms / N).toFixed(4)) };
}

function benchDetect(ctx) {
  const { cpu, map } = ctx;
  const classifyScenario = (visc, fe, etId, label) => {
    setupState(ctx, 5, { visc, etPeak: 80, etId });
    s16(cpu, g(map, 's_et_visc16'), visc);
    writeDsp(cpu, map, 60, etId, fe);
    let r, det;
    for (let i = 0; i < 8; i++) {
      r = callFunction(ctx, 'detect_run', [map.scratch.dsp, map.scratch.det]);
      det = readDet(cpu, map);
    }
    return { label, cls: det.cls, id10: det.id10, fe: det.fe, thr: det.thr,
             strength: det.strength, cycles_last: r.cycles };
  };
  const gold = classifyScenario(16, 100, 350, 'gold_like');
  const iron = classifyScenario(60, 200, 350, 'iron_like_viscous');
  const lowId = classifyScenario(16, 100, 180, 'low_id_non_gold');

  // Minimum detectable amplitude: 8 consecutive frames, detect_reset each amplitude.
  let minA = null;
  for (let A = 1; A <= 120; A++) {
    setupState(ctx, 5, { visc: 16, etPeak: 80, etId: 350 });
    s16(cpu, g(map, 's_et_visc16'), 16);
    writeDsp(cpu, map, A, 350, 100);
    let det = null;
    for (let i = 0; i < 8; i++) {
      callFunction(ctx, 'detect_run', [map.scratch.dsp, map.scratch.det]);
      det = readDet(cpu, map);
    }
    if (det.cls !== 0 && det.strength > det.thr) { minA = A; break; }
  }
  const noise = benchNoise(ctx);
  return { gold, iron, lowId, noise, min_detectable_amplitude_q2: minA };
}

function runBuild(spec) {
  const map = JSON.parse(fs.readFileSync(path.join(OUT, spec.map), 'utf8'));
  const ctx = makeCtx(path.join(OUT, spec.hex), map);
  const boot = bootSmoke(ctx);
  const functions = benchFunctions(ctx);
  const seqlock = benchSeqlock(ctx);
  const ground = benchGround(ctx);
  const detect = benchDetect(ctx);
  return {
    name: spec.name, kind: spec.kind,
    hex: spec.hex, hex_records: ctx.hexRecords,
    flash_bytes_used: null, // filled by caller from avr-size
    boot, functions, seqlock, ground, detect,
  };
}

function detectCompiler() {
  try {
    const elf = fs.readFileSync(path.join(OUT, 'FelezJoo_v16.19P_Full.elf')).toString('latin1');
    const m = elf.match(/GCC:\s*\([^)]*\)\s*([0-9]+\.[0-9]+(?:\.[0-9]+)?)/);
    if (m) return `avr-g++ (GCC) ${m[1]}, -Os -flto -mcall-prologues -mrelax -ffunction-sections -Wl,--gc-sections`;
  } catch (_) {}
  return 'avr-g++, -Os -flto -mcall-prologues -mrelax -ffunction-sections -Wl,--gc-sections';
}

function main() {
  const pkg = JSON.parse(fs.readFileSync(path.join(__dirname, 'vendor/avr8js/package.json'), 'utf8'));
  const sizeInfo = JSON.parse(fs.readFileSync(path.join(OUT, 'size_summary.json'), 'utf8'));
  const results = {
    meta: {
      date: new Date().toISOString().slice(0, 10),
      simulator: `avr8js ${pkg.version} (vendored, instruction-level ATmega328P CPU)`,
      compiler: detectCompiler(),
      method: 'Real HEX executed; static functions called via PC/register/stack injection; exact cpu.cycles measured.',
      clock_hz: 20000000,
      sizes_source: 'size_summary.json (avr-size -B + Intel-HEX byte count)',
      scratch_note: 'Scratch 0x0600..0x06AF is above .bss (<=0x0498) and below stack (0x08FF).',
    },
    builds: [],
  };
  for (const spec of BUILDS) {
    const r = runBuild(spec);
    r.flash_bytes_used = sizeInfo[spec.name].flash;
    r.hex_flash_bytes = sizeInfo[spec.name].hex_flash_bytes || null;
    r.avr_size = sizeInfo[spec.name];
    results.builds.push(r);
    console.log(`[${spec.name}] boot ${r.boot.cycles} cycles/${r.boot.instructions} instr; ` +
      `dsp_frame ${r.functions.dsp_frame.cycles} cyc; detect_run ${r.functions.detect_run.cycles} cyc; ` +
      `minA=${r.detect.min_detectable_amplitude_q2}; ` +
      `ground ratio=${r.ground.target_to_ground_ratio}; ` +
      `gold cls=${r.detect.gold.cls} iron cls=${r.detect.iron.cls} low-id cls=${r.detect.lowId.cls} ` +
      `false alarms=${r.detect.noise.cls_non_none}/${r.detect.noise.frames}`);
  }
  const out = path.join(OUT, 'sim_results.json');
  fs.writeFileSync(out, JSON.stringify(results, null, 2) + '\n');
  console.log('wrote ' + out);
}

try {
  main();
} catch (e) {
  console.error(e.stack || String(e));
  process.exit(1);
}
