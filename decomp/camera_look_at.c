/* 0x8002CC44: Camera: (eye, target) the camera at eye eased 1/8 towards target, heading and pitch from atan2_angle / isqrt of the difference, roll 0, camera_matrix_build (the ending's camera path) */
/* From rr-decomp src/fn/func_8002CC44.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { VECTOR p; VECTOR r; } Cam;
extern Cam D_801D9068;
s32 atan2_angle(s32, s32); s32 isqrt(s32); void camera_matrix_build(void);
void camera_look_at(VECTOR *src, VECTOR *tgt) {
    VECTOR d;
    s32 k;
    D_801D9068.p = *src;
    D_801D9068.p.vx += (tgt->vx - D_801D9068.p.vx) / 8;
    D_801D9068.p.vy += (tgt->vy - D_801D9068.p.vy) / 8;
    D_801D9068.p.vz += (tgt->vz - D_801D9068.p.vz) / 8;
    k = 0x400;
    d.vx = tgt->vx - src->vx;
    d.vy = tgt->vy - src->vy;
    d.vz = tgt->vz - src->vz;
    D_801D9068.r.vy = k - atan2_angle(d.vx, d.vz);
    D_801D9068.r.vx = k - atan2_angle(d.vy, isqrt(d.vx * d.vx + d.vz * d.vz) >> 6);
    D_801D9068.r.vz = 0;
    camera_matrix_build();
}
