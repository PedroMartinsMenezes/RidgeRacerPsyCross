/* 0x8002E528: Loading: the next drawing buffer, ClearOTag, galaxian_draw, PutDrawEnv, DrawOTag, DrawSync */
/* From rr-decomp src/fn/func_8002E528.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    u8 draw[0x70];              /* DRAWENV */
    u8 ot[0xB70 - 0x70];        /* the ordering table (0x2C0 entries) */
    u8 prims[0x22BF4 - 0xB70];  /* the primitive area */
} FrameBuf;

extern s32       D_8012CFC8;    /* frame counter */
extern s32       D_801D7768;    /* the buffer drawn into */
extern FrameBuf  D_8012D950[];  /* the two frame buffers */
extern FrameBuf *D_8012CF68;    /* the one drawn into */
void ClearOTag(void *ot, s32 n);
void galaxian_draw(void);
void PutDrawEnv(void *env);
void DrawOTag(void *ot);
void DrawSync(s32 mode);

#define SCRATCH_CURSOR  (*GADDR(GPTR(u8) *, 0x1F800000))   /* next free primitive */

/* one frame of the loading screen (the Galaxian minigame), drawn at once */
void loading_frame_draw(void) {
    s32 i = D_8012CFC8++ & 1;
    D_801D7768 = i;
    D_8012CF68 = &D_8012D950[i];
    SCRATCH_CURSOR = D_8012CF68->prims;
    ClearOTag(D_8012CF68->ot, 0x2C0);
    galaxian_draw();
    PutDrawEnv(D_8012CF68->draw);
    DrawOTag(D_8012CF68->ot);
    DrawSync(0);
}
