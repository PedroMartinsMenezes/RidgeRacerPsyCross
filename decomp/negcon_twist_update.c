/* 0x80030AB4: Screen 0x24: NeGcon twist setting D_8012D0B0 (0..3, left / right), cancel restores it and goes to 0x11, confirm goes to screen 0x27; negcon_twist_draw */
/* From rr-decomp src/fn/func_80030AB4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern u16 D_801D77D0;
extern u16 D_8007B1E8;      /* frame counter */
extern u16 D_801D35AE[];    /* pad: pressed this frame */
extern u16 D_8012CDB0;      /* the setting when the screen opened */
extern s16 D_8012D0B0;      /* the twist setting (0..3) */
extern s16 D_801D34F8;      /* the game screen */
extern u8  D_801D35A9;      /* pad type */
extern s32 D_801E91D8;
void menu_music_update(s32 on);
void sfx_start(s32 n);
void negcon_twist_draw(void);
void controller_model_draw(s32 n);
void menu_background_draw(s32 colour);

void negcon_twist_update(void) {
    s32 unused[1];
    menu_music_update(1);
    if (!D_801D77D0) {
        D_8007B1E8++;
        if (D_801D35AE[0] & 0x90) {         /* back: the old setting */
            D_8012D0B0 = D_8012CDB0;
            sfx_start(0x24);
            D_801D34F8 = 0x11;
        }
        if (D_801D35AE[0] & 0x860) {        /* OK */
            sfx_start(0x2D);
            D_801D34F8 = 0x27;
        }
        if ((D_801D35AE[0] & 0x8000) && D_8012D0B0 > 0) {   /* Left */
            D_8012D0B0--;
            sfx_start(0x21);
        }
        if ((D_801D35AE[0] & 0x2000) && D_8012D0B0 < 3) {   /* Right */
            D_8012D0B0++;
            sfx_start(0x2C);
        }
        if (D_801D35A9 != 0x23) {           /* not a NeGcon any more */
            D_801D34F8 = 0x11;
            D_8012D0B0 = D_8012CDB0;
        }
    }
    D_801E91D8 = -0x380;
    negcon_twist_draw();
    controller_model_draw(1);
    menu_background_draw(0x1D8);
}
