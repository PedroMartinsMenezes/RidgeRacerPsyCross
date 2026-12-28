/* 0x8003336C: Car: jump ramps: off a ramp (track_ramp_at) the car is airborne (+0xB8) and its pitch follows a ramp-dependent curve (0x800747E0) */
/* From rr-decomp src/fn/func_8003336C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    u8  _00[0x20];
    s32 y;                  /* +0x20: height */
    u8  _24[0xA0 - 0x24];
    s32 speed;              /* +0xA0 */
    u8  _A4[0xB8 - 0xA4];
    s16 jumping;            /* +0xB8 */
    s16 hBA;                /* +0xBA */
    s32 vy;                 /* +0xBC: vertical speed */
    s32 y0;                 /* +0xC0 */
} Car;

extern s32 D_800747E0[];    /* each ramp's steepness */
extern s32 D_8012CFA8;      /* height change this frame */
s32 track_ramp_at(Car *car);

void car_jump_update(Car *car) {
    s32 y;
    s32 vy;
    s32 ny;
    s32 ramp;

    if (car->jumping != 0) {
        y = car->y;
        ny = car->y0 + car->vy;
        car->y = ny;
        D_8012CFA8 = ny - y;
        return;
    }
    ramp = track_ramp_at(car);
    if (ramp != 0) {
        car->jumping = 1;
        vy = (s32)-car->speed / (s32)D_800747E0[ramp];
        car->hBA = 0;
        car->vy = vy;
        car->y0 = (s32)(car->y - vy);
    }
}
