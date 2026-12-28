/* 0x8003A1D8: CD-DA music: CdControlF(0x16 seek, the track's TOC position at D_801D3500) and state 4 (seeking), or none past the last track */
/* From rr-decomp src/fn/func_8003A1D8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 minute, second, sector, track; } CdlLOC;
extern s16    D_8007729C;   /* the track asked for (-1: none) */
extern s8     D_800772A0;   /* cd_music_update's state */
extern CdlLOC D_801D3500[]; /* the TOC: start of each track */
extern s16    D_801D9048;   /* number of tracks */
extern s32    D_801E9098;
void CdControlF(s32 com, void *param);

void cd_music_seek(s16 track) {
    if (D_801D9048 < track) {
        D_8007729C = -1;
        return;
    }
    D_8007729C = track;
    CdControlF(0x16, &D_801D3500[track]);     /* CdlSeekP */
    D_800772A0 = 4;
    D_801E9098 = (s32)track;
}
