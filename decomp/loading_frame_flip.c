/* 0x8002E490: Loading: waits 200 hblanks, vsync_overrun_stats, VSync(0), input_update, shows the other drawing buffer, sfx_delayed_update (every CD step of the loader) */
/* From rr-decomp src/fn/func_8002E490.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u8 b[0x22BF4]; } FrameBuf;
extern FrameBuf D_8012D9AC[];   /* the two frame buffers' DISPENV (D_8012D950 + 0x5C) */
extern s32 D_801D7768;          /* the buffer drawn into */
void vsync_overrun_stats(void);
void input_update(void);
void sfx_delayed_update(void);
void PutDispEnv(void *env);
s32  VSync(s32 mode);

/* the loading screen's frame end: wait 200 hblanks, VSync, show the other buffer */
void loading_frame_flip(void) {
    do {

    } while (VSync(1) < 0xC8);
    vsync_overrun_stats();
    VSync(0);
    input_update();
    PutDispEnv(&D_8012D9AC[1 - D_801D7768]);
    sfx_delayed_update();
}
