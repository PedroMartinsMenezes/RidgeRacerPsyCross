/* 0x800308B8: Screen 0x22 (from key_config_menu with the NeGcon): display off, gfx_init, key_config_lights, obj_draw_setup(4), the current centre values (D_801D7808, D_8012CFF8..FC) kept to restore and cleared, D_8012CDB0 = D_8012D0B0, screen 0x23 */
/* From rr-decomp src/fn/func_800308B8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern u16 D_80173310, D_801D7808, D_8012CFF8[3], D_8012D0B0;
extern s16 D_801D34F8, D_80173430, D_8007C500, D_8007C502, D_8007C504, D_8012CDB0;
extern s32 D_801E91E0, D_801E91D8, D_801E9168, D_801D9050;
void SetDispMask(s32); void gfx_init(s32, s32, s32); void key_config_lights(void); void obj_draw_setup(s32);
void negcon_config_init(void) {
    SetDispMask(0);
    gfx_init(0, 0, 0);
    key_config_lights();
    obj_draw_setup(4);
    D_80173430 = D_801D7808;
    D_8007C500 = D_8012CFF8[0];
    D_8007C502 = D_8012CFF8[1];
    D_8007C504 = D_8012CFF8[2];
    D_8012CDB0 = D_8012D0B0;
    D_80173310 = 0;
    D_801E91E0 = 0;
    D_801E91D8 = 0;
    D_801E9168 = 0;
    D_801D9050 = 0;
    D_801D7808 = 0;
    D_8012CFF8[0] = 0;
    D_8012CFF8[1] = 0;
    D_8012CFF8[2] = 0;
    D_801D34F8 = 0x23;
}
