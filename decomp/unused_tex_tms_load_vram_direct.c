/* 0x80037B24: Disc (unused): a TMS (TIM list) into VRAM with LoadImage, CLUT then image, no loading frames */
/* From rr-decomp src/fn/func_80037B24.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

void LoadImage(RECT *r, u32 *p);
void DrawSync(s32 mode);

/* a TIM list straight into VRAM: each one's CLUT (when it has one) and image */
void unused_tex_tms_load_vram_direct(u32 *p) {
    RECT r;
    u32 *next;
    u32 n;
    s16 *q;
    p++;
    while ((s32)(n = *p++) > 0) {
        next = p + (n >> 2);
        p++;
        if (*p++ & 8) {             /* a CLUT */
            q = (s16 *)p;
            r.x = q[2];
            r.y = q[3];
            r.w = q[4];
            r.h = q[5];
            LoadImage(&r, p + 3);
            DrawSync(0);
            p += *p >> 2;
        }
        q = (s16 *)p;
        r.x = q[2];
        r.y = q[3];
        r.w = q[4];
        r.h = q[5];
        if (r.w > 0 && r.h > 0) {
            LoadImage(&r, p + 3);
            DrawSync(0);
        }
        p = next;
    }
}
