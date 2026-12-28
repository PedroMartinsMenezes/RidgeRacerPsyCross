/* 0x8001F0FC: Menu: the race setup menu's start (screen 6 of the table at 0x80070EA4; race_setup_menu is screen 7): display off, gfx_init(96, 128, 192) (light blue background), texture bank mode 2 (tex_bank_set(-1)), race_setup_lights, obj_draw_setup(3), the menu state cleared (cursor, counters, D_801D77B0 = 4, D_801E91B0 = 8), the chosen car from D_8007C25A (12 = none), D_801E90A8 = 8 when (D_801733C0 & 0xF) == 0xF else 4, D_80173300 = 12 with D_801D35C8 else 4, a mirrored course flag D_801733B8 folded into the course number (+4), then screen 7 */
/* From rr-decomp src/fn/func_8001F0FC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern s32 D_8012D088, D_801E91C0, D_80173300; extern s16 D_8007C25A[]; extern u16 D_80173310, D_801733C0;
extern s16 D_8012CF90, D_801D77B0, D_801E91A8, D_801E90C0, D_801D7E18, D_801E91B0, D_801E90A8, D_801D35C8, D_801733B8, D_8007C210, D_8012CDB8, D_801D34F8;
void SetDispMask(s32); void gfx_init(s32, s32, s32); void tex_bank_set(s32); void race_setup_lights(void); void obj_draw_setup(s32);
void race_setup_menu_init(void) {
    SetDispMask(0);
    gfx_init(0x60, 0x80, 0xC0);
    tex_bank_set(-1);
    race_setup_lights();
    D_8012D088 = 0;
    obj_draw_setup(3);
    D_80173310 = 0;
    D_8012CF90 = 0;
    D_801D77B0 = 4;
    D_801E91A8 = 0;
    D_801E90C0 = 0;
    D_801D7E18 = 0;
    D_801E91B0 = 8;
    if (D_8007C25A[0] == 12) D_8007C25A[0] = -1;
    D_801E91C0 = D_8007C25A[0] << 16;
    D_801E90A8 = ((D_801733C0 & 0xF) == 0xF) ? 8 : 4;
    D_80173300 = D_801D35C8 ? 12 : 4;
    if (D_801733B8) {
        D_801733B8 = 0;
        D_8007C210 += 4;
    }
    D_8012CDB8 = 0x80;
    D_801D34F8 = 7;
}
