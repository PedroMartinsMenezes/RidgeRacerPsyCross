/* 0x8002128C: Render: a car up close (< 0xD00 from the camera): shadow (model_draw_shadow), body and parts (models from 0x80059228 per car type +2), tunnel light (tunnel_light_set) */
/* From rr-decomp src/fn/func_8002128C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct { s16 wheel_back, body, low, parts, len, hA, hC, hE; } CarModel;
typedef struct {
    s16 flag, id;           /* +0x02: the car model */
    s32 w4;
    s32 dist;               /* +0x08: along the track */
    s32 wC;
    VECTOR pos;             /* +0x10 */
    s32 rx, ry, rz, r2C;    /* +0x20 */
    u8  p0[0x38 - 0x30];
    s32 wheel;              /* +0x38: wheel turn (bit 12: the spinning wheels) */
    s32 p3C;
    s32 y;                  /* +0x40: the ground under it (for the shadow) */
} Car;
extern CarModel D_80059228[];
extern VECTOR   D_801D9068; /* the camera */
extern MATRIX   D_801E91F0; /* the camera matrix */
extern s32      D_80173318; /* number of models */
s32  tunnel_factor_at(s32 dist);
void tunnel_light_set(s32 a);
void light_set_default(void);
s32  matrix_rot_y(MATRIX *m, s32 a);
void matrix_rot_x(MATRIX *m, s32 a);
void matrix_rot_z(MATRIX *m, s32 a);
void MulMatrix2(MATRIX *m0, MATRIX *m1);
void obj_set_matrix(void *env, VECTOR *pos, MATRIX *m);
s32  model_draw_shadow(s32 cursor, void *env, s32 model, s32 arg);
s32  model_draw(s32 cursor, void *env, s32 model, s32 arg);
void psyq_8004315C(MATRIX *m, SVECTOR *v, VECTOR *out);   /* ApplyMatrix */
typedef struct { s32 prim; } ScratchPrim;
#define SPR (GADDR(ScratchPrim *, 0x1F800000)->prim)   /* the primitive cursor */
#define SP38 GADDR(void *, 0x1F800038)                  /* the renderers' work area */
#define SP60 GADDR(void *, 0x1F800060)
#define LOD(x) ((x) < D_80173318 ? (x) : 1)

/* a car: near (or near given), shadow, body, glass, parts and both wheel pairs;
 * further, the low-detail body only */
void car_draw(Car *car, s32 near)
{
    MATRIX m0;
    MATRIX m1;
    MATRIX m2;
    MATRIX m3;
    MATRIX m4;
    SVECTOR sv;
    VECTOR v;
    VECTOR d;
    VECTOR p;
    s32 s, dist, n;
    CarModel *md;

    s = tunnel_factor_at(car->dist);
    if (s) {
        tunnel_light_set(s);
    }
    md = &D_80059228[car->id];
    if (near) {
        dist = 0;
    } else {
        d.vx = car->pos.vx - D_801D9068.vx;
        d.vz = car->pos.vz - D_801D9068.vz;
        if (d.vx < 0) {
            d.vx = -d.vx;
        }
        if (d.vz < 0) {
            d.vz = -d.vz;
        }
        dist = d.vx + d.vz;
    }
    if (dist < 0xD00) {
        matrix_rot_y(&m0, 0x800 - car->ry);
        matrix_rot_x(&m3, car->rx);
        MulMatrix2(&m0, &m3);
        m0 = m3;
        MulMatrix2(&D_801E91F0, &m0);
        p.vx = car->pos.vx;
        p.vy = car->y;
        p.vz = car->pos.vz;
        obj_set_matrix(SP60, &p, &m0);
        SPR = model_draw_shadow(SPR, SP38, LOD(md->parts + 2), 0);
        obj_set_matrix(SP60, &p, &m0);
        SPR = model_draw_shadow(SPR, SP38, LOD(md->parts + 2), 0);
        matrix_rot_z(&m2, car->rz);
        MulMatrix2(&m0, &m2);
        obj_set_matrix(SP60, &car->pos, &m2);
        SPR = model_draw(SPR, SP38, LOD(md->body), 0);
        if (car->id < 12) {
            obj_set_matrix(SP60, &car->pos, &m2);
            SPR = model_draw(SPR, SP38, LOD(md->parts), 0);
        }
        obj_set_matrix(SP60, &car->pos, &m2);
        SPR = model_draw(SPR, SP38, LOD(md->parts + 3), 0);
        matrix_rot_z(&m1, car->rz / 2);
        MulMatrix2(&m0, &m1);
        matrix_rot_x(&m4, car->wheel);
        MulMatrix2(&m1, &m4);
        if (car->wheel & 0x1000) {
            n = md->wheel_back;
        } else {
            n = md->parts + 1;
        }
        obj_set_matrix(SP60, &car->pos, &m4);
        SPR = model_draw(SPR, SP38, LOD(n), 0);
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = md->len;
        psyq_8004315C(&m3, &sv, &v);
        v.vx += car->pos.vx;
        v.vy += car->pos.vy;
        v.vz += car->pos.vz;
        obj_set_matrix(SP60, &v, &m4);
        SPR = model_draw(SPR, SP38, LOD(n), 0);
    } else if (dist < 0x2500) {
        matrix_rot_y(&m0, 0x800 - car->ry);
        matrix_rot_x(&m3, car->rx);
        MulMatrix2(&m0, &m3);
        matrix_rot_z(&m0, car->rz);
        MulMatrix2(&m3, &m0);
        MulMatrix2(&D_801E91F0, &m0);
        obj_set_matrix(SP60, &car->pos, &m0);
        SPR = model_draw(SPR, SP38, LOD(md->low), 0);
    }
    if (s) {
        light_set_default();
    }
}
