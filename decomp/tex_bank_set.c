/* 0x800376EC: Scenery texture banks: (pos) puts a whole bank in VRAM at once: pos < 0 bank 2 (the menus), else the bank for tex_bank_level(pos) (stored in D_801E91E8): level 0 bank 1, 0x100 bank 0, anything else printf('ERROR!!'); then tex_bank_swap_all(bank) and D_801D9058 = -1 (no gradual swap pending). The screen starts call it (race_init with the car's track position) */
/* From rr-decomp src/fn/func_800376EC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern s32 D_801E91E8, D_801D9058;
extern char D_80010748[];
s32 tex_bank_level(s32); void tex_bank_swap_all(s32); s32 printf(const char *, ...);
/* select which of the 3 texture sets to stream (by position on the course) */
void tex_bank_set(s32 pos) {
    s32 set;
    if (pos < 0) set = 2;
    else {
        D_801E91E8 = tex_bank_level(pos);
        if (D_801E91E8 == 0) set = 1;
        else if (D_801E91E8 == 0x100) set = 0;
        else printf(D_80010748);
    }
    tex_bank_swap_all(set);
    D_801D9058 = -1;
}
