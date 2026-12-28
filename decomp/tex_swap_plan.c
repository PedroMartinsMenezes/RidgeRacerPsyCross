/* 0x800377B4: Scenery texture banks: (track position, passed on) the wanted bank level (tex_bank_level) against the current one (D_801E91E8) arms the gradual swap tex_swap_step runs (D_801D9058 direction, D_801E90B8 first row, D_801D9020 rows) */
#include "rr.h"

int tex_bank_level();
extern int D_801D9020;
extern int D_801D9058;
extern int D_801E90B8;
extern int D_801E91E8;

void tex_swap_plan(int arg0) {
    int temp_v0;

    temp_v0 = tex_bank_level(arg0);
    if (D_801E91E8 < temp_v0) {
        D_801D9058 = 0;
        D_801E90B8 = D_801E91E8;
        D_801D9020 = temp_v0 - D_801E91E8;
    } else if (temp_v0 < D_801E91E8) {
        D_801D9058 = 1;
        D_801E90B8 = temp_v0;
        D_801D9020 = D_801E91E8 - temp_v0;
    } else {
        D_801D9058 = -1;
    }
    D_801E91E8 = temp_v0;
}
