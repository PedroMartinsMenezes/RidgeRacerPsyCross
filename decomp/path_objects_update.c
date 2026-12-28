/* 0x8003916C: Objects: the path followers at 0x801D8128 (0x18 bytes each) move along their point paths, heading by atan2_angle */
/* From rr-decomp src/fn/func_8003916C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s32 x, z, pad, dt; } PathNode;
typedef struct {
    s32 on;
    s32 t;                  /* position along the path (<< 12) */
    GPTR(PathNode) path;
    s32 end;                /* the last node */
    s32 x, y, z;
    s32 ry;
    s32 ox, _24;            /* offset from the path */
    s32 oz, _2C;
    s32 model;
} PathObj;
typedef struct { s16 pad[5]; s16 model; s16 pad2[2]; } CarModel;
extern s32      D_801D7668;     /* frames since the last one started */
extern PathObj  D_801D8128[8];
extern u16      D_8007B1E8;     /* frame counter */
extern PathNode D_80074DBC[];   /* the path of 0..3 */
extern PathNode D_80074EBC[];   /* the path of 4..7 */
extern CarModel D_80059220[];
s32 atan2_angle(s32 x, s32 z);
s32 rand(void);

/* the objects moving along their paths (0..3 cars, 4..7 the others); new ones start at random */
void path_objects_update(void)
{
    VECTOR v;
    PathObj *o;
    s32 i, k, f, g;
    PathNode *n;
    D_801D7668++;
    for (o = D_801D8128, i = 0; i < 8; i++, o++) {
        if (o->on) {
            k = o->t >> 12;
            f = o->t & 0xFFF;
            g = 0x1000 - f;
            v.vx = (g * o->path[k].x + f * o->path[k + 1].x) / 4096 + o->ox;
            v.vz = (g * o->path[k].z + f * o->path[k + 1].z) / 4096 + o->oz;
            o->ry = atan2_angle(v.vx - o->x, v.vz - o->z) + 0x400;
            o->x += (v.vx - o->x) / 16;
            o->z += (v.vz - o->z) / 16;
            if (i >= 4 && k >= 9 && k < 12) {
                o->y++;
            }
            o->t += o->path[k].dt;
            if (o->t / 4096 >= o->end) {
                o->on = 0;
            }
        } else if (D_801D7668 > 8) {
            if (i < 4) {
                if (!(rand() & 0x126)) {
                    o->on = 1;
                    o->t = 0x400;
                    o->oz = 0;
                    o->ox = 0;
                    if (D_8007B1E8 & 8) {
                        o->oz = 0xA0;
                        o->ox = 0xA0;
                    }
                    o->model = D_80059220[D_8007B1E8 & 7].model;
                    o->path = D_80074DBC;
                    o->y = -12;
                    o->end = 15;
                    o->x = o->path[0].x + o->ox;
                    o->z = o->path[0].z + o->oz;
                    D_801D7668 = 0;
                }
            } else if (!(rand() & 0x238C)) {
                o->on = 1;
                o->t = 0x400;
                o->oz = 0;
                o->ox = 0;
                o->path = D_80074EBC;
                o->y = -0xD0;
                o->end = 15;
                o->model = (D_8007B1E8 & 1) + 0xC6;
                o->x = o->path[0].x + o->ox;
                o->z = o->path[0].z + o->oz;
                D_801D7668 = 0;
            }
        }
    }
}
