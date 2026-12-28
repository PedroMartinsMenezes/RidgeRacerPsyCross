/* 0x80021CB4: Rivals: +0x9E = 1 when the car's lap progress is ahead of the player's */
/* From rr-decomp src/fn/func_80021CB4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef struct { s32 pad[2]; s32 pos; u8 pad2[0x90]; s16 lap; s16 ahead; } Car;
extern s16 D_8007C210;
extern s16 D_801D77B8;
extern s32 D_80173348;
void rival_ahead_update(Car *p)
{
    s32 sh, len, d, s;
    len = 0x17000;
    if (D_8007C210 < 3)
        len = 0x10000;
    if (D_801D77B8 == 0) {
        s = 0x2800;
        if (p->pos >= s)
            d = len + s - p->pos;
        else
            d = s - p->pos;
        d += len * p->lap;
        if (d < D_80173348)
            p->ahead = 1;
        else
            p->ahead = 0;
    } else if (D_801D77B8 == 1) {
        s = 0xB900;
        if (D_8007C210 >= 3)
            s = 0x12900;
        if (p->pos >= s)
            d = p->pos - s;
        else
            d = len - s + p->pos;
        d += len * p->lap;
        if (d < D_80173348)
            p->ahead = 1;
        else
            p->ahead = 0;
    }
}
