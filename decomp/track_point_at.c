/* 0x800273B4: Track: world position at a track position (points' +0 x / 16384, +8 height, +4 z / 16384, interpolated) */
/* From rr-decomp src/fn/func_800273B4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
typedef struct { s32 x, z; s16 y; s16 pad; s32 pad2[2]; } Seg;
extern s32 D_801E90E0;
extern Seg *D_801733D8;
extern s32 D_801733A0;
void track_point_at(s32 pos, s32 *out)
{
    s32 n = D_801E90E0;
    s32 k = pos >> 8;
    Seg *a, *b;
    s32 f, g, i0, i1, m;
    m = n * 256;
    f = pos & 0xFF;
    g = 0x100 - f;
    i0 = (k + m) % n;
    m++;
    i1 = (k + m) % n;
    a = &D_801733D8[i0];
    b = &D_801733D8[i1];
    out[0] = D_801733A0 - (g * (a->x / 16384) + f * (b->x / 16384)) / 256;
    out[1] = -(g * a->y + f * b->y) / 256 / 2;
    out[2] = (g * (a->z / 16384) + f * (b->z / 16384)) / 256;
}
