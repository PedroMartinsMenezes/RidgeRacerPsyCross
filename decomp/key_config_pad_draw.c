/* 0x8002F1A4: Menu: the digital pad's button labels and, when the model faces front, their leader lines (3 hud_add_line each) to the buttons (0x800743B8 -> 0x800743CC) */
/* From rr-decomp src/fn/func_8002F1A4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
typedef struct { s16 x, y; } P2;
extern s16 D_8012D908;
extern s32 D_801E91E0;
extern P2 D_800743B8[5];
extern P2 D_800743CC[2][5];
void *hud_add_sprite(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void *hud_add_line(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32);
void *key_config_pad_draw(void *ot, void *p)
{
    s32 i;
    s32 b = (D_8012D908 < 2) * 16;
    P2 *a, *c;
    p = hud_add_sprite(ot, p, 0x58, 0xC0, 0x38, 0x10, 0, b, 0xE4);
    p = hud_add_sprite(ot, p, 0xA8, 0xC0, 0x38, 0x10, 0, 16 - b, 0xE3);
    p = hud_add_sprite(ot, p, 0x10, 0x30, 0x48, 0x10, 0xB8, 0x10, 0xE6);
    p = hud_add_sprite(ot, p, 0x7C, 0x40, 0x48, 0x10, 0xB8, 0, 0xE5);
    p = hud_add_sprite(ot, p, 0xE8, 0x30, 0x48, 0x10, 0xB8, 0x20, 0xE7);
    if (D_801E91E0 > -16 && D_801E91E0 < 16) {
        for (i = 0; i < 5; i++) {
            a = &D_800743B8[i];
            c = &D_800743CC[D_8012D908 & 1][i];
            p = hud_add_line(ot, p, 0, a->x, a->y, c->x, c->y, 0, 0, 0);
            p = hud_add_line(ot, p, 1, a->x - 1, a->y, c->x - 1, c->y, 0, 0, 0);
            p = hud_add_line(ot, p, 1, a->x + 1, a->y, c->x + 1, c->y, 0, 0, 0);
        }
    }
    return p;
}
