/* 0x8001865C: Math: rotation matrix about X, 4096 = 1.0 */
#include "rr.h"

void matrix_rot_x(MATRIX *m, int angle) {
    short s;
    short c;

    s = rsin(angle);
    c = rcos(angle);
    m->m[0][0] = 0x1000;
    m->m[0][1] = 0;
    m->m[0][2] = 0;
    m->m[1][0] = 0;
    m->m[1][1] = c;
    m->m[1][2] = -s;
    m->m[2][0] = 0;
    m->m[2][1] = s;
    m->m[2][2] = c;
}
