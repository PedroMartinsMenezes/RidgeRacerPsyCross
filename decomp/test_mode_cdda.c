/* 0x8003DC28: Test mode page 4: CD-DA TEST (title only) */
#include "rr.h"

extern int D_80010800;
extern int D_80010948;
extern u_short D_801D35AE;
extern int D_801E9178;

void test_mode_cdda(void) {
    hud_label(0x20, 0xC8, &D_80010800, 0x7F);
    if (D_801D35AE & 0x800) {
        D_801E9178 = 0;
    }
    hud_label(0x78, 0x20, &D_80010948, 0x64);
}
