#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Extract AVR symbol addresses for the avr8js instruction-level simulator.

Usage: gen_symbols.py <elf> <kind: baseline|opt> <output.json>

avr-nm reports AVR data addresses with a 0x800000 Harvard offset; we strip it
so addresses match CPU.data[] (registers 0..0xFF, SRAM 0x100..0x8FF).
"""
import json, os, re, subprocess, sys

NM = os.environ.get('AVR_NM', 'avr-nm')
OBJDUMP = os.environ.get('AVR_OBJDUMP', 'avr-objdump')

# demangled names -> stable key
WANTED = {
    'settings_defaults()': 'settings_defaults',
    'dsp_reset()': 'dsp_reset',
    'detect_reset()': 'detect_reset',
    'dsp_frame(frame_t const*, dsp_t*)': 'dsp_frame',
    'detect_run(dsp_t const*, det_t*)': 'detect_run',
    'frame_get(frame_t*)': 'frame_get',
    'et_get_ex(unsigned int*, unsigned char)': 'et_get_ex',
    'battery_poll()': 'battery_poll',
    'main': 'main',
    's_ds': 's_ds',
    'cfg': 'cfg',
    's_pub': 's_pub',
    's_seen_seq': 's_seen_seq',
    's_pub_seq': 's_pub_seq',
    's_et_pub': 's_et_pub',
    's_et_seen': 's_et_seen',
    's_et_seq': 's_et_seq',
    's_et_skip': 's_et_skip',
    's_et_peak': 's_et_peak',
    's_et_id_raw': 's_et_id_raw',
    's_et_visc16': 's_et_visc16',
    's_bat_pub': 's_bat_pub',
    's_bat_seen': 's_bat_seen',
    's_bat_seq': 's_bat_seq',
    's_learn': 's_learn',
    's_frame_ms': 's_frame_ms',
    's_pinpoint': 's_pinpoint',
    's_pol': 's_pol',
    's_active': 's_active',
    's_nf_hold': 's_nf_hold',
    's_nf_cont': 's_nf_cont',
    's_fe_init': 's_fe_init',
    's_tid_init': 's_tid_init',
    's_cls_stable': 's_cls_stable',
    's_cls_cand': 's_cls_cand',
    's_cand_cnt': 's_cand_cnt',
    's_negc': 's_negc',
    's_negst': 's_negst',
    's_mt_ms': 's_mt_ms',
    's_act_ms': 's_act_ms',
    's_raw_iron': 's_raw_iron',
    's_blk_st': 's_blk_st',
    's_blk_n': 's_blk_n',
    's_gt_frz': 's_gt_frz',
    's_gt_hc': 's_gt_hc',
    's_oob': 's_oob',
    's_oob_ms': 's_oob_ms',
    's_noisy': 's_noisy',
    's_noisy_ms': 's_noisy_ms',
    's_base_ref': 's_base_ref',
    # extra globals for the full-system simulator (tools/sim_v16_19.js)
    's_coil_err': 's_coil_err',
    's_auto_delay': 's_auto_delay',
    's_isr_delay_us': 's_isr_delay_us',
    's_bat_mv': 's_bat_mv',
    's_audio_freq': 's_audio_freq',
    's_volume': 's_volume',
    's_cls_shown': 's_cls_shown',
    's_disc_hold': 's_disc_hold',
    's_disc_pk': 's_disc_pk',
    's_pp_peak': 's_pp_peak',
    's_a_mode': 's_a_mode',
    's_a_cs': 's_a_cs',
    's_a_hi': 's_a_hi',
    's_a_lo': 's_a_lo',
    's_a_per': 's_a_per',
    's_et_stage': 's_et_stage',
    's_et_ph': 's_et_ph',
    's_et_base_n': 's_et_base_n',
    's_et_pass': 's_et_pass',
    's_et_wsum': 's_et_wsum',
    's_acc_sat': 's_acc_sat',
    's_bat_div': 's_bat_div',
    's_bat_cnt': 's_bat_cnt',
    's_bat_acc': 's_bat_acc',
    's_bat_pub': 's_bat_pub',
    's_bat_seq': 's_bat_seq',
    's_bat_seen': 's_bat_seen',
    's_learn': 's_learn',
    's_cn': 's_cn',
    's_cf': 's_cf',
    's_ns_hits': 's_ns_hits',
    's_menu_sel': 's_menu_sel',
    's_dirty': 's_dirty',
    's_idle_ms': 's_idle_ms',
    's_settings_reset': 's_settings_reset',
    's_key_hold': 's_key_hold',
    's_key_last': 's_key_last',
    's_cg_stair': 's_cg_stair',
    's_g7': 's_g7',
    's_integ_taps': 's_integ_taps',
    # optimized-only globals (may be absent in baseline)
    's_bump': 's_bump',
    's_bp_prev': 's_bp_prev',
    's_bp_noise': 's_bp_noise',
    's_det_conf': 's_det_conf',
    's_id_n': 's_id_n',
    's_id_hist': 's_id_hist',
    # v16.20 coil-lift balance window globals (absent in baseline)
    's_lift_hold': 's_lift_hold',
    's_lift_fr': 's_lift_fr',
    's_lift_mv': 's_lift_mv',
    's_gb_fr': 's_gb_fr',
}

# AVR-GCC 7.3 / LTO demangler sometimes prints different signatures.
ALIASES = {
    'dsp_frame': [r'^dsp_frame\(', r'_ZL9dsp_frame'],
    'detect_run': [r'^detect_run\(', r'_ZL10detect_run'],
    'frame_get': [r'^frame_get\(', r'_ZL9frame_get'],
    'et_get_ex': [r'^et_get_ex\(', r'_ZL9et_get_ex'],
    'battery_poll': [r'^battery_poll\(', r'_ZL12battery_poll'],
    'settings_defaults': [r'^settings_defaults\(', r'_ZL17settings_defaults'],
    'dsp_reset': [r'^dsp_reset\(', r'_ZL9dsp_reset'],
    'detect_reset': [r'^detect_reset\(', r'_ZL12detect_reset'],
    'main': [r'^main$', r'\bmain$'],
}

LINE = re.compile(r'^\s*([0-9a-fA-F]+)\s+([A-Za-z])\s+(.+?)\s*$')


def data_addr(v):
    """Strip the 0x800000 AVR Harvard data offset."""
    if v is None:
        return None
    if v >= 0x800000:
        v -= 0x800000
    return v


def main():
    if len(sys.argv) != 4:
        print('usage: gen_symbols.py <elf> <baseline|opt> <output.json>', file=sys.stderr)
        return 2
    elf, kind, out = sys.argv[1], sys.argv[2], sys.argv[3]
    if kind not in ('baseline', 'opt'):
        print('kind must be baseline or opt', file=sys.stderr)
        return 2
    raw = subprocess.check_output([NM, '-n', '-C', elf], text=True)
    syms = {}
    for line in raw.splitlines():
        m = LINE.match(line)
        if not m:
            continue
        addr = int(m.group(1), 16)
        name = m.group(3).strip()
        syms[name] = addr
        # exact wanted names
        if name in WANTED and WANTED[name] not in syms:
            syms[WANTED[name]] = addr

    # alias resolution for function signatures
    for key, pats in ALIASES.items():
        if key in syms:
            continue
        for name, addr in list(syms.items()):
            if any(re.search(p, name) for p in pats):
                syms[key] = addr
                break

    def g(key):
        return data_addr(syms.get(key))

    def f(key):
        a = syms.get(key)
        return None if a is None else {'byte': a, 'pc': a // 2}

    globals_map = {k: g(k) for k in WANTED.values() if k not in ALIASES}
    functions_map = {k: f(k) for k in ALIASES}

    # struct offsets verified with static_assert on avr-g++ (packed structs)
    if kind == 'baseline':
        off = {
            'base': 0, 'lp': 16, 'nf': 32, 'hist': 36, 'med': 60,
            'pos': 68, 'fill': 69, 'lp2': 70, 'gb_k': 86,
            'nfa': 92, 'nfc': 96, 'bump': 100, 'bp_prev': 102, 'bp_noise': 104,
            'raw': None,
        }
    else:
        off = {
            'base': 0, 'lp': 16, 'raw': 32, 'nf': 48, 'hist': 52, 'med': 76,
            'pos': 84, 'fill': 85, 'gb_k': 86,
            'nfa': None, 'nfc': None, 'bump': None, 'bp_prev': None, 'bp_noise': None,
            'lp2': None,
        }

    # .data load-image location: the simulator seeds SRAM directly (it bypasses
    # __do_copy_data), so it needs the real LMA/VMA/size of .data from the ELF.
    # Hardcoding one build's LMA silently seeds wrong globals for every other
    # build (e.g. vector-table bytes instead of initialized data).
    data_sec = None
    try:
        hdr = subprocess.check_output([OBJDUMP, '-h', elf], text=True)
        for line in hdr.splitlines():
            parts = line.split()
            if len(parts) >= 6 and parts[1] == '.data':
                data_sec = {
                    'size': int(parts[2], 16),
                    'vma': int(parts[3], 16) & 0xFFFF,   # strip 0x800000 Harvard flag -> data-space address
                    'lma': int(parts[4], 16),
                }
                break
    except (subprocess.CalledProcessError, FileNotFoundError, OSError) as exc:
        print('WARNING: could not read .data section header: %s' % exc, file=sys.stderr)
    if data_sec is None:
        print('WARNING: .data section not found in %s' % elf, file=sys.stderr)

    result = {
        'elf': os.path.basename(elf),
        'kind': kind,
        'prog_words': 16384,
        'flash_bytes': 32768,
        'sram_bytes': 2048,
        'register_space': 0x100,
        'data_section': data_sec,
        'scratch': {
            'frame': 0x0600, 'dsp': 0x0620, 'det': 0x0640, 'etbuf': 0x0660,
            'stack': 0x08FF, 'sentinel': 0x3FF0,
        },
        'sizes': {
            'frame_t': 14, 'dsp_t': 19 if kind == 'opt' else 18, 'det_t': 17, 'settings_t': 131,
            'model_t': 21, 'demo_rec_t': 16,
        },
        'cfg_offsets': {
            'version': 0, 'frequency': 1, 'pulse_width': 3, 'delay_us': 5,
            'integral': 6, 'ground': 7, 'speed': 8, 'iron_reject': 9,
            'soil_reject': 10, 'sens': 11, 'contrast': 12, 'backlight': 13,
            'tone': 14, 'gold_mode': 15, 'audio_disc': 16, 'soil_type': 17,
            'mf': 18, 'bat_alarm': 19, 'metal_sign': 20,
            'gold': 21, 'soil': 84, 'ns_count': 105, 'ns_id': 106,
            'ns_fe': 112, 'hot_soil': 118, 'depth_ref_cm': 119,
            'depth_ref_amp': 120, 'depth_a2': 124, 'coil_cm': 128,
            'auto_mode': 129, 'gold_next': 130, 'soil_valid': 104,
        },
        'dsp_offsets': off,
        'globals': globals_map,
        'functions': functions_map,
    }
    missing = [k for k in ('s_ds', 'cfg', 's_pub', 's_pub_seq', 's_et_pub',
                           'dsp_frame', 'detect_run', 'frame_get', 'et_get_ex',
                           'settings_defaults', 'dsp_reset', 'detect_reset')
               if (globals_map.get(k) is None and functions_map.get(k) is None)]
    if missing:
        print('WARNING missing symbols: ' + ', '.join(missing), file=sys.stderr)
    with open(out, 'w', encoding='utf-8') as fh:
        json.dump(result, fh, indent=2, ensure_ascii=False)
        fh.write('\n')
    print(f'wrote {out}: {len(globals_map)} globals, {len(functions_map)} functions')
    return 0


if __name__ == '__main__':
    sys.exit(main())
