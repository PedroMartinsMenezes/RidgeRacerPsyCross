/* 0x800181C8: Track: (track position, lateral offset) world position and rotation (heading, pitch) at it */
/* From rr-decomp src/fn/func_800181C8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
typedef struct { s32 x, z; s16 y, ang, pitch; s16 pad; s32 pad2; } Seg;
extern s32 D_801E90E0;
extern Seg *D_801733D8;
extern s32 D_801733A0;
s32 angle_lerp(s32, s32, s32);
s32 rsin(s32);
s32 rcos(s32);
void track_pose_at(s32 pos, s32 lat, s32 *out, s32 *rot)
{
    s32 n = D_801E90E0;
    s32 k = pos >> 8;
    Seg *a, *b;
    s32 f, g, i0, i1, m;
    m = n * 256;
    i0 = (k + m) % n;
    m++;
    i1 = (k + m) % n;
    f = pos & 0xFF;
    g = 0x100 - f;
    a = &D_801733D8[i0];
    b = &D_801733D8[i1];
    out[0] = D_801733A0 - (g * (a->x / 16384) + f * (b->x / 16384)) / 256;
    out[1] = -(g * a->y + f * b->y) / 256 / 2;
    out[2] = (g * (a->z / 16384) + f * (b->z / 16384)) / 256;
    rot[1] = 0x800 - angle_lerp(a->ang, b->ang, f);
    rot[0] = angle_lerp(a->pitch * 8, b->pitch * 8, f);
    rot[2] = 0;
    out[0] += rcos(rot[1]) * lat / 2048;
    out[2] -= rsin(rot[1]) * lat / 2048;
}
