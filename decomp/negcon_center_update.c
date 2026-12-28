/* 0x8003099C: Screen 0x23: NeGcon neutral position: START stores the analog bytes of the pad (D_80173174..77, twist - 0x80) as the centre and goes to screen 0x24 (sfx 0x2D); another controller (D_801D35A9 != 0x23) back to screen 0x11; negcon_center_draw, controller_model_draw, menu_background_draw */
/* From rr-decomp src/fn/func_8003099C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern u16 D_801D77D0;
extern u16 D_80173310;      /* frames since the screen opened */
extern u16 D_8007B1E8;      /* frame counter */
extern u16 D_801D35A8[];    /* pad: [0] type byte 1, [3] pressed */
extern s16 D_801D7808;      /* NeGcon twist centre */
extern s16 D_8012CFF8[];    /* NeGcon I, II, L centres */
extern s16 D_801D34F8;      /* the game screen */
extern u8  D_80173174[];    /* the pad's analog bytes */
void menu_music_update(s32 on);
void SetDispMask(s32 mask);
void sfx_start(s32 n);
void negcon_center_draw(void);
void controller_model_draw(s32 n);
void menu_background_draw(s32 colour);

/* screen 0x23: START takes the NeGcon's current position as its centre */
void negcon_center_update(void) {
    menu_music_update(1);
    if (!D_801D77D0) {
        if (D_80173310++ == 2) {
            SetDispMask(1);
        }
        D_8007B1E8++;
        if (D_801D35A8[3] & 0x800) {
            D_801D7808 = D_80173174[0] - 0x80;
            D_8012CFF8[0] = D_80173174[1];
            D_8012CFF8[1] = D_80173174[2];
            D_8012CFF8[2] = D_80173174[3];
            sfx_start(0x2D);
            D_801D34F8 = 0x24;
        }
        if (((u8 *)D_801D35A8)[1] != 0x23) {   /* not a NeGcon any more */
            D_801D34F8 = 0x11;
        }
    }
    negcon_center_draw();
    controller_model_draw(0);
    menu_background_draw(0x1D8);
}
