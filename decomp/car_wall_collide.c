/* 0x8001BD9C: Car: the 4 body corners (offsets at 0x8007306C) located on the track (track_find_segment, track_segment_project); wall flags, corner positions at 0x801733E0, scrape sound */
/* From rr-decomp src/fn/func_8001BD9C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s16 x, y; } P2;
typedef struct { s32 a[5]; } Seg;
typedef struct { s32 x, h, z, pad; } Corner;
extern s32    D_801E90E0;   /* number of sections */
extern Seg   *D_801733D8;   /* the course's sections */
extern P2     D_8007306C[]; /* the car's 4 corners */
extern Corner D_801733E0[];
extern s32    D_8007C2F8;   /* player speed */
s32  track_find_segment(VECTOR *v, s32 pos);
s32  track_segment_project(s32 x, s32 z, s32 k, Seg *seg, s32 *t, s32 *l);
s32  track_heading_at(s32 pos);
s32  angle_absdiff(s32 a, s32 b);
void sfx_start(s32 n);

/* the car's 4 corners against the track edges: 1 when one hit a wall (with its sound) */
s32 car_wall_collide(s32 x, s32 z, s32 ang, s32 pos)
{
    VECTOR v;
    s32 t;
    s32 l;
    s32 k, i, r, res, hit, s, c, h;
    Seg *seg;
    k = pos / 256;
    seg = &D_801733D8[(k + D_801E90E0 * 256) % D_801E90E0];
    res = 0;
    s = rsin(-ang);
    c = rcos(-ang);
    for (i = 0; i < 4; i++) {
        v.vx = x + (c * D_8007306C[i].x + s * D_8007306C[i].y) / 4096 / 2;
        v.vz = z + (-s * D_8007306C[i].x + c * D_8007306C[i].y) / 4096 / 2;
        t = track_find_segment(&v, pos);
        r = track_segment_project(v.vx, v.vz, k, seg, &t, &l);
        res |= r;
        if (r & 1) {
            hit = i;
        }
        D_801733E0[i].x = v.vx;
        D_801733E0[i].h = ((res & 2) && l < -125) ? l + 125 : 0;
        D_801733E0[i].z = v.vz;
    }
    if (res & 1) {
        r = angle_absdiff(track_heading_at(pos), ang);
        if (r > 0x200 && r < 0x600) {
            sfx_start(D_8007C2F8 > 800 ? 0x11 : 0x12);      /* head-on */
        } else if (hit & 1) {
            sfx_start(D_8007C2F8 > 800 ? 0x13 : 0x14);
        } else {
            sfx_start(D_8007C2F8 > 800 ? 0x15 : 0x16);
        }
    }
    return res & 1;
}
