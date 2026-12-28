/* 0x80017838: Math: which side of the line a -> b the point (x, z) lies on (2D cross product > 0) */
#include "rr.h"

int line_side(VECTOR *a, VECTOR *b, int x, int z) {
    int bz;
    int az;
    int ax;
    int bx;

    az = a->vz;
    bz = b->vz;
    ax = a->vx;
    bx = b->vx;
    return (((((az - bz) * x) - ((ax - bx) * z)) + (ax * bz)) - (bx * az)) > 0;
}
