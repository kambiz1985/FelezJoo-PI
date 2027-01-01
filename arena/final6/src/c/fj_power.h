/* Battery handling of x3 3.35 FULL, flash 0x44C4..0x4686. */
#ifndef FJ_POWER_H
#define FJ_POWER_H
#include <stdint.h>
/* 0.1 V units from ADC1 (AVcc reference). */
static inline uint16_t fj_batt_dv(uint16_t adc)
{
    return (uint16_t)((float)adc * 0.277700006f + 3.3f);
}
enum { FJ_PWR_OK, FJ_PWR_LOW, FJ_PWR_OFF };
/* dv: this reading, old: previous one (RAM 0x0543) */
static inline uint8_t fj_power(uint16_t dv, uint16_t old)
{
    if (dv >= 145) return FJ_PWR_OK;
    if ((uint16_t)(dv + 1) < old || dv < 85) return FJ_PWR_OFF;
    return FJ_PWR_LOW;
}
/* Three-tone beep: once, below 10 V, only with Volume on. flag is set to 300. */
static inline uint8_t fj_power_beep(uint16_t dv, uint8_t volume, uint16_t *flag)
{
    if (dv >= 145 || !volume || dv >= 100 || *flag == 300) return 0;
    *flag = 300;
    return 1;
}
#endif
