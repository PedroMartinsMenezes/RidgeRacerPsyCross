/* 0x8002A8C8: HUD: (cursor) the race's pause menu (called @80014E6C in game_race_loop): a blinking 5-letter title at y 92 (CLUT 0x1B5 / 0x1B6 every 4 frames of D_8007B1E0), three option labels at (142, 108), (140, 118), (148, 128), the cursor (48x16) at y 101 + cursor * 10, over two dark 80x64 tiles at (120, 80) */
/* From rr-decomp src/fn/func_8002A8C8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u32 tag; u32 code[2]; } DR_MODE;
extern u32 *D_8012CF68;
extern void *D_1F800000;
extern u8 D_800771A8[];
extern u16 D_8007B1E0;
extern s32 D_80077128[];
void *hud_add_sprite(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void *hud_add_tile(void *, void *, s32, s32, s32, s32, s32, s32, s32);
u16 GetTPage(s32, s32, s32, s32);
void SetDrawMode(DR_MODE *, s32, s32, s32, void *);
void AddPrim(void *, void *);
void hud_draw_pause_menu(s32 sel)
{
    s32 x = 0xA0;
    s32 y = 0x70;
    s32 i, c, dx, k;
    u32 *ot;
    DR_MODE *p;
    p = D_1F800000;
    ot = D_8012CF68 + 0x2DB;
    for (i = 0; i < 5; i++) {
        c = D_800771A8[i] - 'A';
        p = hud_add_sprite(ot, p, x + (dx = i * 8 - 20), y - 20, 8, 8, (c % 20) * 8, (c / 20) * 8 + 0x30, (D_8007B1E0 & 4) ? 0x1B5 : 0x1B6);
    }
    p = hud_add_sprite(ot, p, x - 18, y - 4, 0x28, 8, 0x48, 0x40, 0x1B5);
    p = hud_add_sprite(ot, p, x - 20, y + 6, 0x28, 8, 0xA0, 0x30, 0x1B5);
    p = hud_add_sprite(ot, p, x - 12, y + 16, 0x18, 8, 0x70, 0x40, 0x1B5);
    p = hud_add_sprite(ot, p, x - 25, y + (k = sel * 10 - 11), 0x30, 0x10, 0xC0, 0xB0, 0x1B5);
    p = hud_add_tile(ot, p, x - 40, y - 32, 0x50, 0x40, 0, 0, 0);
    p = hud_add_tile(ot, p, x - 40, y - 32, 0x50, 0x40, 0, 0, 0);
    SetDrawMode(p, 0, 1, GetTPage(0, 0, 0x140, 0), D_80077128);
    AddPrim(ot, p);
    D_1F800000 = p + 1;
}
