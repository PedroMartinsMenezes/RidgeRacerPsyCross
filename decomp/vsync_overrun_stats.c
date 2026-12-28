/* 0x8002E400: Loading: when VSync(1) reports more than 240 hblanks a frame ran late: counts it (D_8007C4E0 -> D_8007B1B8), keeps the worst (D_800771C8 -> D_8007B1C0) and the file being loaded then (D_8007B1BC -> D_8007B1C4) */
#include "rr.h"

int VSync();
extern int D_800771C8;
extern int D_8007B1B8;
extern int D_8007B1BC;
extern int D_8007B1C0;
extern int D_8007B1C4;
extern int D_8007C4E0;

void vsync_overrun_stats(void) {
    int temp_v0;

    temp_v0 = VSync(1);
    if (temp_v0 >= 0xF1) {
        D_8007C4E0 += 1;
        if (D_800771C8 < temp_v0) {
            D_800771C8 = temp_v0;
            D_8007B1C4 = D_8007B1BC;
        }
    }
    D_8007B1B8 = D_8007C4E0;
    D_8007B1C0 = D_800771C8;
}
