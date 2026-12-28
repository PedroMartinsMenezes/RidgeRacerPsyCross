/* 0x800304E0: Menu: the second NeGcon setting screen's 2D (screen 0x27): blinking arrows, title, 2 sprites (0x80074684), the value's marker and name by D_801733D0 */
/* From rr-decomp src/fn/func_800304E0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u32 tag; u32 code[2]; } DR_MODE;
typedef struct { u8 b[4][2]; } UV;
typedef struct { s16 x, y, w, h, u, v, clut; } Ent;
extern UV D_800771EC;
extern u32 *D_8012CF68;
extern DR_MODE *D_1F800000;
extern u16 D_8007B1E8;
extern s16 D_801733D0;
extern Ent D_80074684[];
extern u8 D_80074574[][2];
extern s16 D_80074584[];
extern s32 D_80077128[];
void *hud_add_sprite(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void *hud_add_sprite_flip(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32);
void *hud_add_tile(void *, void *, s32, s32, s32, s32, s32, s32, s32);
u16 GetTPage(s32, s32, s32, s32);
void SetDrawMode(DR_MODE *, s32, s32, s32, void *);
void AddPrim(void *, void *);
void negcon_option_draw(void)
{
    UV uv = D_800771EC;
    u32 *ot = D_8012CF68 + 0x2DA;
    DR_MODE *p = D_1F800000;
    DR_MODE *dm;
    s32 tp, i, x, y;
    Ent *e;
    tp = GetTPage(0, 0, 0x280, 0x100);
    if (D_8007B1E8 & 8) {
        if (D_801733D0)
            p = hud_add_sprite(ot, p, 0x10, 0x48, 0x20, 0x20, 0x50, 0x80, 0x11F);
        if (D_801733D0 != 3)
            p = hud_add_sprite_flip(ot, p, 0x110, 0x48, 0x20, 0x20, 0x50, 0x80, 0x11F, tp);
    }
    dm = p;
    SetDrawMode(dm, 0, 1, tp, D_80077128);
    dm++;
    AddPrim(ot, p);
    p = hud_add_sprite(ot, dm, 0x74, 0x20, 0x58, 0x20, 0, 0x40, 0x1D2);
    x = 0x58;
    y = 0xC0;
    for (e = D_80074684, i = 0; i < 2; i++, e++)
        p = hud_add_sprite(ot, p, x + e->x, y + e->y, e->w, e->h, e->u, e->v, e->clut);
    p = hud_add_sprite(ot, p, x + 0x70, y, D_801733D0 == 3 ? 0x28 : 0x20, 0x10, uv.b[D_801733D0][0], uv.b[D_801733D0][1], 0x1D5);
    p = hud_add_tile(ot, p, 0x48, 0xB8, 0xB0, 0x20, 0, 0, 0);
    dm = p;
    SetDrawMode(dm, 0, 1, GetTPage(0, 0, 0x380, 0x100), D_80077128);
    dm++;
    AddPrim(ot, p);
    dm = hud_add_sprite(ot, dm, 0x80, 0x48, 0x40, 0x18, D_80074574[D_801733D0][0], D_80074574[D_801733D0][1], D_80074584[D_801733D0]);
    p = dm;
    SetDrawMode(dm, 0, 1, GetTPage(0, 0, 0x300, 0x100), D_80077128);
    dm++;
    AddPrim(ot, p);
    D_1F800000 = dm;
}
