/* 0x8002E5E8: Loading: counters cleared, galaxian_init, display on, gfx_init, the first loading frame */
/* From rr-decomp src/fn/func_8002E5E8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 b[0x22BF4]; } FrameBuf;
extern FrameBuf D_8012D9AC[];   /* the two frame buffers' DISPENV (D_8012D950 + 0x5C) */
extern s32 D_8007C4E0;
extern s32 D_8012CFC8;          /* frame counter */
extern s32 D_801D7768;          /* the buffer drawn into */
void gfx_init(s32 a, s32 b, s32 c);
void galaxian_init(void);
void loading_frame_draw(void);
void input_update(void);
void SetDispMask(s32 mask);
void PutDispEnv(void *env);
s32  VSync(s32 mode);

/* the loading screen (Galaxian) starts: first frame drawn and shown */
void loading_start(void) {
    D_8007C4E0 = 0;
    D_8012CFC8 = 0;
    galaxian_init();
    SetDispMask(1);
    gfx_init(0, 0, 0);
    loading_frame_draw();
    do {

    } while (VSync(1) < 0xC8);
    VSync(0);
    input_update();
    PutDispEnv(&D_8012D9AC[1 - D_801D7768]);
}
