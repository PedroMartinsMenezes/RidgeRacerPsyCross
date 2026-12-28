/* 0x8002A498: HUD: (t) the results panel over the replay: dr_env_add_full, each lap time (hud_time at x 112, the lap number at x 88, the best lap brighter), the total time at (112, 96) (brighter when it is the course record), the LAP / TOTAL labels, the finishing place (hud_draw_place, D_8007C324), on a dark tile that opens from frame 60 and closes from 210 (height up to 96), clipped with dr_env_add_clipped */
/* From rr-decomp src/fn/func_8002A498.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u32 tag; u32 code[2]; } DR_MODE;
typedef struct { u8 pad[0x76]; s16 cur; u8 pad2[4]; s16 nlaps; u8 pad3[0x1A]; s32 laps[1]; } Car;
extern u32 *D_8012CF68;     /* the frame buffer block (ordering table first) */
#define SCR (*GADDR(GPTR(void) *, 0x1F800000))   /* the primitive cursor */
extern Car D_8007C2B0;      /* the player car + 0x58 */
extern s32 D_8012CD38[][2][4];  /* best totals */
extern s32 D_8012D088, D_801D77C8;
extern s16 D_801733B8, D_8007C210, D_8007C324;
extern s32 D_80077128[];
void *dr_env_add_full(void *ot, void *dr);
void  hud_time(s32 x, s32 y, s32 t, s32 colour, s32 scale);
void  hud_label(s32 x, s32 y, char *text, s32 colour);
void *hud_add_sprite(void *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 c);
void *hud_draw_place(void *ot, void *p, s32 x, s32 y, s32 place);
void *hud_add_tile(void *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
void *dr_env_add_clipped(void *ot, void *dr, s32 dy, s32 h);
u16   GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void  SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, void *tw);
void  AddPrim(void *ot, void *p);

/* the race results: lap times, total (bright when a record), place, and the panel opening with t */
void hud_draw_race_results(s32 t)
{
    char buf[0x68];
    u32 *ot;
    void *p;
    Car *car;
    s32 i, x, y, col, h;
    ot = D_8012CF68 + 0x2DB;
    SCR = dr_env_add_full(ot, SCR);
    buf[1] = 0;
    x = 0x10;
    car = &D_8007C2B0;
    y = 0x10;
    for (i = 0; i < car->nlaps - 1; i++) {
        col = 0x64;
        if (car->cur == i) {
            col = 0x7F;
        }
        hud_time(x + 0x60, (i + 8) * 8, car->laps[i], col, 1000);
        buf[0] = i + '1';
        hud_label(x + 0x48, (i + 8) * 8, buf, col);
    }
    col = 0x64;
    if (D_8012CD38[D_8012D088][D_801733B8][D_8007C210 - 1] == D_801D77C8) {
        col = 0x7F;
    }
    hud_time(x + 0x60, 0x60, D_801D77C8, col, 1000);
    p = SCR;
    p = hud_add_sprite(ot, p, x + 8, y + 0x30, 0x38, 8, 0, 0x58, 0xBD);
    p = hud_add_sprite(ot, p, x + 8, y + 0x50, 0x48, 8, 0, 0x50, 0xBD);
    p = hud_draw_place(ot, p, x + 0x3C, y + 8, D_8007C324);
    h = (t < 210 ? t - 60 : 420 - t) * 2;
    if (h > 96) {
        h = 96;
    }
    if (h < 0) {
        h = 0;
    }
    if (h > 0) {
        p = hud_add_tile(ot, p, x, (y + 0x30) - (h >> 1), 0xA8, h, 0, 0, 0);
    }
    SetDrawMode((DR_MODE *)p, 0, 1, GetTPage(0, 0, 0x140, 0), D_80077128);
    AddPrim(ot, p);
    SCR = dr_env_add_clipped(ot, (DR_MODE *)p + 1, (y + 0x30) - (h >> 1), h);
}
