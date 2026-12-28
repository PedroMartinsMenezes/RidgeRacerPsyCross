/* 0x8002362C: Rivals: the track headings at the car and around it (+0xC8..+0xD4) */
/* From rr-decomp src/fn/func_8002362C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef unsigned int u32;
typedef struct { s32 x, z; s16 y, ang; s16 pad[3]; } Seg;
typedef struct { s32 pad[2]; s32 pos; u8 p1[0x6C]; s32 x78; u8 p2[0x14]; s16 h90, h92, h94; u8 p3[0x16]; s16 hAC; u8 p4[0x18]; s32 C8, CC, D0, D4; } Car;
extern s16 D_801D77B8, D_8007C210;
extern s32 D_801E90E0;
extern Seg *D_801733D8;
s32 angle_lerp(s32, s32, s32);
#define SEC(x) ((((D_801E90E0 << 16) + (x)) % (D_801E90E0 << 8)) & ~0xFF)
void rival_track_lookahead(Car *c)
{
    s32 k = c->pos >> 8;
    s32 f = c->pos & 0xFF;
    s32 a, b, d, r, u, v;
    Seg *p0, *p1, *p2, *p3, *s;
    if (D_801D77B8 == 0) {
        s32 L, n, m, i0, i1, i2, i3;
        L = D_801E90E0; m = L * 256;
        i0 = (k + m) % L;
        i1 = (n = k + (n = m + 1)) % L;
        i2 = (n = k + (n = m - 1)) % L;
        i3 = (m = k + (m = m - 2)) % L;
        p0 = &D_801733D8[i0];
        p1 = &D_801733D8[i1];
        p2 = &D_801733D8[i2];
        p3 = &D_801733D8[i3];
        c->C8 = a = p0->ang;
        c->CC = b = p2->ang;
        c->D0 = d = p3->ang;
        c->D4 = p1->ang;
    } else {
        s32 L, n, m, i0, i1, i2, i3;
        L = D_801E90E0; m = L * 256;
        i0 = (k + m) % L;
        i1 = (n = k + (n = m - 1)) % L;
        i2 = (n = k + (n = m + 1)) % L;
        i3 = (m = k + (m = m + 2)) % L;
        p0 = &D_801733D8[i0];
        p1 = &D_801733D8[i1];
        p2 = &D_801733D8[i2];
        p3 = &D_801733D8[i3];
        c->C8 = a = p0->ang + 0x800;
        c->CC = b = p2->ang + 0x800;
        c->D0 = d = p3->ang + 0x800;
        c->D4 = p1->ang + 0x800;
    }
    if (a == b)
        c->h94 = 0;
    else if (b < a)
        c->h94 = -1;
    else if (a < b)
        c->h94 = 1;
    c->hAC = 0;
    if (D_801D77B8 == 1) {
        if (D_8007C210 < 3) {
            if ((u32)(SEC(c->pos) - 0x6701) < 0x8FF) {
                c->hAC = 1;
                c->h94 = 0;
            }
        } else if ((u32)(SEC(c->pos) - 0xD501) < 0x8FF) {
            c->hAC = 1;
            c->h94 = 0;
        }
    }
    if (D_801D77B8 == 0) {
        if (c->h90 == 1) { u = d; v = b; }
        else { u = b; v = a; }
    } else {
        if (c->h90 == 1) { u = b; v = d; }
        else { u = a; v = b; }
    }
    c->x78 = 0x800 - angle_lerp(u, v, f);
}
