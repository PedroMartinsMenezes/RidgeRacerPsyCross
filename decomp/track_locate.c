/* 0x80017DF4: Track: (pos, rot, guess, out position, out lateral) walks to the segment holding pos (line_side tests), track_segment_project, sets the height and the pitch from the track; returns the wall flag */
/* From rr-decomp src/fn/func_80017DF4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s32 x, z; s16 y, heading, pitch, pad; s32 _10; } Seg;
extern s32  D_801E90E0;     /* number of sections */
extern Seg *D_801733D8;     /* the course's sections */
void track_point_edge(VECTOR *p, Seg *s, VECTOR *left, VECTOR *right);
s32  line_side(VECTOR *a, VECTOR *b, s32 x, s32 z);
s32  track_segment_project(s32 x, s32 z, s32 k, Seg *s, s32 *t, s32 *l);
s32  angle_lerp(s32 a, s32 b, s32 t);

/* the point p on the track: its section (as track_find_segment), position *out, height,
 * pitch rot[0] along the heading rot[1]; 1 when off the road */
s32 track_locate(VECTOR *p, s32 *rot, s32 pos, s32 *out, s32 *out2)
{
    VECTOR a;
    VECTOR b;
    VECTOR c;
    VECTOR d;
    VECTOR unused[2];
    s32 t;
    s32 i, n, m, r, i0, i1, j0, j1, n2, ang, pitch, q, ret;
    Seg *s0, *s1;
    i = pos / 256;
    for (;;) {
        n = D_801E90E0;
        m = n * 256;
        i0 = (i + m) % n;
        m = i + (m = m + 1);
        i1 = m % n;
        s0 = &D_801733D8[i0];
        s1 = &D_801733D8[i1];
        track_point_edge(p, s0, &a, &c);
        track_point_edge(p, s1, &b, &d);
        r = line_side(&a, &c, 0, 0);
        if (r == line_side(&a, &c, (a.vx + b.vx) / 2, (a.vz + b.vz) / 2)) {
            break;
        }
        i--;
    }
    for (;;) {
        s32 i0, i1, n, m;
        n = D_801E90E0;
        m = n * 256;
        i0 = (i + m) % n;
        m = i + (m = m + 1);
        i1 = m % n;
        s0 = &D_801733D8[i0];
        s1 = &D_801733D8[i1];
        track_point_edge(p, s0, &a, &c);
        track_point_edge(p, s1, &b, &d);
        r = line_side(&b, &d, 0, 0);
        if (r == line_side(&b, &d, (a.vx + b.vx) / 2, (a.vz + b.vz) / 2)) {
            break;
        }
        i++;
    }
    ret = track_segment_project(p->vx, p->vz, i, s0, &t, out2) & 1;
    *out = (i << 8) + t;
    p->vy = -((0x100 - t) * s0->y + t * s1->y) / 256 / 2;
    ang = (q = 0x800 - rot[1]) - angle_lerp(s0->heading, s1->heading, t);
    pitch = angle_lerp(s0->pitch * 8, s1->pitch * 8, t);
    if (pitch >= 0x800) {
        pitch -= 0x1000;
    }
    rot[0] = pitch * rcos(ang) / 4096;
    return ret;
}
