/* Search loop of x3 3.35 FULL (step 9.3a).
 * Flash addresses refer to firmware/x3clone/x3_reference/x3_335_firmware_full.hex */
#ifndef FJ_SEARCH_H
#define FJ_SEARCH_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>

/* EEPROM layout read by the original (byte = RAM mirror in brackets) */
#define FJ_EE_FREQ      0   /* 0x0000: uint16, Hz */
#define FJ_EE_PULSE     2   /* 0x0002: uint16, us */
#define FJ_EE_LIGHT     6   /* 0x063E */
#define FJ_EE_VOLUME    7   /* 0x063F */
#define FJ_EE_CONTRAST  8   /* 0x0640 */
#define FJ_EE_DELAY     9   /* 0x0641 */
#define FJ_EE_INTEG_S   11  /* 0x0655, window length in samples */
#define FJ_EE_INTEG_M   12  /* 0x0656, baseline ring mode (x10) */
#define FJ_EE_TONE      10  /* 0x0654  (loader 0x2184, write-back 0x1D5C) */
#define FJ_EE_GROUND    12  /* 0x0656  (loader 0x21D6, write-back 0x1DCC) */
#define FJ_EE_SPEED     13  /* 0x0657  (loader 0x21F4, write-back 0x1D98) */
#define FJ_EE_IRON      14  /* 0x0642  (loader 0x2212, write-back 0x1DB2) */
#define FJ_EE_FE_K      FJ_EE_IRON  /* the FE/ID block reads the same cell */
#define FJ_EE_SENS      15  /* 0x0627 */

/* Settings as the boot loader (flash 0x2052..0x22E0) resolves them: an
 * out-of-range cell keeps the compiled-in default of that field (verified by
 * booting with a blank EEPROM; probe_blank.js).  Also carries the "settings
 * were rewritten" flag of 0x22DA ([0x062B]). */
typedef struct {
    uint16_t freq, pulse;
    uint8_t  light, volume, contrast, delay, tone, integ_s, ground, speed, iron, sens;
} fj_cfg_t;
extern fj_cfg_t fj_cfg;
extern uint8_t  fj_cfg_repaired;   /* [0x062B] = 1 after the 0x225A write-back */
void fj_cfg_load(void);

void fj_search_init(uint8_t sens, uint8_t delay, uint8_t integ_s, uint8_t integ_m);
void fj_search(void);

#ifdef __cplusplus
}
#endif

#endif
