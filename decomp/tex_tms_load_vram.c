/* 0x80037D38: Disc: a TMS (TIM list) into VRAM: each entry's CLUT and image with LoadImage, large images in 8 strips, loading frames between */
/* From rr-decomp src/fn/func_80037D38.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { u32 len; s16 x, y, w, h; u32 data[1]; } TimBlock;
void loading_frame_draw(void);
void loading_frame_flip(void);
s32  VSync(s32 mode);
void LoadImage(RECT *r, u32 *p);
void DrawSync(s32 mode);

/* a TIM list into VRAM behind the loading screen: big images in 8 strips, a frame shown between */
void tex_tms_load_vram(u32 *p)
{
    RECT r;
    s32 n;
    u32 *next;
    u32 *q;
    TimBlock *b;
    s32 i;

    loading_frame_draw();
    p++;
    while ((n = *p++) > 0) {
        if (VSync(1) >= 200) {
            loading_frame_flip();
            loading_frame_draw();
        }
        next = p + ((u32)n / 4);
        p++;
        if (*p++ & 8) {             /* a CLUT */
            b = (TimBlock *)p;
            r.x = b->x;
            r.y = b->y;
            r.w = b->w;
            r.h = b->h;
            LoadImage(&r, b->data);
            DrawSync(0);
            p += *p / 4;
        }
        b = (TimBlock *)p;
        r.x = b->x;
        r.y = b->y;
        r.w = b->w;
        r.h = b->h;
        if (r.w > 0 && r.h > 0) {
            if (r.w * r.h > 0x800) {
                q = b->data;
                r.h = b->h / 8;
                for (i = 0; i < 8; i++) {
                    LoadImage(&r, q);
                    DrawSync(0);
                    loading_frame_flip();
                    loading_frame_draw();
                    r.y += b->h / 8;
                    q += (b->h / 8 * r.w) / 2;
                }
            } else {
                LoadImage(&r, b->data);
                DrawSync(0);
            }
        }
        p = next;
    }
    loading_frame_flip();
}
