/* 0x80037478: Scenery texture banks: level 0..256 for a track position, a +-0x200 blend around the zone points D_80173480 / D_80173488; before the race (D_801D9060 < 3) fixed by the course direction */
/* From rr-decomp src/fn/func_80037478.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
extern s16 D_801D9060, D_801733B8; extern s32 D_80173480, D_80173488, D_80173490;
s32 track_pos_diff(s32, s32);
s32 tex_bank_level(s32 a) {
    s32 d1, d2, r;
    if (D_801D9060 < 3) return (D_801733B8 == 0) << 8;
    d1 = track_pos_diff(D_80173480, a);
    d2 = track_pos_diff(D_80173488, a);
    if ((u32)(d1 + 0x200) <= 0x400) r = (d1 + 0x200) / 2 / 2;
    else if ((u32)(d2 + 0x200) <= 0x400) r = (0x200 - d2) / 2 / 2;
    else if (d1 > 0) {
        if (D_80173490 > 0) r = (d2 < 0) ? 0x100 : 0;
        else r = 0x100;
    } else if (D_80173490 < 0) r = (d2 < 1) << 8;
    else r = 0;
    return r;
}
