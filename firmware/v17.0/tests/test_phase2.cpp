#include "fj_dsp.h"
#include "fj_protocol.h"
#include <cassert>
#include <cmath>
#include <cstdio>

using namespace fjdsp;

static void test_32bit_pulse_frame_sum() {
    PulseFrame pf{};
    pf.sum[0] = 44u * 4095u; /* 180180 > 65535 */
    assert(pf.sum[0] == 180180u);
}

static void test_et_tau_1us_bin() {
    DecayEstimator de;
    const float true_tau = 6.0f;
    for (int pass = 0; pass < 60; ++pass) {
        for (int b = 0; b < ET_BINS; ++b) {
            uint16_t adc = (uint16_t)(200.0f + 2000.0f * expf(-(float)b / true_tau));
            de.add((uint8_t)b, adc);
        }
    }
    float est = de.fitTau(1.0f, true);
    assert(fabsf(est - true_tau) < 2.0f);
}

static void test_nlms_normalized_gb() {
    GroundBalance gb(0.05f);
    float w_end = 0.0f;
    for (int i = 0; i < 200; ++i) {
        float ref = 10.0f + 5.0f * sinf(0.1f * i);
        float pri = 2.0f * ref;
        gb.update(pri, ref);
        w_end = gb.coefficient();
    }
    assert(fabsf(w_end - 2.0f) < 0.1f);
}

static void test_scanmap_voting() {
    ScanMap m;
    ScanSample gold{0, 0, 10, 500.0f, 3 /* GOLD */, 90};
    ScanSample iron{0, 0, 10, 100.0f, 1 /* IRON */, 20};
    m.add(gold);
    m.add(iron);
    m.add(iron);
    int cx = (int)((0 + 64.0f) / ScanMap::CELL_CM);
    int dz = (int)(10.0f / 2.5f);
    assert(m.classAt(cx, cx, dz) == 3); /* 0.90 > 0.20 + 0.20 */
    for (int i = 0; i < 5; ++i) m.add(iron);
    assert(m.classAt(cx, cx, dz) == 1); /* 7*0.20 = 1.40 > 0.90 */
}

int main() {
    test_32bit_pulse_frame_sum();
    test_et_tau_1us_bin();
    test_nlms_normalized_gb();
    test_scanmap_voting();
    std::printf("Phase 2 host tests PASSED\n");
    return 0;
}
