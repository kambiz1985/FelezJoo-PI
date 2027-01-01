/* Settings menu of x3 3.35 FULL (flash 0x1034..), described from the original's
 * screens and keys. Item 11 (Password) and 12 (About) sub-screens not covered. */
#ifndef FJ_MENU_H
#define FJ_MENU_H
#include <stdint.h>
#include <stdio.h>
#include <string.h>
enum { FJ_M_UP, FJ_M_DOWN, FJ_M_LEFT, FJ_M_RIGHT };
typedef struct {
    uint16_t v[11];     /* freq pulse delay integ ground speed iron light contrast volume tone */
    uint8_t cursor, row;  /* selected item, screen line it is on */
} fj_menu_t;
static inline uint16_t fj_clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static inline uint16_t fj_wrap(int v, int lo, int hi)  { return v < lo ? hi : v > hi ? lo : v; }
static inline void fj_menu_key(fj_menu_t *m, uint8_t key)
{
    if (key == FJ_M_DOWN) {              /* the window does not roll over the ends */
        if (m->cursor == 12) { m->cursor = 0; m->row = 0; }
        else { m->cursor++; m->row = 1; }
        return;
    }
    if (key == FJ_M_UP) {
        if (m->cursor == 0) { m->cursor = 12; m->row = 1; }
        else { m->cursor--; m->row = 0; }
        return;
    }
    if (m->cursor > 10) return;
    int d = key == FJ_M_RIGHT ? 1 : -1;
    uint16_t *v = &m->v[m->cursor];
    switch (m->cursor) {
    case 0:  *v = fj_wrap(*v + d, 35, 999); break;
    case 1:  *v = fj_wrap(*v + 5 * d, 100, 500); break;
    case 2:  *v = fj_clamp(*v + 2 * d, 0, 110 - m->v[3]); break;
    case 3:  *v = fj_clamp(*v + 2 * d, 10, 110 - m->v[2] < 98 ? 110 - m->v[2] : 98); break;
    case 4:  *v = fj_wrap(*v + d, 0, 10); break;
    case 5:  *v = fj_clamp(*v + d, 1, 10); break;
    case 6:  *v = fj_clamp(*v + d, 0, 30); break;
    case 7:  *v = fj_clamp(*v + d, 0, 10); break;
    case 8:  *v = fj_clamp(*v + d, 0, 255); break;  /* no upper stop seen up to 43 */
    case 9:  *v = fj_clamp(*v + d, 0, 10); break;
    case 10: *v = fj_clamp(*v + d, 1, 12); break;
    }
}
/* One LCD line: marker (custom char 0), name, value in columns 13..15. */
static inline void fj_menu_line(const fj_menu_t *m, uint8_t item, char line[16])
{
    static const char *const name[13] = {"Frequency", "Pulse Width", "Delay", "Integ.W",
        "Ground", "Speed", "Iron Reject", "BackLight", "Contrast", "Volume", "Tone",
        "Password", "About"};
    char val[12], t[32];
    if (item == 11) strcpy(val, "OFF");
    else if (item == 12) strcpy(val, "<!>");
    else if (item == 2) snprintf(val, sizeof val, "+%u", m->v[2]);
    else if ((item == 4 || item == 6 || item == 7 || item == 9) && !m->v[item]) strcpy(val, "OFF");
    else snprintf(val, sizeof val, "%u", m->v[item]);
    snprintf(t, sizeof t, " %-12s%-3s", name[item], val);
    memcpy(line, t, 16);
    if (item == m->cursor) line[0] = 0;
}
static inline void fj_menu_screen(const fj_menu_t *m, char l0[16], char l1[16])
{
    uint8_t top = m->row ? m->cursor - 1 : m->cursor;
    fj_menu_line(m, top, l0);
    fj_menu_line(m, top + 1, l1);
}
#endif
