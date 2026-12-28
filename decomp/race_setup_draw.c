/* 0x8001E470: Menu: draws the race setup screen: the items and their values (course, transmission shifter, car with its spec chart, music), the cursor box, blinking while editing */
/* From rr-decomp src/fn/func_8001E470.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u32 w[3]; } DM;   /* DR_MODE */
typedef struct { GPTR(DM) prim; } SPad;
#define SP GADDR(SPad *, 0x1F800000)   /* the primitive cursor */
extern u8 D_80010264[], D_80010278[];
typedef struct { u8 u, v; s16 c; } Ent;
extern Ent D_800592F8[];
extern s16 D_80077128[];
extern u8 D_80077178[];
extern u16 D_8007B1E8;
extern s16 D_8007C210, D_8007C25A, D_8007C2D8[];
extern u8 *D_8012CF68;
extern s16 D_8012CF90;
extern s32 D_80173300;
extern s16 D_801733C0, D_801D34E0;
extern u8 D_801D35A9;
extern s16 D_801D77B0, D_801D77D8, D_801E90A8, D_801E90C0, D_801E91C2;
void AddPrim(void *, void *);
s32 GetTPage(s32, s32, s32, s32);
void *menu_box_draw(void *, void *, s32, s32, s32);
void *setup_music_draw(void *, void *, s32, s32, s32);
void setup_shifter_draw(s32, s32);
void setup_course_text(s32);
void setup_car_draw(s32);
void car_spec_chart_draw(void);
void hud_label(s32, s32, u8 *, s32);
void *hud_add_sprite(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void *hud_add_sprite_flip(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32);
void *hud_add_tile(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void SetDrawMode(void *, s32, s32, s32, void *);
void race_setup_draw(void) {
    s32 tpage;
    s32 f30;
    s32 f38;
    s32 flag;
    u8 *ot;
    DM *p, *dm;
    Ent *e;
    s32 i, y, c;
    ot = D_8012CF68 + 0xB68;
    tpage = (u16)GetTPage(0, 0, 0x280, 0x100);
    f30 = 1;
    f38 = 1;
    if (D_8012CF90 != 0) {
        flag = D_8007B1E8 & 1;
    } else {
        flag = 0;
        if (D_801E90C0 != 0 || !(D_8007B1E8 & 8)) flag = 1;
    }
    p = SP->prim;
    i = (D_8007C210 - 1) & 3;
    p = hud_add_sprite(ot, p, 0x1C, 0x48, 0x28, 0x18, 0xC0, ((3 - i) * 3 + 0x14) * 8, 0x12A);
    i = D_8007C210 >= 3;
    p = hud_add_sprite(ot, p, 0x1A, 0x42, (i << 4) | 0x20, 0x20, i << 5, 0x80, 0x12B);
    if (D_8007C210 >= 5) {
        SP->prim = p;
        hud_label(0x1C, 0x58, D_80077178, 0x7F);
        hud_label(0x1D, 0x59, D_80077178, 0x11D);
        p = SP->prim;
    }
    p = hud_add_sprite(ot, p, 0x66, 0x48, 0x28, 0x18, 0, (13 - D_8007C2D8[0] * 3) * 8, 0x12A);
    c = (D_8007C25A + 13) % 13;
    e = &D_800592F8[c];
    p = hud_add_sprite(ot, p, 0xAD, 0x40, 0x30, 0x20, e->u, e->v, e->c);
    p = hud_add_sprite(ot, p, 0x108, 0x46, 0x10, 0x18, D_801D34E0 * 16 + 0x40, 0x28, 0x126);
    p = hud_add_sprite(ot, p, 0x10A, 0x48, 0x10, 0x18, D_801D34E0 * 16 + 0x40, 0x28, 0x11D);
    p = hud_add_sprite(ot, p, 0xF8, 0x44, 0x30, 0x20, 0x40, 0x40, 0x4F);
    if (D_801E90C0 == 0) {
        dm = p;
        SetDrawMode(dm, 0, 1, tpage, D_80077128);
        AddPrim(ot, dm++);
        p = dm;
        p = hud_add_sprite(ot, p, 0x56, 0x90, 0x40, 0x28, 0, 0x58, (D_801D77B0 == 4 && flag) ? 0x128 : 0x125);
        p = hud_add_tile(ot, p, 0x56, 0x90, 0x40, 0x28, 0, 8, 0x20);
        p = hud_add_sprite(ot, p, 0xA8, 0x90, 0x40, 0x28, 0x40, 0x58, (D_801D77B0 == 5 && flag) ? 0x128 : 0x124);
        p = hud_add_tile(ot, p, 0xA8, 0x90, 0x40, 0x28, 0, 8, 0x20);
        dm = p;
        SetDrawMode(dm, 0, 1, (u16)GetTPage(0, 0, 0x340, 0x100), D_80077128);
        dm++;
        AddPrim(ot, p);
        p = dm;
    }
    for (i = 0; i < 4; i++) {
        y = i * 0xE0 / 3 + 0x10;
        p = hud_add_sprite(ot, p, y, 0x18, 0x40, 0x28, i * 64, 0, 0x129 - (i == D_801D77B0 && flag != 0));
        p = hud_add_sprite(ot, p, y, 0x40, 0x40, 0x28, 0, 0x28, 0x129 - (i == D_801D77B0 && flag != 0));
        p = hud_add_tile(ot, p, y, 0x18, 0x40, 0x50, 0, 8, 0x20);
    }
    if (D_801E90C0 != 0) {
        switch (D_801D77B0) {
        case 0:
            SP->prim = p;
            setup_car_draw(D_8007C210);
            setup_course_text(D_8007C210);
            p = SP->prim;
            i = (D_8007C210 - 1) & 3;
            p = hud_add_sprite(ot, p, 0x58, 0xB8, 0x28, 0x18, 0xC0, ((3 - i) * 3 + 0x14) * 8, 0x12A);
            if ((D_801733C0 >> (D_8007C210 - 1)) & 1) {
                dm = p;
                SetDrawMode(dm, 0, 1, tpage, D_80077128);
                AddPrim(ot, dm++);
                p = dm;
                p = hud_add_sprite(ot, p, 0xB4, 0xC0, 0x38, 0x10, 0x80, 0x40, 0x1DF);
                p = hud_add_sprite(ot, p, 0xBC, 0xB8, 0x28, 0x20, 0x58, 0x40, 0x1DE);
                dm = p;
                SetDrawMode(dm, 0, 1, (u16)GetTPage(0, 0, 0x380, 0x100), D_80077128);
                dm++;
                AddPrim(ot, p);
                p = dm;
            }
            p = hud_add_tile(ot, p, 0x50, 0xB4, 0xA0, 0x34, 0, 8, 0x20);
            if (D_8007C210 == 1) f30 = 0;
            if (D_8007C210 == D_801E90A8) f38 = 0;
            break;
        case 1:
            p = menu_box_draw(ot, p, 0x58, 0x90, D_8007C2D8[0]);
            if (D_8007C2D8[0] != 0) f38 = 0;
            else f30 = 0;
            break;
        case 2:
            SP->prim = p;
            setup_shifter_draw(D_801E91C2, D_801E91C2 + 1);
            car_spec_chart_draw();
            p = SP->prim;
            if (D_8007C25A == -D_801D77D8) f30 = 0;
            else if (D_8007C25A == D_80173300 - 1) f38 = 0;
            break;
        case 3:
            p = setup_music_draw(ot, p, tpage, 0x40, 0x88);
            if (D_801D34E0 == 0) f30 = 0;
            else if (D_801D34E0 == 6) f38 = 0;
            break;
        }
        if (D_8007B1E8 & 8) {
            if (f30) p = hud_add_sprite(ot + 4, p, 0x10, 0x90, 0x20, 0x20, 0x50, 0x80, 0x129);
            if (f38) p = hud_add_sprite_flip(ot + 4, p, 0x110, 0x90, 0x20, 0x20, 0x50, 0x80, 0x129, tpage);
        }
    }
    dm = p;
    SetDrawMode(dm, 0, 1, tpage, D_80077128);
    dm++;
    AddPrim(ot, p);
    SetDrawMode(dm, 0, 1, tpage, D_80077128);
    AddPrim(ot + 4, dm);
    dm++;
    SP->prim = dm;
    if (D_801E90C0 == 0) {
        if (D_801D35A9 == 0x23) {
            hud_label(0x58, 0xD0, D_80010264, 0x64);
            hud_label(0x59, 0xD1, D_80010264, 0x11D);
        } else {
            hud_label(0x58, 0xD0, D_80010278, 0x64);
            hud_label(0x59, 0xD1, D_80010278, 0x11D);
        }
    }
}
