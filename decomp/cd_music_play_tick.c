/* 0x8003A2C8: CD-DA music, state 0: on request CdControlB(CdlPlay); then CdReady reports (position, track end -> play again) and the volume fade (D_8007729E) */
/* From rr-decomp src/fn/func_8003A2C8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 val0, val1, val2, val3; } CdlATV;
extern s16    D_8007729C;   /* the track (-1: none) */
extern s16    D_8007729E;   /* the volume fade step (0: none) */
extern u8     D_80173440;   /* 1 play armed, 2 playing, 0 ended */
extern s32    D_801734D0;   /* the last data byte CdReady gave */
extern CdlATV D_801D75F0;   /* the volume now */
extern CdlATV D_801D35C0;   /* the volume set */
void cd_music_apply_volume(void);
s32  CdControlB(s32 com, u8 *param, u8 *result);
s32  CdReady(s32 mode, u8 *result);
s32  CdMix(CdlATV *vol);

#define FADE(f) \
    v = D_801D75F0.f + D_8007729E; \
    if (v < 0) v = 0; \
    if (v > D_801D35C0.f) v = D_801D35C0.f; \
    D_801D75F0.f = v;

/* cd_music_update's state 0: start the play armed, follow the drive, fade the volume */
void cd_music_play_tick(void)
{
    u8 res[8];
    s32 r;
    s16 v;
    if (D_8007729C == -1) {
        return;
    }
    if (D_80173440 == 1) {
        cd_music_apply_volume();
        CdControlB(3, 0, 0);        /* CdlPlay */
        D_80173440 = 2;
        return;
    }
    r = CdReady(1, res);
    if (r == 1) {
        D_801734D0 = res[0];
    } else if (r == 4) {            /* CdlDataEnd: the track ended */
        D_80173440 = 0;
    } else {
        D_80173440 = r | 0x80;
    }
    if (D_8007729E) {
        FADE(val0)
        FADE(val1)
        FADE(val2)
        FADE(val3)
        CdMix(&D_801D75F0);
        if (D_801D75F0.val0 == 0 && D_801D75F0.val1 == 0 && D_801D75F0.val2 == 0 && D_801D75F0.val3 == 0) {
            D_8007729E = 0;
        }
        if (D_801D75F0.val0 == D_801D35C0.val0 && D_801D75F0.val1 == D_801D35C0.val1
            && D_801D75F0.val2 == D_801D35C0.val2 && D_801D75F0.val3 == D_801D35C0.val3) {
            D_8007729E = 0;
        }
    }
}
