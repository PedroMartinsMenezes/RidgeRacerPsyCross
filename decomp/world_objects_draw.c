/* 0x800163E4: Render: every scenery list of the course (0x80072A48.., by race state D_801D9060), the special objects (0x80072F00, 0x80072F68, 0x80072E18, 0x80072F18) and the cars */
/* From rr-decomp src/fn/func_800163E4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
#include "guest.h"
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 model; s16 pad; s32 x, y, z, arg; s16 rot; s16 pad2; } Obj;
typedef struct { s16 pad; s16 model; s32 pad2[3]; VECTOR pos; VECTOR rot; s32 pad3[2]; s32 wr; u8 rest[0x114 - 0x3C]; } Car;
typedef struct { s16 l[5]; } Lod;
extern u32 D_801D82D8[];
extern MATRIX D_801E91F0;
extern s32 D_80173318;
#define D_1F800000 (*GADDR(u32 *, 0x1F800000))     /* the primitive cursor */
extern s16 D_801D9060, D_801733B8, D_8007C32C, D_8012CFD0, D_8012CF58;
extern u16 D_8007B1E8, D_8007C508, D_801D34F8, D_80173310;
extern s32 D_80173478, D_8012CD88, D_801D35A0;
extern Obj D_80072A48[], D_80072AA8[], D_80072B58[], D_80072C00[], D_80072CD8[], D_80072DB0[];
extern GPTR(Obj) D_80072B50[];   /* the reversed course's lists */
extern VECTOR D_80072E10, D_80072E20, D_80072E30, D_80072E40, D_80072E50, D_80072E70, D_80072E90, D_80072EA0, D_80072EB0, D_80072EC0, D_80072ED0, D_80072EE0, D_80072EF0, D_80072F00, D_80072F10, D_80072F40, D_80072F50, D_80072F60;
extern VECTOR D_80072F20[];
extern Lod D_8005932C[];
extern u8 D_800100F4[];
extern u8 D_80077138[][4];
void scenery_list_draw(Obj *); void scenery_list_draw_fog(Obj *); void scenery_list_draw_near(Obj *);
void matrix_rot_y(MATRIX *, s32); void matrix_rot_x(MATRIX *, s32);
void MulMatrix2(MATRIX *, MATRIX *);
void obj_set_matrix(void *, VECTOR *, MATRIX *);
u32 model_draw(u32, void *, s32, s32);
u32 model_draw_fog(u32, void *, s32, s32);
u32 model_draw_shadow(u32, void *, s32, s32);
void car_draw_lod(Car *);
s32 rsin(s32);
#define SP60 GADDR(void *, 0x1F800060)
#define SP38 GADDR(void *, 0x1F800038)
extern s32 D_1F800038;
#define SP38W D_1F800038
#define CL(x) ((x) < D_80173318 ? (x) : 1)
#define VIS(v) (D_801D82D8[((v).vz + 0x400) / 2048] & (1 << (((v).vx + 0x400) / 2048)))
/* the course's objects: the scenery lists by race state and course, then the special objects in
 * visible cells (the skid mark, the windmill, the pit crew and their car, the start flag...) */
void world_objects_draw(void) {
    MATRIX m;
    MATRIX m2;
    VECTOR v;
    Car car;
    VECTOR v2;
    s32 n, k;
    s32 id;
    if (D_801D9060 == 6) {
        scenery_list_draw(D_80072A48);
        scenery_list_draw_near(D_80072AA8);
    } else if (D_801D9060 < 3) {
        scenery_list_draw(D_80072A48);
        scenery_list_draw_near(D_801733B8 ? *(D_801D9060 < 3 ? D_80072B50 : D_80072B50 + 1) : D_80072AA8);
        scenery_list_draw_near(D_80072AA8);
    } else {
        scenery_list_draw(D_80072B58);
    }
    scenery_list_draw(D_80173478 < 3 ? D_80072C00 : D_80072CD8);
    if (D_801733B8) {
        scenery_list_draw_fog(D_80072DB0);
        matrix_rot_y(&m, 0x874);
        MulMatrix2(&D_801E91F0, &m);
        obj_set_matrix(SP60, &D_80072F00, &m);
        D_1F800000 = model_draw(D_1F800000, SP38, CL(0x43), 0);
        obj_set_matrix(SP60, &D_80072F00, &m);
        D_1F800000 = model_draw(D_1F800000, SP38, CL(((D_8007B1E8 >> 2) & 0xF) + 0x44), 0);
    }
    if (D_801733B8 && (D_8007C508 & 0x20) && VIS(D_80072F40)) {
        v = D_80072F40;
        v.vy -= D_8007C32C << 8;
        obj_set_matrix(SP60, &v, &D_801E91F0);
        D_1F800000 = model_draw_fog(D_1F800000, SP38, CL(0x8B), 0);
    }
    if (D_801733B8 && (D_8007C508 & 0x40) && VIS(D_80072F50)) {
        v = D_80072F50;
        v.vy -= D_8007C32C * 0x220;
        obj_set_matrix(SP60, &v, &D_801E91F0);
        D_1F800000 = model_draw_fog(D_1F800000, SP38, CL(0x8B), 0x10000);
    }
    if (VIS(D_80072F60)) {
        matrix_rot_x(&m, 0x400);
        matrix_rot_y(&m2, D_80072F60.pad + 0x400);
        MulMatrix2(&m2, &m);
        MulMatrix2(&D_801E91F0, &m);
        SP38W += 0x14;
        obj_set_matrix(SP60, &D_80072F60, &m);
        D_1F800000 = model_draw_fog(D_1F800000, SP38, CL(0xFA), 0);
        SP38W -= 0x14;
    }
    if (VIS(D_80072E10)) {
        matrix_rot_y(&m, D_801733B8 ? -(D_8007B1E8 << 4) : D_8007B1E8 << 4);
        MulMatrix2(&D_801E91F0, &m);
        obj_set_matrix(SP60, &D_80072E10, &m);
        D_1F800000 = model_draw_fog(D_1F800000, SP38, CL(0xAF), 0);
    }
    if (VIS(D_80072F10)) {
        obj_set_matrix(SP60, &D_80072F10, &D_801E91F0);
        D_1F800000 = model_draw_fog(D_1F800000, SP38, CL(0x101), ((((((D_8007B1E8 >> 2) & 3) + 0x10F) / 16 + 0x1E0) << 6) + ((((D_8007B1E8 >> 2) & 3) + 0x10F) & 0xF) - 0x7C42) << 16);
    }
    if (VIS(D_80072E90)) {
        if (D_801D34F8 == 0x1A || D_801733B8 || D_8012CD88 < 0x384) {
            obj_set_matrix(SP60, &D_80072E90, &D_801E91F0);
            D_1F800000 = model_draw(D_1F800000, SP38, CL(0x43), 0);
            obj_set_matrix(SP60, &D_80072E90, &D_801E91F0);
            D_1F800000 = model_draw(D_1F800000, SP38, CL(((D_8007B1E8 >> 2) & 0xF) + 0x44), 0);
        } else {
            obj_set_matrix(SP60, &D_80072E90, &D_801E91F0);
            D_1F800000 = model_draw(D_1F800000, SP38, CL(0x92), 0);
            obj_set_matrix(SP60, &D_80072EB0, &D_801E91F0);
            D_1F800000 = model_draw(D_1F800000, SP38, CL(0x98), 0);
            obj_set_matrix(SP60, &D_80072ED0, &D_801E91F0);
            D_1F800000 = model_draw(D_1F800000, SP38, CL(0x99), 0);
            obj_set_matrix(SP60, &D_80072ED0, &D_801E91F0);
            D_1F800000 = model_draw_shadow(D_1F800000, SP38, CL(0xA4), 0);
            id = D_8012CFD0;
            n = D_8005932C[id].l[4];
            if (n >= 10) {
                obj_set_matrix(SP60, &D_80072EC0, &D_801E91F0);
                D_1F800000 = model_draw(D_1F800000, SP38, CL(0x9B), 0);
                n -= 10;
                v2 = D_80072EC0;
                v2.vz -= 0x30;
                obj_set_matrix(SP60, &v2, &D_801E91F0);
                D_1F800000 = model_draw(D_1F800000, SP38, CL(n + 0x9A), 0);
            } else {
                obj_set_matrix(SP60, &D_80072EC0, &D_801E91F0);
                D_1F800000 = model_draw(D_1F800000, SP38, CL(n + 0x9A), 0);
            }
            obj_set_matrix(SP60, &D_80072EA0, &D_801E91F0);
            D_1F800000 = model_draw(D_1F800000, SP38, CL(0x91), 0);
            obj_set_matrix(SP60, &D_80072E90, &D_801E91F0);
            D_1F800000 = model_draw(D_1F800000, SP38, CL(D_800100F4[(D_8007B1E8 >> 2) & 0xF] + 0x62), 0);
            car.model = id;
            car.pos = D_80072EE0;
            car.rot = D_80072EF0;
            car.rot.vy = 0;
            car.rot.vx = 0;
            car.rot.vz = 0x100;
            car.wr = D_8007B1E8 << 4;
            car_draw_lod(&car);
        }
    }
    if (VIS(D_80072E70)) {
        matrix_rot_y(&m, rsin(D_8007B1E8 << 6) / 8 + 0xC00);
        MulMatrix2(&D_801E91F0, &m);
        obj_set_matrix(SP60, &D_80072E70, &m);
        D_1F800000 = model_draw_fog(D_1F800000, SP38, CL(0xC0), 0);
    }
    if (D_80173478 > 0 && D_801D9060 < 2) {
        n = (D_801733B8 ? D_80173310 - 0x78 : D_80173310 - 0x5A) / 3;
        if (n < 0) n = 0;
        if (n < 0x168) {
            v = D_80072F20[D_801733B8];
            v.vx -= n / 8 * 0x9A6 / 100;
            v.vz -= n / 8 * 0x208 / 100;
            matrix_rot_y(&m, v.pad);
            MulMatrix2(&D_801E91F0, &m);
            SP38W += 0x78;
            obj_set_matrix(SP60, &v, &m);
            D_1F800000 = model_draw(D_1F800000, SP38, CL((n & 7) + 0xA6), 0);
            obj_set_matrix(SP60, &v, &m);
            D_1F800000 = model_draw(D_1F800000, SP38, CL(D_80077138[D_801733B8][D_80173478 - 1] * 8 + 0x117 + (n & 7)), 0);
            SP38W -= 0x78;
        }
    }
    if (D_801733B8) {
        if (VIS(D_80072E30)) {
            matrix_rot_y(&m, 0x2CC);
            MulMatrix2(&D_801E91F0, &m);
            obj_set_matrix(SP60, &D_80072E30, &m);
            D_1F800000 = model_draw_fog(D_1F800000, SP38, CL(D_8007C32C == D_801D35A0 ? 0xB6 : 0xB5), 0);
        }
    } else {
        if (VIS(D_80072E20)) {
            matrix_rot_y(&m, 0x400);
            MulMatrix2(&D_801E91F0, &m);
            obj_set_matrix(SP60, &D_80072E20, &m);
            D_1F800000 = model_draw(D_1F800000, SP38, CL(D_8007C32C == D_801D35A0 ? 0xB6 : 0xB5), 0);
        }
    }
    k = 0xB9;
    if (D_8012CF58) k = ((D_8007B1E8 >> 2) & 1) + 0xB7;
    if (VIS(D_80072E40)) {
        matrix_rot_y(&m, 0xAC0);
        MulMatrix2(&D_801E91F0, &m);
        obj_set_matrix(SP60, &D_80072E40, &m);
        D_1F800000 = model_draw(D_1F800000, SP38, CL(k), 0);
    }
    if (VIS(D_80072E50)) {
        matrix_rot_y(&m, 0xB20);
        MulMatrix2(&D_801E91F0, &m);
        obj_set_matrix(SP60, &D_80072E50, &m);
        D_1F800000 = model_draw(D_1F800000, SP38, CL(k), 0);
    }
}
