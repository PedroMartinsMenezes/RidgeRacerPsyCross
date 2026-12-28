/* 0x8002D240: Loading minigame: one frame: sounds (0x29 at 4, the engine 0x39 from 180, fading after 720), the ship steered left / right (0x8000 / 0x2000) and its shot (X, sfx 0x26), the formation waving (rsin) and diving in, hits (sfx 0x25 / 0x2A), enemy shots that end the ship (sfx 0x27) */
/* From rr-decomp src/fn/func_8002D240.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef short s16;
typedef struct { s16 st, pad, x, y; } Enemy;
typedef struct {
    s32 frame, phase;
    u8 p0[0xC0A - 8];
    s16 hC0A, state, pC0E, shipX, shipY, shotX, shotY, baseX, baseY;
    Enemy e[14];
    union { s16 b[24]; struct { s16 x, y, v; } bl[8]; } u;
    u8 p1[0xCBC - 0xCBC];
    s16 snd, hCBE;
} Game;
extern Game *D_80173148;
typedef struct { u8 st, id; u16 btn; u16 p4; u16 trg; } Pad;
extern Pad D_801D35A8;
extern s32 D_8007B1D4[];
typedef struct { s16 dx, dy, p[2]; } Form;
extern Form D_800741D0[];
s32 rand(void);
s32 sfx_start(s32);
void sfx_set_volume(s32, s32, s32);
void sfx_set_pitch(s32, s32);
s32 rsin(s32);
void galaxian_update(void)
{
    s32 ew, eh, pw, ph, w2, h2, v, i, j, k, amp, w, h;
    Enemy *e;
    Form *f;

    do {
        ew = 0x20;
        eh = 0x10;
        pw = 0x10;
        ph = 0x10;
    } while (0);
    if (D_801D35A8.btn)
        rand();
    if (D_801D35A8.btn & 0x40)
        rand();
    D_8007B1D4[0] = ++D_80173148->frame / 60;
    if (D_80173148->frame == 4)
        sfx_start(0x29);
    if (D_80173148->frame == 180)
        sfx_set_volume(D_80173148->snd = sfx_start(0x39), 20, 20);
    if (D_80173148->frame > 720) {
        i = 20 - (D_80173148->frame - 720) / 2;
        if (i < 0)
            i = 0;
        sfx_set_volume(D_80173148->snd, i, i);
        sfx_set_pitch(D_80173148->snd, 0x1E00);
    }
    if (D_80173148->phase == 0 && D_80173148->frame == 600)
        D_80173148->phase = 1;
    if (D_80173148->hC0A > 832)
        D_80173148->hC0A -= 4;
    if (D_80173148->state == 1) {
        if (D_801D35A8.btn & 0x8000)
            D_80173148->shipX -= 4;
        if (D_801D35A8.btn & 0x2000)
            D_80173148->shipX += 4;
        if (D_80173148->shipX < 0x160)
            D_80173148->shipX = 0x160;
        if (D_80173148->shipX > 0x3A0)
            D_80173148->shipX = 0x3A0;
        if (D_80173148->shipY > 0x2E0)
            D_80173148->shipY -= 4;
        if ((D_801D35A8.trg & 0x40) && D_80173148->shotX < 0) {
            D_80173148->shotX = D_80173148->shipX + 4;
            D_80173148->shotY = D_80173148->shipY - 0x20;
            sfx_start(0x26);
        }
    } else if (D_80173148->state >= 2) {
        if (++D_80173148->state >= 48)
            D_80173148->state = 0;
    }
    if (D_80173148->shotX > 0) {
        D_80173148->shotY -= 16;
        if (D_80173148->shotY < -32)
            D_80173148->shotX = -1;
    }
    if (D_80173148->phase == 0) {
        if (D_80173148->baseY < 0xE0)
            D_80173148->baseY += 4;
    } else if (D_80173148->phase == 1) {
        if (D_80173148->baseY > -0x3C0)
            D_80173148->baseY -= 4;
    }
    i = 0;
    w = ew;
    h = eh;
    amp = (rsin(D_80173148->frame * 16) * 4 + 0x10000) * 2;
    for (f = D_800741D0, e = D_80173148->e; i < 14; f++, i++, e++) {
/*VE*/        if (e->st == 0) {
            Game *g = D_80173148;
            e->x = g->baseX + f->dx * amp / 4096;
            e->y = g->baseY + f->dy * amp / 4096;
            if (g->shotY > 0 && g->shotX > e->x - w && g->shotX < e->x + w && g->shotY > e->y - h && g->shotY < e->y + h) {
                e->st = 1;
                g->shotY = -1;
                sfx_start(i < 2 ? 0x2A : 0x25);
            }
            if (D_80173148->shotX != -2 && !(rand() & 0x17C2)) {
                for (j = 0; j < 24; j += 3) {
                    if (D_80173148->u.b[j + 1] < 0) {
                        D_80173148->u.b[j] = e->x;
                        D_80173148->u.b[j + 1] = e->y;
                        D_80173148->u.b[j + 2] = amp / 8 / 4096;
                        break;
                    }
                }
            }
        } else if (e->st > 0) {
            if (++e->st >= 24)
                e->st = -1;
        }
    }
    v = -1;
    w2 = pw;
    h2 = ph;
    for (k = 0; k < 8; k++) {
        if (D_80173148->u.bl[k].y > 0) {
            D_80173148->u.bl[k].y += D_80173148->u.bl[k].v;
            if (D_80173148->u.bl[k].y > 800)
                D_80173148->u.bl[k].y = v;
            if (D_80173148->state == 1 && D_80173148->hCBE > 128 &&
                D_80173148->u.bl[k].x > D_80173148->shipX - w2 && D_80173148->u.bl[k].x < D_80173148->shipX + w2 &&
                D_80173148->u.bl[k].y > D_80173148->shipY - h2 && D_80173148->u.bl[k].y < D_80173148->shipY + h2) {
                D_80173148->state = 2;
                D_80173148->u.bl[k].y = v;
                sfx_start(0x27);
            }
        }
    }
}
