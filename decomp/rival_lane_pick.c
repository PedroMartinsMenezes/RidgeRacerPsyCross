/* 0x80021FBC: Rivals: picks a lateral lane on the track width (point +0xE / +0x10) by mode, with the limits of track_lane_limits */
/* From rr-decomp src/fn/func_80021FBC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef short s16;
typedef struct { u8 p0[0xE]; s16 hE, h10, h12; } Seg;
typedef struct {
    u8 p0[0x3E]; u16 h3E;
    u8 p1[0x4E - 0x40]; s16 h4E;
    u8 p2[0x58 - 0x50]; s32 w58;
} Sub;
typedef struct {
    u8 p0[8]; s32 w8, wC;
    u8 p1[0x58 - 0x10];
    Sub s;
} CarH;
typedef struct {
    u8 p0[8]; s32 w8, wC;
    u8 p1[0x90 - 0x10]; s16 h90, p92, h94, h96, p98, h9A;
    u8 p2[0xA2 - 0x9C]; s16 hA2;
    u8 p3[0xB0 - 0xA4]; s32 wB0;
    u8 p4[0x114 - 0xB4];
} Car;
extern Car D_801E9250[];
extern s32 D_8007C264, D_8007C510, D_8012CD80, D_801D7608, D_801E90E0;
extern s16 D_801D77B8, D_8007C210;
extern Seg *D_801733D8;
void track_lane_limits(Sub *, s32, s32);
s32 abs_diff(s32, s32, s32);

void rival_lane_pick(Car *car, s16 idx, s16 mode)
{
    Sub *s;
    Seg *g;
    s32 pos, ph, w, c, a, x, y, b, t, p, lo, hi, k;
    s32 kk;
    s32 buf[2];

    pos = car->w8;
    k = ((pos >> 8) + (D_801E90E0 << 8)) % D_801E90E0;
    ph = D_801D7608 % 3;
    s = &((CarH *)car)->s;
    g = &D_801733D8[k];
    a = g->hE;
    c = g->h12;
    w = a + g->h10;
    track_lane_limits(s, pos, a);
    if (mode == 0) {
        if (w > 0x2000) {
            k = (idx + ph) % 3;
            if (k == 2)
                t = -60;
            else {
                t = c;
                if (k == 1)
                    t = 60;
            }
            if (idx == 11)
                t = -60;
        } else if (car->h96 >= 0) {
            y = D_801E9250[car->h96].wC;
            if (y > 0)
                t = y - 10;
            else
                t = y + 10;
        } else if (car->h94 == 0) {
            t = c;
            if (car->h90 == 1) {
                if ((s16)(idx % 2) == car->h90)
                    t = D_8007C510 / 3 + idx;
                else
                    t = D_8012CD80 / 3 - idx;
            }
        } else {
            if (car->h94 == -1)
                pos = D_8007C510;
            else
                pos = D_8012CD80;
            if (D_801D77B8 == 1) {
                if (D_8007C210 == D_801D77B8)
                    t = pos / 3;
                else
                    t = pos / 4;
            } else if (D_8007C210 == 4)
                t = pos / 4;
            else
                t = pos / 2;
        }
        if (s->h4E == 0)
            s->w58 = t;
    } else if (mode == 1) {
        if (D_801D77B8 == 0) {
            lo = D_8007C510;
            hi = D_8012CD80;
        } else {
            lo = D_8012CD80;
            hi = D_8007C510;
        }
        kk = s->h3E;
        if ((s16)s->h3E == 12)
            t = D_8007C264;
        else
            t = D_801E9250[(s16)s->h3E].wC;
        if (t > 0) {
            p = car->wC;
            if (p < t) {
                b = t - 60;
                x = (t + lo) / 2;
                if ((s16)kk != 12 && b < p)
                    car->wB0 = b;
                else
                    car->wB0 = x;
            } else if (abs_diff(t, hi, p) > 60)
                car->wB0 = (t + hi) / 2;
            else {
                car->wB0 = (t + lo) / 2;
                car->hA2 = 3;
            }
        } else {
            p = car->wC;
            if (t < p) {
                b = t + 60;
                x = (t + hi) / 2;
                if ((s16)kk != 12 && p < b)
                    car->wB0 = b;
                else
                    car->wB0 = x;
            } else if (abs_diff(t, lo, p) > 60)
                car->wB0 = (t + lo) / 2;
            else {
                car->wB0 = (t + hi) / 2;
                car->hA2 = 3;
            }
        }
        pos = D_801D77B8 == 0 ? 10 : -10;
        if (D_8012CD80 - pos < car->wB0 || car->wB0 < pos + D_8007C510) {
            car->hA2 = 4;
            car->wB0 = 0;
            car->h9A = -1;
        }
    }
}
