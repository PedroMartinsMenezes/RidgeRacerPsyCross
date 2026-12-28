/* 0x8002D964: Loading minigame: draws it (when D_8012CFB0): galaxian_update unless paused, the starfield TILEs, after frame 671 PRODUCED BY and the logo, the ship / explosion, enemies, shots, and PERFECT! when every enemy is down (D_801D35C8) */
/* From rr-decomp src/fn/func_8002D964.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 flag, x, y, v; u8 r, g, b, _b; } Star;
typedef struct { u16 st; s16 type, x, y; } Enemy;
typedef struct { s16 x; u16 y; s16 _4; } Bullet;
typedef struct {
    s32 frame, phase;
    Star stars[256];
    s16 hC08, hC0A, state, pC0E, shipX, shipY, shotX;
    u16 shotY;
    s16 baseX, baseY;
    Enemy e[14];
    Bullet b[8];
    s16 snd, hCBE;
} Game;
typedef struct { u32 tag; u8 r, g, b, code; s16 x, y, w, h; } TILE;
typedef struct { s32 u, v; } UV;
typedef struct { u8 u, v, w, h; } Spr;
extern Game *D_80173148;
extern u8 *D_8012CF68;
extern s32 D_8012CFB0;
extern u16 D_801D77D0;
typedef struct { GPTR(TILE) prim; } SPad;
#define D_1F800000 (GADDR(SPad *, 0x1F800000)->prim)   /* the primitive cursor */
extern s16 D_801D35C8;
extern u8 D_8001033C[], D_80010348[];
extern UV D_80074270[];
extern u8 D_800771C0[];
extern u8 D_800771B8[][2];
extern Spr D_80074240[][4];
extern s16 D_80077128[];
s32 GetTPage(s32, s32, s32, s32);
void galaxian_update(void);
TILE *hud_add_sprite_rgb(u8 *, TILE *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
TILE *hud_add_sprite(u8 *, TILE *, s32, s32, s32, s32, s32, s32, s32);
void text_draw_8x8(s32, s32, u8 *, s32, s32);
void SetTile(TILE *);
void AddPrim(void *, void *);
s32 rand(void);
void SetDrawMode(void *, s32, s32, s32, void *);
void galaxian_draw(void) {
    u8 *ot = D_8012CF68 + 0xB68;
    s32 tpage = (u16)GetTPage(0, 0, 0x340, 0);
    TILE *p, *q;
    Star *st;
    Game *g;
    s32 i, a, k, t, cnt, s;
    if (D_8012CFB0 == 0) return;
    if (D_801D77D0 == 0) galaxian_update();
    p = D_1F800000;
    if (D_80173148->frame >= 0x29F) {
        a = (D_80173148->frame - 0x2BC) * 2;
        if (a > 0xFF) a = 0xFF;
        if (a > 0) {
            p = hud_add_sprite_rgb(ot, p, 0x74, 0x70, 0x60, 0x10, 0x90, 0x10, 0x1B1, a, a, a);
        } else {
            a = 0;
        }
        D_80173148->hCBE = 0x80 - a * 120 / 100 / 2;
        if (D_80173148->hCBE < 0) D_80173148->hCBE = 0;
        D_1F800000 = p;
        t = (D_80173148->frame - 0x29E) * 2;
        if (t > 0) {
            if (t > 0xF0) t = 0xF0;
            text_draw_8x8(0x73, 0x60, D_8001033C, 0x64, t);
        }
        /* calcul mort garde dans le binaire : le if vide est supprime apres flow (jump2) */
        t = (D_80173148->frame - 0x2DA) * 2;
        if (t > 0) {
            if (t > 0xF0) t = 0xF0;
        }
        p = D_1F800000;
    }
    q = p;
    for (i = 0, st = D_80173148->stars; i < 256; i++, st++) {
        if (st->flag) {
            SetTile(q);
            p->r = st->r * D_80173148->hCBE / 256;
            p->g = st->g * D_80173148->hCBE / 256;
            p->b = st->b * D_80173148->hCBE / 256;
            p->x = st->x / 4;
            p->y = st->y / 4;
            p->w = 1;
            p->h = 1;
            AddPrim(D_8012CF68 + 0x70, p++);
            q++;
            if (D_801D77D0 == 0) {
                if ((u16)(st->y += st->v) > 0x3C0) st->flag = 0;
            }
        } else if ((rand() & 0x1234) == 0) {
            st->flag = 1;
            st->x = ((rand() & 0x1FF) - 0x60) * 4;
            st->y = -4;
            st->v = rand() & 0x1F;
            st->r = rand();
            st->g = rand();
            st->b = rand();
        }
    }
    a = 0x80 - (D_80173148->frame - 0x280) * 2;
    if (a > 0x80) a = 0x80;
    p = q;
    if (a > 0) p = hud_add_sprite_rgb(ot, p, D_80173148->hC08 / 4, D_80173148->hC0A / 4, 0xA0, 0x10, 0, 0, 0x1D9, a, a, a);
    if (D_80173148->state == 1) {
        p = hud_add_sprite_rgb(ot, p, D_80173148->shipX / 4 - 8, D_80173148->shipY / 4 - 8, 0x10, 0x10, 0x68, 0x10, 0xBF,
                          D_80173148->hCBE, D_80173148->hCBE, D_80173148->hCBE);
    } else if (D_80173148->state >= 2) {
        k = D_80173148->state / 16;
        p = hud_add_sprite(ot, p, D_80173148->shipX / 4 - 12, D_80173148->shipY / 4 - 8, 0x18, 0x10,
                          D_80074270[k].u, D_80074270[k].v, 0xBE);
    }
    if ((s16)D_80173148->shotY > 0) {
        p = hud_add_sprite_rgb(ot, p, D_80173148->shotX / 4 - 4, ((s16)D_80173148->shotY >> 2) - 6, 8, 8, 0xD0, 8, 0xBE,
                          D_80173148->hCBE, D_80173148->hCBE, D_80173148->hCBE);
    } else if (D_80173148->state == 1) {
        p = hud_add_sprite_rgb(ot, p, D_80173148->shipX / 4 - 3, (D_80173148->shipY - 0x20) / 4 - 8, 8, 8, 0xD0, 8, 0xBE,
                          D_80173148->hCBE, D_80173148->hCBE, D_80173148->hCBE);
    }
    i = 0;
    cnt = 0;
    for (; i < 14; i++) {
        g = D_80173148;
        s = (s16)g->e[i].st;
        if (s == 0) {
            cnt++;
            k = D_800771C0[(g->frame / 8) & 3] - 0x30;
            if (g->e[i].type == 0) {
                p = hud_add_sprite(ot, p, g->e[i].x / 4 - 8, g->e[i].y / 4 - 8, 0x10, 0x10, 0x48, 0x10, 0xBE);
            } else {
                p = hud_add_sprite(ot, p, g->e[i].x / 4 - 8, g->e[i].y / 4 - 4, 0x10, 8,
                                  D_800771B8[g->e[i].type][0] + k * 16, D_800771B8[g->e[i].type][1], 0xBE);
            }
        } else if (s > 0) {
            a = g->e[i].type;
            k = s >> 3;
            p = hud_add_sprite(ot, p, g->e[i].x / 4 - (D_80074240[k][a].w >> 1), g->e[i].y / 4 - (D_80074240[k][a].h >> 1),
                              D_80074240[k][a].w, D_80074240[k][a].h, D_80074240[k][a].u, D_80074240[k][a].v, 0xBE);
        }
    }
    D_801D35C8 = cnt == 0 && D_80173148->state != 0;
    for (i = 0; i < 8; i++) {
        if ((s16)D_80173148->b[i].y > 0) {
            p = hud_add_sprite_rgb(ot, p, D_80173148->b[i].x / 4 - 4, ((s16)D_80173148->b[i].y >> 2) - 6, 8, 8, 0xD8, 8, 0xBE,
                              D_80173148->hCBE, D_80173148->hCBE, D_80173148->hCBE);
        }
    }
    SetDrawMode(p, 0, 1, tpage, D_80077128);
    AddPrim(ot, p);
    D_1F800000 = (TILE *)((u8 *)p + 0xC);
    if (D_801D35C8 && !(D_80173148->frame & 2)) text_draw_8x8(0x80, 0x69, D_80010348, 0x7F, D_80173148->hCBE);
}
