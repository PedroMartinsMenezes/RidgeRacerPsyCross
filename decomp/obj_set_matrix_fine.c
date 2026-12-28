/* 0x80012A5C: Render: as obj_set_matrix with the position in quarter units (camera * 4) */
/* From rr-decomp src/fn/func_80012A5C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "rr.h"

typedef struct {
    SVECTOR rel;            /* +0x00: the position from the camera (/4 world units) */
    VECTOR  view;           /* +0x08: rel turned by the camera matrix */
    MATRIX  m;              /* +0x18: its t[] = view */
} ObjEnv;

extern u16    D_801D9068;   /* camera x, y, z (low halves) */
extern u16    D_801D906C;
extern u16    D_801D9070;
extern MATRIX D_801E91F0;   /* the camera matrix */
void psyq_8004315C(MATRIX *m, SVECTOR *v, VECTOR *r);   /* ApplyMatrix */
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);

/* rotation m and the translation of the world position pos (low halves read) seen from the camera */
void obj_set_matrix_fine(ObjEnv *e, u16 *pos, MATRIX *m) {
    e->rel.vx = (s16)(pos[0] - (D_801D9068 * 4));
    e->rel.vy = (s16)(pos[2] - (D_801D906C * 4));
    e->rel.vz = (s16)(pos[4] - (D_801D9070 * 4));
    psyq_8004315C(&D_801E91F0, &e->rel, &e->view);
    e->m.t[0] = e->view.vx;
    e->m.t[1] = e->view.vy;
    e->m.t[2] = e->view.vz;
    SetRotMatrix(m);
    SetTransMatrix(&e->m);
}
