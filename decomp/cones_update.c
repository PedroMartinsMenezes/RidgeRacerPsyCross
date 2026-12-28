/* 0x80039874: Objects (guessed: cones): a standing object (0x801D7F58, 0x14 bytes each) within 0x40 of the car is knocked away at twice the car's velocity with sfx 0x22 / 0x23, then flies and lands */
/* From rr-decomp src/fn/func_80039874.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s32 state; s32 x, y, z; s32 pad; s32 h; s32 ry; s32 pad2[2]; VECTOR v; s32 vr; } Obj;
extern s32 D_8012CD28;
extern Obj D_801D7F58[];
extern s16 D_801733B8;
extern s32 D_800750DC[];
extern VECTOR D_8007C2B8;
extern s32 D_8007C2F8;
extern char D_8007C258[];
s32 cone_near_car(Obj *);
s32 cone_hits_corner(Obj *);
void sfx_start(s32);
void car_impact_start(s32, void *);
void cones_update(void)
{
    s32 i;
    Obj *o;
    if (D_8012CD28)
        D_8012CD28--;
    for (o = D_801D7F58, i = 0; i < 6; i++, o++) {
        if (o->state == 0) {
            if (cone_near_car(o)) {
                if (D_801733B8)
                    sfx_start(0x22);
                else
                    sfx_start(0x23);
                o->state = 1;
                o->v = D_8007C2B8;
                o->v.vx *= 2;
                o->v.vz *= 2;
                o->vr = (o->v.vx * o->v.vx + o->v.vz * o->v.vz) / 8192;
            }
        } else if (o->state == 1) {
            o->x += o->v.vx / 256;
            o->z += o->v.vz / 256;
            o->v.vx = o->v.vx * 15 / 16;
            o->v.vz = o->v.vz * 15 / 16;
            o->ry += o->vr / 256;
            o->vr = o->vr * 15 / 16;
            if (o->h < D_800750DC[D_801733B8])
                o->h += 0x80;
            else
                o->h = D_800750DC[D_801733B8];
            if (o->v.vx == 0 && o->v.vz == 0 && o->vr == 0 && o->h == D_800750DC[D_801733B8])
                o->state = 2;
        } else if (cone_hits_corner(o)) {
            car_impact_start(3, D_8007C258);
            if (D_8012CD28 == 0 && D_8007C2F8 > 400) {
                sfx_start(0x1E);
                D_8012CD28 = 4;
            }
        }
    }
}
