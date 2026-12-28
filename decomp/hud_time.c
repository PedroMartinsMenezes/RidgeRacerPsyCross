/* 0x8001FFD8: Named in the function tree (NumPad9) */
/* From rr-decomp src/fn/func_8001FFD8.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
extern char D_80073124[];
void hud_label(s32, s32, char *, s32);
void hud_time(s32 x, s32 y, s32 t, s32 col, s32 rate)
{
    s32 s = t / rate;
    s32 f = t % rate;
    s32 m = s / 60;
    s32 sec = s % 60;
    s32 cs = f * 1000 / rate;
    D_80073124[0] = m + '0';
    D_80073124[2] = sec / 10 + '0';
    D_80073124[3] = sec % 10 + '0';
    D_80073124[5] = cs / 100 + '0';
    D_80073124[7] = cs % 10 + '0';
    D_80073124[6] = cs / 10 % 10 + '0';
    hud_label(x, y, D_80073124, col);
}
