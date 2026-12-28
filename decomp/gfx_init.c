/* 0x80013338: Rendering: (r, g, b) ResetGraph(1), InitGeom, SetGeomOffset(160, 120), SetGeomScreen(320), the two 320x240 draw / display environments of the double buffer (D_8012D950 and D_80150544, 0x22BF4 bytes apart), each clearing to (r, g, b) with dithering, then hud_static_prims_init for both buffers; called by 17 screens when they start */
/* From rr-decomp src/fn/func_80013338.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { RECT clip; s16 ofs[2]; RECT tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; u32 dr_env[16]; } DRAWENV;
typedef struct { RECT disp, screen; u8 isinter, isrgb24, pad0, pad1; } DISPENV;
typedef struct { DRAWENV draw; DISPENV disp; u8 rest[0x22BF4 - sizeof(DRAWENV) - sizeof(DISPENV)]; } Buf;
extern Buf D_8012D950[];
void ResetGraph(s32); void InitGeom(void); void SetGeomOffset(s32, s32); void SetGeomScreen(s32);
void SetDefDrawEnv(DRAWENV *, s32, s32, s32, s32); void SetDefDispEnv(DISPENV *, s32, s32, s32, s32); void hud_static_prims_init(s32);
void gfx_init(s32 r, s32 g, s32 b) {
    s32 i;
    ResetGraph(1);
    InitGeom();
    SetGeomOffset(160, 120);
    SetGeomScreen(320);
    SetDefDrawEnv(&D_8012D950[0].draw, 0, 0, 320, 240);
    SetDefDrawEnv(&D_8012D950[1].draw, 0, 240, 320, 240);
    SetDefDispEnv(&D_8012D950[0].disp, 0, 240, 320, 240);
    SetDefDispEnv(&D_8012D950[1].disp, 0, 0, 320, 240);
    for (i = 0; i < 2; i++) {
        D_8012D950[i].draw.dtd = 1;
        D_8012D950[i].draw.isbg = 1;
        D_8012D950[i].draw.r0 = r;
        D_8012D950[i].draw.g0 = g;
        D_8012D950[i].draw.b0 = b;
    }
    hud_static_prims_init(0);
    hud_static_prims_init(1);
}
