#include "rr.h"

typedef struct {
    char pad0[4];
    int  colour;                         /* +0x04: 0 red, else yellow (?) */
    char pad1[0x10 - 0x08];
    int  x;                              /* +0x10 */
    char pad2[0x18 - 0x14];
    int  z;                              /* +0x18 */
    char pad3[0x24 - 0x1C];
    int  heading;                        /* +0x24 */
} MapObj;

extern short D_8007406C[4][2];           /* arrow corners (?) */

/* 0x80028CE4: a car's arrow on the course map. */
void hud_draw_map_marker(MapObj *o)
{
    int mx = 80 - o->x * 16 / 12 / 256 / 4;
    int my = o->z * 16 / 12 / 256 / 4 + 3;
    int s, c;
    POLY_F4 *p;
    short *xy, *v;
    int i;

    if (D_8012D088) {
        mx = 90 - mx;
        s = rsin(o->heading + 0x800);
        c = rcos(o->heading + 0x800);
    } else {
        s = rsin(0x800 - o->heading);
        c = rcos(0x800 - o->heading);
    }
    p = PRIM_CURSOR;
    SetPolyF4(p);
    SetShadeTex(p, 1);
    xy = &p->x0;
    for (i = 0; i < 4; i++) {
        *xy++ = mx + (c * D_8007406C[i][0] + s * D_8007406C[i][1]) / 4096;
        *xy++ = my + (-s * D_8007406C[i][0] + c * D_8007406C[i][1]) / 4096;
    }
    if (o->colour == 0) {
        p->r0 = 0xFF;
        p->g0 = 0;
    } else {
        p->r0 = 0xFF;
        p->g0 = 0xFF;
    }
    p->b0 = 0;
    AddPrim(&DB->ot[0x2DB], p++);
    PRIM_CURSOR = p;
}
