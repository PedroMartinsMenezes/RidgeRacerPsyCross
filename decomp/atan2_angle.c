/* 0x800187A0: Math: atan2(x, z) as a 0x1000-per-turn angle, octants from the table at 0x8005E93C */
/* From rr-decomp src/fn/func_800187A0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
extern s16 D_8005E93C[];
s32 atan2_angle(s32 a, s32 b)
{
    s32 r;
    if (a == 0) {
        if (b == 0)
            r = 0;
        else if (b > 0)
            r = 0x400;
        else
            r = -0x400;
    } else if (a > 0) {
        if (b >= 0) {
            if (a < b)
                r = 0x400 - D_8005E93C[a * 1024 / b];
            else
                r = D_8005E93C[b * 1024 / a];
        } else {
            b = -b;
            if (a < b)
                r = D_8005E93C[a * 1024 / b] - 0x400;
            else
                r = -D_8005E93C[b * 1024 / a];
        }
    } else {
        a = -a;
        if (b >= 0) {
            if (a < b)
                r = D_8005E93C[a * 1024 / b] + 0x400;
            else
                r = 0x800 - D_8005E93C[b * 1024 / a];
        } else {
            b = -b;
            if (a >= b)
                r = D_8005E93C[b * 1024 / a] + 0x800;
            else
                r = 0xC00 - D_8005E93C[a * 1024 / b];
        }
    }
    return r;
}
