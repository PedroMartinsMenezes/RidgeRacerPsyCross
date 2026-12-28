/* 0x80032A54: Disc: finds the files (TEX0..4.TMS, MAP.RRM, OBJ.RRO, IDX.HED), starts the loading minigame and reads them: TEX4, TEX0..3 into VRAM (tex_tms_load_vram; TEX1 / TEX2 also stored as RAM banks 0 / 1), tex_bank_state_init, MAP.RRM (map_index_build), OBJ.RRO after it (obj_models_index), IDX.HED (track_idx_init) */
/* From rr-decomp src/fn/func_80032A54.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 pos[4]; u32 size; char name[12]; } File;   /* CdlFILE as the game declares it */
extern char *D_800747BC, *D_800747C0, *D_800747C4, *D_800747C8;   /* the file names */
extern char *D_800747CC, *D_800747D0, *D_800747D4, *D_800747D8;
extern s32 D_8012CFB0;
extern s32 D_8007B1BC[];    /* the loading screen's progress */
extern u32 D_8007C520[];    /* the load buffer */
extern u32 D_8007B200[];    /* IDX.HED */
extern s32 D_80173318;      /* number of models */
s32  CdSearchFile(File *f, char *name);
void disc_fatal_error(void);
void loading_start(void);
s32  cd_read_file(File *f, u32 *buf);
void tex_tms_load_vram(u32 *tims);
void tex_bank_store(s32 bank);
void tex_bank_state_init(void);
void map_index_build(u32 *map);
s32  obj_models_index(u32 *file);
void track_idx_init(u32 *idx);

/* boot: every game file found on the disc, then read behind the loading screen:
 * the textures (three scenery banks), MAP.RRM, OBJ.RRO, IDX.HED */
void disc_load_game_files(void)
{
    File f[8];
    s32 n;
    if (!CdSearchFile(&f[0], D_800747C8)) disc_fatal_error();
    if (!CdSearchFile(&f[1], D_800747CC)) disc_fatal_error();
    if (!CdSearchFile(&f[2], D_800747D0)) disc_fatal_error();
    if (!CdSearchFile(&f[3], D_800747D4)) disc_fatal_error();
    if (!CdSearchFile(&f[4], D_800747D8)) disc_fatal_error();
    if (!CdSearchFile(&f[5], D_800747BC)) disc_fatal_error();
    if (!CdSearchFile(&f[6], D_800747C0)) disc_fatal_error();
    if (!CdSearchFile(&f[7], D_800747C4)) disc_fatal_error();
    D_8012CFB0 = 0;
    loading_start();
    D_8007B1BC[0] = 0;
    cd_read_file(&f[4], D_8007C520);
    tex_tms_load_vram(D_8007C520);
    D_8012CFB0 = 1;
    D_8007B1BC[0] = 0;
    cd_read_file(&f[0], D_8007C520);
    tex_tms_load_vram(D_8007C520);
    D_8007B1BC[0] = 1;
    cd_read_file(&f[1], D_8007C520);
    tex_tms_load_vram(D_8007C520);
    tex_bank_store(0);
    D_8007B1BC[0] = 2;
    cd_read_file(&f[2], D_8007C520);
    tex_tms_load_vram(D_8007C520);
    tex_bank_store(1);
    D_8007B1BC[0] = 3;
    cd_read_file(&f[3], D_8007C520);
    tex_tms_load_vram(D_8007C520);
    tex_bank_state_init();
    D_8007B1BC[0] = 4;
    n = cd_read_file(&f[5], D_8007C520);
    n = (n + 3) / 4 * 4;
    map_index_build(D_8007C520);
    D_8007B1BC[0] = 5;
    cd_read_file(&f[6], (u32 *)((u8 *)D_8007C520 + n));
    D_80173318 = obj_models_index((u32 *)((u8 *)D_8007C520 + n));
    D_8007B1BC[0] = 6;
    cd_read_file(&f[7], D_8007B200);
    track_idx_init(D_8007B200);
}
