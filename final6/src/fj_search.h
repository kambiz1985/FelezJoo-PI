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
#define FJ_EE_SPEED      4  /* UNVERIFIED: menu row only */
#define FJ_EE_IRON       5  /* UNVERIFIED: menu row only */
#define FJ_EE_TONE      13  /* 0x0657 */
#define FJ_EE_FE_K      14  /* 0x0642 */
#define FJ_EE_SENS      15  /* 0x0627 */

void fj_search_init(uint8_t sens, uint8_t delay, uint8_t integ_s, uint8_t integ_m);
void fj_search(void);

#ifdef __cplusplus
}
#endif

#endif
