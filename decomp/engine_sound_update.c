/* 0x8001AE90: Sound: the engine loops' volumes and pitches (0x801D354C..) from the smoothed rpm D_801D7800 and the throttle D_80173140, master D_801D7E38 */
/* From rr-decomp src/fn/func_8001AE90.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
extern s32 D_801D7800, D_80173140, D_801D7E38;
extern s16 D_801D354E, D_801D356C, D_801D3550, D_801D355A, D_801D355C, D_801D3554, D_801D3556, D_801D3560, D_801D3562;
void engine_sound_update(void)
{
    s32 rpm = D_801D7800;
    s32 s = D_80173140;
    s32 t;
    s32 p;
    D_801D354E = (rpm / 500 + (t = s * 120 / 256 + 20)) * D_801D7E38 / 256;
    D_801D356C = 0;
    p = rpm * 3 * 2048 / 10000 + 0x1200;
    D_801D3550 = p;
    D_801D355A = (rpm / 250 - (t = s * 30 / 256 - 35)) * D_801D7E38 / 256;
    D_801D355C = p;
    D_801D3554 = (rpm / 1000 + (t = s * 80 / 256 + 10)) * D_801D7E38 / 256;
    D_801D3556 = p;
    D_801D3560 = 0;
    D_801D3562 = p;
    D_801D3560 = s * 30 / 256 * D_801D7E38 / 256;
    D_801D3562 = p;
}
