/* 0x80032D50: Sound: reads RR.VH and RR.VB (cd_read_file) and opens the bank (sound_vab_open), printf ss_init error on failure (from game_init) */
/* From rr-decomp src/fn/func_80032D50.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

extern char D_8001070C[];   /* "VAB open error" */
extern s32  D_800747DC;     /* the .VH file's name */
extern s32  D_800747E0;     /* the .VB file's */
extern u8   D_8007C520[];   /* VB buffer */
extern u8   D_801D9098[];   /* VH buffer */
void cd_read_file(CdlFILE *f, void *buf);
void disc_fatal_error(void);
s32  sound_vab_open(void *vh, void *vb);
s32  CdSearchFile(CdlFILE *f, s32 name);
s32  printf(char *fmt);

/* the sound bank: VH and VB read from the disc, then the VAB opened */
void sound_load(void) {
    CdlFILE file;

    if (CdSearchFile(&file, D_800747DC) == 0) {
        disc_fatal_error();
    }
    cd_read_file(&file, D_801D9098);
    if (CdSearchFile(&file, D_800747E0) == 0) {
        disc_fatal_error();
    }
    cd_read_file(&file, D_8007C520);
    if (sound_vab_open(D_801D9098, D_8007C520) != 0) {
        printf(D_8001070C);
    }
}
