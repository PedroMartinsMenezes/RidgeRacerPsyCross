/* 0x8002989C: Rendering: (ot, p) a DR_ENV with the current drawing buffer's whole DRAWENV (D_8012D950 + buffer * 0x22BF4; one field cleared) added to the OT; returns p + 0x40. Undoes a dr_env_add_clipped */
/* From rr-decomp src/fn/func_8002989C.c (MIT License, Copyright (c) 2026 kazuyette;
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

/* the frame's draw environment without the background clear, as a packet */
DR_ENV *dr_env_add_full(void *ot, DR_ENV *dr) {
    DRAWENV env;
    env = D_8012D950[D_801D7768].draw;
    env.isbg = 0;
    SetDrawEnv(dr, &env);
    AddPrim(ot, dr++);
    return dr;
}
