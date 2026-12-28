/* 0x80018584: Math: rotation matrix about Z, 4096 = 1.0 */
#include "rr.h"

void matrix_rot_z(MATRIX *m, int angle) {
    short s;
    short c;

    s = rsin(angle);
    c = rcos(angle);
    m->m[0][0] = c;
    m->m[0][1] = -s;
    m->m[0][2] = 0;
    m->m[1][0] = s;
    m->m[1][1] = c;
    m->m[1][2] = 0;
    m->m[2][0] = 0;
    m->m[2][1] = 0;
    m->m[2][2] = 0x1000;
}
