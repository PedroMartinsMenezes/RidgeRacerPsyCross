/* 0x800129AC: Render: a model's position relative to the camera, rotated by the camera matrix 0x801E91F0 (psyq_8004315C), then SetRotMatrix / SetTransMatrix (world = position + R*v/4) */
#include "rr.h"

/* The work block: the camera-relative position, its rotated form and the
 * matrix handed to the GTE (translation = rotated position * 4). */
typedef struct {
    SVECTOR rel;    /* +0x00 */
    VECTOR  rot;    /* +0x08 */
    MATRIX  m;      /* +0x18 */
} ObjXform;

int SetRotMatrix();
int SetTransMatrix();
int psyq_8004315C();
extern u_short D_801D9068;
extern u_short D_801D906C;
extern u_short D_801D9070;
extern int D_801E91F0;

void obj_set_matrix(ObjXform *o, u_short *pos, int rot) {
    int tz;

    o->rel.vx = pos[0] - D_801D9068;
    o->rel.vy = pos[2] - D_801D906C;
    o->rel.vz = pos[4] - D_801D9070;
    psyq_8004315C(&D_801E91F0, &o->rel, &o->rot);
    o->m.t[0] = o->rot.vx * 4;
    o->m.t[1] = o->rot.vy * 4;
    tz = o->rot.vz * 4;
    o->m.t[2] = tz;
    SetRotMatrix(rot, tz);
    SetTransMatrix(&o->m);
}
