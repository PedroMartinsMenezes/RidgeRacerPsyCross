/* 0x800185F0: Math: rotation matrix about Y (cos, 0, -sin / 0, 1, 0 / sin, 0, cos), 4096 = 1.0 */
#include "rr.h"

void matrix_rot_y(MATRIX *m, int angle) {
    short s;
    short c;

    s = rsin(angle);
    c = rcos(angle);
    m->m[0][0] = c;
    m->m[0][1] = 0;
    m->m[0][2] = -s;
    m->m[1][0] = 0;
    m->m[1][1] = 0x1000;
    m->m[1][2] = 0;
    m->m[2][0] = s;
    m->m[2][1] = 0;
    m->m[2][2] = c;
}
