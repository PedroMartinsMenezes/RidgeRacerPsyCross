/* 0x8003E5F8: Menu: draws the records page: the choices and the best times (time_format) of each course */
/* From rr-decomp src/fn/func_8003E5F8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct { u32 tag; u32 code[2]; } DR_MODE;
typedef struct { char name[4]; s32 time; s32 car; } Rec;
typedef struct { u8 u, v; s16 clut; } CarIcon;
extern u32     *D_8012CF68; /* the frame buffer block (ordering table first) */
extern DR_MODE *D_1F800000; /* the scratchpad's primitive cursor */
extern s32      D_8007C200; /* the button under the cursor */
extern s32      D_801D7634; /* the best lap */
extern u16      D_80173310; /* frame counter (blinks it) */
extern s32      D_80077128[];
extern Rec      D_8007C488[];   /* the six records */
extern CarIcon  D_800592F8[];
extern char    *D_80075554[];   /* "1ST".."6TH" */
void *hud_add_sprite(void *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 c);
u16   GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void  SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, void *tw);
void  AddPrim(void *ot, void *p);
void  text_draw_font16(s32 x, s32 y, char *text, s32 colour);
char *time_format(char *buf, s32 t);

/* the records page: the six best times with their cars and initials, the best lap;
 * mode = the records menu (title and the three buttons) */
void records_draw(s32 mode)
{
    char buf[24];
    u32 *ot = D_8012CF68 + 0x2DA;
    DR_MODE *p, *dm;
    s32 tp, i, x, y, c;
    Rec *e;
    s32 j;
    CarIcon *ic;

    tp = GetTPage(0, 0, 0x340, 0x100);
    y = 0x36;
    x = 0x18;
    if (!mode) {
        y = 0x46;
    }
    p = D_1F800000;
    if (mode) {
        dm = (DR_MODE *)hud_add_sprite(ot, p, 0x60, 0x10, 0x80, 0x18, 0x80, 0x58, 0xBA);
        p = dm;
        SetDrawMode(dm, 0, 1, GetTPage(0, 0, 0x340, 0x100), D_80077128);
        dm++;
        AddPrim(ot, p);
        p = dm;
        c = 0x1B3;
        if (D_8007C200 == 0 && (D_80173310 & 8)) {
            c = 0x1B4;
        }
        p = (DR_MODE *)hud_add_sprite(ot, p, 0x20, 0xD0, 0x38, 0x10, 0xB0, 0x70, c);
        c = 0x1B3;
        if (D_8007C200 == 1 && (D_80173310 & 8)) {
            c = 0x1B4;
        }
        p = (DR_MODE *)hud_add_sprite(ot, p, 0x84, 0xD0, 0x38, 0x10, 0x78, 0x70, c);
        c = 0x1B3;
        if (D_8007C200 == 2 && (D_80173310 & 8)) {
            c = 0x1B4;
        }
        dm = (DR_MODE *)hud_add_sprite(ot, p, 0xE8, 0xD0, 0x38, 0x10, 0xA8, 0x60, c);
        p = dm;
        SetDrawMode(dm, 0, 1, GetTPage(0, 0, 0x2C0, 0x100), D_80077128);
        dm++;
        AddPrim(ot, p);
        p = dm;
    }
    for (e = D_8007C488, i = -8; i < 0x70; i += 20, e++) {
        ic = &D_800592F8[e->car];
        p = (DR_MODE *)hud_add_sprite(ot - 1, p, x + 0xEA, y + i, 0x30, 0x20, ic->u, ic->v, ic->clut);
    }
    dm = p;
    SetDrawMode(dm, 0, 1, GetTPage(0, 0, 0x280, 0x100), D_80077128);
    dm++;
    AddPrim(ot - 1, p);
    p = dm;
    if (!mode) {
        p = (DR_MODE *)hud_add_sprite(ot, p, 0x40, 0x1C, 0xC0, 0x18, 0, 0x40, 0xC0);
    }
    dm = (DR_MODE *)hud_add_sprite(ot, p, 0x20, y + 0x7E, 0x68, 0x10, 0x50, 0x30, 0xC1);
    p = dm;
    SetDrawMode(dm, 0, 1, tp, D_80077128);
    dm++;
    AddPrim(ot, p);
    D_1F800000 = dm;
    for (e = D_8007C488, j = 0; j < 6; j++, e++) {
        text_draw_font16(x - 8, y + j * 20, D_80075554[j], 0x7C);
        text_draw_font16(x + 0x30, y + j * 20, time_format(buf, e->time), 0xC5);
        text_draw_font16(x + 0xB8, y + j * 20, e->name, -1);
    }
    text_draw_font16(0x92, y + 0x7E, time_format(buf, D_801D7634), 0x78);
}
