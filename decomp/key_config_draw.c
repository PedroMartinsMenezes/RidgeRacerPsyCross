/* 0x8002F71C: Menu: draws the button configuration screen: the type's name (0x80074574 / 0x80074584), the blinking left / right arrows, the labels of key_config_pad_draw or key_config_negcon_draw */
/* From rr-decomp src/fn/func_8002F71C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u32 tag; u32 code[2]; } DR_MODE;
extern u32 *D_8012CF68;
extern DR_MODE *D_1F800000;
extern u16 D_8007B1E8;
extern u8 D_801D35A9;
extern s16 D_8012D8D0, D_8012D908;
extern u8 D_80074574[][2];
extern s16 D_80074584[];
extern s32 D_80077128[];
extern char D_80010354[];
void *hud_add_sprite(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void *hud_add_sprite_flip(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32);
u16 GetTPage(s32, s32, s32, s32);
void SetDrawMode(DR_MODE *, s32, s32, s32, void *);
void AddPrim(void *, void *);
DR_MODE *key_config_pad_draw(void *, DR_MODE *);
DR_MODE *key_config_negcon_draw(void *, DR_MODE *);
void hud_label(s32, s32, char *, s32);
void key_config_draw(void)
{
    s32 l = 0;
    s32 r = 0;
    u32 *ot = D_8012CF68 + 0x2DA;
    DR_MODE *p = D_1F800000;
    DR_MODE *dm;
    s32 tp, c;
    if (D_8007B1E8 & 8) {
        if (D_801D35A9 == 0x23) {
            l = D_8012D8D0 != 0;
            r = D_8012D8D0 != 7;
        } else {
            l = D_8012D908 != 0;
            r = D_8012D908 != 3;
        }
    }
    tp = GetTPage(0, 0, 0x280, 0x100);
    if (l) {
        p = hud_add_sprite(ot, p, 0x10, 0x78, 0x20, 0x20, 0x50, 0x80, 0x11F);
        dm = p;
        SetDrawMode(dm, 0, 1, tp, D_80077128);
        dm++;
        AddPrim(ot, p);
        p = dm;
    }
    if (r)
        p = hud_add_sprite_flip(ot, p, 0x110, 0x78, 0x20, 0x20, 0x50, 0x80, 0x11F, tp);
    if (D_801D35A9 == 0x23) {
        p = hud_add_sprite(ot, p, 0x80, 0x18, 0x40, 0x18, D_80074574[D_8012D8D0][0], D_80074574[D_8012D8D0][1], D_80074584[D_8012D8D0]);
        if (D_8012D8D0 >= 4)
            tp = GetTPage(0, 0, 0x380, 0x100);
        else
            tp = GetTPage(0, 0, 0x300, 0x100);
    } else {
        p = hud_add_sprite(ot, p, 0x80, 0x18, 0x40, 0x18, D_80074574[D_8012D908][0], D_80074574[D_8012D908][1], D_80074584[D_8012D908]);
        tp = GetTPage(0, 0, 0x300, 0x100);
    }
    dm = p;
    SetDrawMode(dm, 0, 1, tp, D_80077128);
    AddPrim(ot, dm);
    dm++;
    c = D_801D35A9 != 0x23;
    if (c)
        p = key_config_pad_draw(ot, dm);
    else
        p = key_config_negcon_draw(ot, dm);
    dm = p;
    SetDrawMode(dm, 0, 1, GetTPage(0, 0, 0x300, 0x100), D_80077128);
    AddPrim(ot, dm);
    dm++;
    D_1F800000 = dm;
    if (D_801D35A9 == 0x23) {
        hud_label(0x40, 0xDC, D_80010354, 100);
        hud_label(0x41, 0xDD, D_80010354, 0x11D);
    }
}
