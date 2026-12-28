/* 0x80029978: Render: adds a DR_ENV packet with this frame's draw environment (0x8012D950 per buffer) moved down by dy and dh high; returns the next free packet */
/* From rr-decomp src/fn/func_80029978.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { u32 tag; u32 code[15]; } DR_ENV;
typedef struct {
    RECT clip; s16 ofs[2]; RECT tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0;
    DR_ENV dr_env;
} DRAWENV;
typedef struct { DRAWENV draw; u8 rest[0x22BF4 - sizeof(DRAWENV)]; } FrameBuf;

extern FrameBuf D_8012D950[];   /* the two frame buffers */
extern s32 D_801D7768;          /* the one drawn into */
void SetDrawEnv(DR_ENV *dr, DRAWENV *env);
void AddPrim(void *ot, void *p);

/* the frame's draw environment, no background clear, clipped to h rows from dy */
DR_ENV *dr_env_add_clipped(void *ot, DR_ENV *dr, s32 dy, s32 h) {
    DRAWENV env;
    env = D_8012D950[D_801D7768].draw;
    env.isbg = 0;
    env.clip.h = h;
    env.clip.y += dy;
    SetDrawEnv(dr, &env);
    AddPrim(ot, dr++);
    return dr;
}
