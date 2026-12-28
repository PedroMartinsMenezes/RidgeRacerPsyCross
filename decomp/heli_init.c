/* 0x80037FD0: Objects: the helicopter's script pointers (D_801D80A8 / D_801D80AC = 0x800747FC), state D_801D80B0 = -1 (from race_init, before heli_reset) */
#include "rr.h"

extern int D_800747FC;
extern int D_8012CDE8;
extern int *D_801D80A8;
extern int *D_801D80AC;
extern short D_801D80B0;
extern int D_801D811C;
extern int D_801D8120;

void heli_init(void) {
    D_801D80AC = &D_800747FC;
    D_801D80A8 = &D_800747FC;
    D_801D80B0 = -1;
    D_801D811C = 0;
    D_801D8120 = 1;
    D_8012CDE8 = 0;
}
