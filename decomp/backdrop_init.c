/* 0x80026794: Menu: the menu backdrop's start (title_screen_init, records_screen_init, ...): the wave phase D_801D77A8 = 0, backdrop_waves_prims_init for both drawing buffers, backdrop_waves_uv_init on each buffer's grid (D_8012E4C0 and D_801510B4, 0x22BF4 apart) */
#include "rr.h"

int backdrop_waves_uv_init();
int backdrop_waves_prims_init();
extern int D_8012E4C0;
extern int D_801510B4;
extern int D_801D77A8;

void backdrop_init(void) {
    D_801D77A8 = 0;
    backdrop_waves_prims_init(0);
    backdrop_waves_prims_init(1);
    backdrop_waves_uv_init(&D_8012E4C0);
    backdrop_waves_uv_init(&D_801510B4);
}
