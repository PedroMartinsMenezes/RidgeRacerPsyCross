/* 0x80017B58: Track: (x, z, index, segment) fraction 0..255 along it and lateral offset; 1 past a wall (half-widths +0xE / +0x10), 2 / 3 inside the side-road ranges (D_80173368.., D_80173378..) */
/* From rr-decomp src/fn/func_80017B58.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s32 x, z; s16 y, ang; s16 pad, wl, wr; } Seg;
extern s32 D_801733A0, D_801E90E0, D_80173368, D_801E9248, D_80173378, D_801E9F40;
s32 rsin(s32);
s32 rcos(s32);
#define ABS(x) ((x) < 0 ? -(x) : (x))
s32 track_segment_project(s32 x, s32 z, s32 idx, Seg *seg, s32 *outT, s32 *outL)
{
    VECTOR d;
    s32 s, c, t, l, w, pos;
    s = rsin(seg->ang - 0xC00);
    c = rcos(seg->ang - 0xC00);
    d.vx = x - (D_801733A0 - seg->x / 16384);
    d.vz = z - seg->z / 16384;
    t = (c * d.vx + s * d.vz) / 16 / 0x210;
    l = (-d.vx * s + c * d.vz) / 4096 / 2;
    if (t < 0)
        t = 0;
    else if (t > 255)
        t = 255;
    *outT = t;
    *outL = l;
    if (l > 0) {
        w = seg->wr / 32;
    } else {
        w = seg->wl / 32;
        pos = ((idx << 8) + t + (D_801E90E0 << 16)) % (D_801E90E0 << 8);
        if ((pos < D_80173368 && D_801E9248 < pos) || (pos < D_80173378 && D_801E9F40 < pos))
            return ABS(l) > w + 64 ? 3 : 2;
    }
    return ABS(l) > w;
}
