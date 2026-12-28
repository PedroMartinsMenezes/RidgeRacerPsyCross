/* 0x8001D6C8: Menu: the music panel: the track number and its title (text_draw_big of 0x8007307C[track]) in a frame */
/* From rr-decomp src/fn/func_8001D6C8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef struct { s32 tag; s32 code[2]; } DR_MODE;
extern s16 D_801D34E0;
extern s32 D_8007307C[];
extern s32 D_80077128[];
void *hud_add_sprite(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void *hud_add_sprite_flip(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32);
void *text_draw_big(void *, void *, s32, s32, s32);
u16 GetTPage(s32, s32, s32, s32);
void SetDrawMode(DR_MODE *, s32, s32, s32, void *);
void AddPrim(void *, void *);
void *setup_music_draw(void *ot, DR_MODE *p, s32 col, s32 x, s32 y)
{
    s32 i, dx;
    p = hud_add_sprite(ot, p, x + 16, y + 8, 0x18, 8, 0xE8, 0xF8, 0x127);
    p = hud_add_sprite(ot, p, x + 0x30, y + 8, 0x18, 8, 0xE8, 0xF0, 0x127);
    p = hud_add_sprite(ot, p, x + 0x18, y + 0x10, 0x10, 0x18, D_801D34E0 * 16 + 0x40, 0x28, 0x126);
    SetDrawMode(p, 0, 1, GetTPage(0, 0, 0x280, 0x100), D_80077128);
    AddPrim(ot, p);
    p = text_draw_big(ot, p + 1, x + 0x30, y + 0x18, D_8007307C[D_801D34E0]);
    do {
        p = hud_add_sprite(ot, p, x, y, 0x10, 0x38, 0xE8, 0xB8, 0x127);
        p = hud_add_sprite_flip(ot, p, x + 0xB0, y, 0x10, 0x38, 0xE8, 0xB8, 0x127, col);
    } while (0);
    for (i = 0, dx = 16; i < 20;) {
        p = hud_add_sprite(ot, p, x + dx, y, 8, 0x38, 0xF8, 0xB8, 0x127);
        do { i++; dx += 8; } while (0);
    }
    return p;
}
