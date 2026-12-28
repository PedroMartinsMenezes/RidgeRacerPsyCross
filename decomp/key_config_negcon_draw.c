/* 0x8002F400: Menu: the NeGcon's button labels placed by type (0x80074534 / 0x80074538) and their leader lines (0x800743F4 -> 0x80074494) */
/* From rr-decomp src/fn/func_8002F400.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
typedef struct { s16 x, y; } P2;
typedef struct { s16 a, b, c, d; } Q;
extern s16 D_8012D8D0;
extern s32 D_801E91E0;
extern Q D_80074534[];
extern P2 D_800743F4[][5];
extern P2 D_80074494[][5];
void *hud_add_sprite(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void *hud_add_line(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32);
void *key_config_negcon_draw(void *ot, void *p)
{
    s32 i, x, y;
    P2 *a, *c;
    p = hud_add_sprite(ot, p, D_80074534[D_8012D8D0].a, D_80074534[D_8012D8D0].b, 0x38, 0x10, 0, 0, 0xE4);
    p = hud_add_sprite(ot, p, D_80074534[D_8012D8D0].c, D_80074534[D_8012D8D0].d, 0x38, 0x10, 0, 0x10, 0xE3);
    switch (D_8012D8D0) {
    case 4:
        x = 0x7C; y = 0xC0;
        break;
    case 5:
        x = 0xD0; y = 0xC0;
        break;
    case 6:
    case 7:
        x = 0x50; y = 0xC0;
        break;
    default:
        x = 0x7C; y = 0x40;
        break;
    }
    p = hud_add_sprite(ot, p, x, y, 0x48, 0x10, 0xB8, 0, 0xE5);
    p = hud_add_sprite(ot, p, 0x10, 0x30, 0x48, 0x10, 0xB8, 0x10, 0xE6);
    if ((1 << D_8012D8D0) & 0x4A) {
        x = 0xE8; y = 0x30;
    } else {
        x = 0x10; y = 0xA8;
    }
    p = hud_add_sprite(ot, p, x, y, 0x48, 0x10, 0xB8, 0x20, 0xE7);
    if (D_801E91E0 > -16 && D_801E91E0 < 16) {
        for (i = 0; i < 5; i++) {
            a = &D_800743F4[D_8012D8D0][i];
            c = &D_80074494[D_8012D8D0][i];
            p = hud_add_line(ot, p, 0, a->x, a->y, c->x, c->y, 0, 0, 0);
            p = hud_add_line(ot, p, 1, a->x - 1, a->y, c->x - 1, c->y, 0, 0, 0);
            p = hud_add_line(ot, p, 1, a->x + 1, a->y, c->x + 1, c->y, 0, 0, 0);
        }
    }
    return p;
}
