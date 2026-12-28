/* 0x8001D3B8: HUD: a string in the big font (A-Z, 0-9, -, space), one hud_add_sprite per letter, then the draw mode (also the music title in the race HUD) */
/* From rr-decomp src/fn/func_8001D3B8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { u32 tag; u32 code[2]; } DR_MODE;
extern u8 D_80077128[];
u16 GetTPage(s32, s32, s32, s32); DR_MODE *hud_add_sprite(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void SetDrawMode(DR_MODE *, s32, s32, s32, void *); void AddPrim(void *, void *);
DR_MODE *text_draw_big(void *ot, DR_MODE *p, s32 x, s32 y, u8 *s) {
    s32 c, u, v, k;
    for (; (c = *s++); x += 8) {
        /* do-while(0) : poids de boucle sur c (priorite global-alloc : c en v1, k en a0) */
        do { do { if (c == ' ') goto next; } while (0); } while (0);
        if (c >= 'A' && c <= 'Z') {
            k = c - 'A';
            u = (k % 20) * 8;
            v = k / 20 * 8 + 0x30;
        } else if (c >= '0' && c <= '9') {
            k = c - '0';
            c = 0; /* store mort : invalide l'equivalence CSE k = c - 48 (sinon k + 6 -> c - 42) */
            u = (k + 6) * 8;
            v = 0x38;
        } else if (c == '-') {
            u = 0x80;
            v = 0x38;
        }
        p = hud_add_sprite(ot, p, x, y, 8, 8, u, v, 0x61);
    next: ;
    }
    SetDrawMode(p, 0, 1, GetTPage(0, 0, 0x140, 0), D_80077128);
    AddPrim(ot, p);
    return p + 1;
}
