/* 0x80020524: Track: selects the track point table for a car's route (0x8005B84C / 0x8005A44C, 0x100 points; 0x8005CC4C, 0x170) into D_801733D8 / D_801E90E0 */
/* From rr-decomp src/fn/func_80020524.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u8 _0[0x9C]; s16 h9C; } Car;
extern s16 D_801D77B8, D_8007C210; extern void *D_801733D8; extern s32 D_801E90E0;
extern u8 D_8005B84C[], D_8005A44C[], D_8005CC4C[];
void track_points_select(Car *p) {
    s32 n;
    if (D_801D77B8 == 0) {
        if (p->h9C == 0) { D_801733D8 = D_8005B84C; D_801E90E0 = 0x100; }
        else if (D_8007C210 < 3) { D_801733D8 = D_8005A44C; D_801E90E0 = 0x100; }
        else { D_801733D8 = D_8005CC4C; D_801E90E0 = 0x170; }
    } else if (D_8007C210 < 3) { D_801733D8 = D_8005A44C; D_801E90E0 = 0x100; }
    else { D_801733D8 = D_8005CC4C; D_801E90E0 = 0x170; }
}
