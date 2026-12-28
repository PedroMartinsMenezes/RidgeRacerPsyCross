/* 0x80033438: Car: pitch +0x20 from the launch (first 30 frames), throttle (nose up) and brake (nose down), easing back */
/* From rr-decomp src/fn/func_80033438.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

typedef struct {
    u8  _00[0x20];
    s32 pitch;              /* +0x20 */
    u8  _24[0xA0 - 0x24];
    s32 speed;              /* +0xA0 */
    u8  _A4[0xC8 - 0xA4];
    s16 brake;              /* +0xC8 */
    s16 accel;              /* +0xCA */
} Car;

extern s16 D_801D9060;      /* race state (2: started) */
extern s32 D_8012CF80;      /* the squat */
extern s32 D_8012CD20;      /* race time */

/* the body's pitch: squats on start and acceleration, dives on braking */
void car_pitch_squat(Car *car) {
    s16 *s = (s16 *)((u8 *)car + 0x58);
    if (D_801D9060 < 2) {
        D_8012CF80 = 0;
        return;
    }
    if (D_8012CD20 < 30) {
        if (++D_8012CF80 > 16) {
            D_8012CF80 = 16;
        }
    } else if (car->accel > 0x80 && car->speed > 0x50) {
        if (++D_8012CF80 > 8) {
            D_8012CF80 = 8;
        }
    } else if (s[0x38] > 0x80) {        /* car->brake, through the physics state at +0x58 */
        D_8012CF80 -= 2;
        if (D_8012CF80 < -16) {
            D_8012CF80 = -16;
        }
    } else {
        D_8012CF80 = D_8012CF80 * 3 / 4;
    }
    car->pitch += D_8012CF80;
}
