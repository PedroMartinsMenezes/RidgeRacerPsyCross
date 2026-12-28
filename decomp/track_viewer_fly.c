/* 0x80018480: Debug: track viewer camera: moves the track position D_801D7620 by the speed D_8007C208 (wrapped on D_801E90E0 points), up / down (0x2000 / 0x8000) turn the heading D_801D907C, track_pose_at puts the camera on the track, 0x28 above it */
/* From rr-decomp src/fn/func_80018480.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern u16 D_801D35A8[];    /* pad: [1] held buttons */
extern s32 D_801D9068[];    /* camera: x, y, z, pad, pitch, heading, roll */
extern s32 D_801D7620;      /* the camera's distance along the track */
extern s32 D_8007C208;      /* fly speed */
extern s32 D_801E90E0;      /* track length (in 0x100 units) */
void track_pose_at(s32 dist, s32 side, void *pos, void *angles);

void track_viewer_fly(void) {
    s32 unused[12];
    if (D_801D35A8[1] & 0x2000) {       /* Right */
        D_801D9068[5] += 16;
    }
    if (D_801D35A8[1] & 0x8000) {       /* Left */
        D_801D9068[5] -= 16;
    }
    D_801D7620 += D_8007C208;
    D_801D7620 = (D_801D7620 + (D_801E90E0 << 16)) % (D_801E90E0 << 8);
    track_pose_at(D_801D7620, 0, D_801D9068, &D_801D9068[4]);
    D_801D9068[1] -= 40;
}
