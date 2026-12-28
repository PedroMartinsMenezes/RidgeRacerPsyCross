/* 0x8001BAFC: Track: the segment (index << 8) holding a point, walking from a guess with line_side tests */
/* From rr-decomp src/fn/func_8001BAFC.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s32 a[5]; } Seg;
extern s32  D_801E90E0;     /* number of sections */
extern Seg *D_801733D8;     /* the course's sections */
void track_point_edge(void *p, Seg *s, VECTOR *left, VECTOR *right);
s32  line_side(VECTOR *a, VECTOR *b, s32 x, s32 z);

/* the section the point p is in, starting at pos: steps back, then forward, until p is between its edges */
s32 track_find_segment(void *p, s32 pos)
{
    VECTOR a;
    VECTOR b;
    VECTOR c;
    VECTOR d;
    VECTOR unused[2];
    s32 i, n, m, r, i0, i1;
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
    return i << 8;
}
