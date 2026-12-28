/* 0x80038BB4: Objects (guessed: the plane): started at a fixed track position (0xC000 / 0x13500 / 0xD200 by course and lap) after a random delay, from 0x80074D9C; its sound */
/* From rr-decomp src/fn/func_80038BB4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s32 timer; s32 played; VECTOR pos; } Snd;
extern s16 D_8007C210, D_8007C32C;
extern Snd D_801D3588;
extern s32 D_801E90E0, D_8007C260, D_8007C268, D_8007C26C, D_8007C270;
extern VECTOR D_80074D9C, D_80074DAC;
s32 rand(void);
s32 isqrt(s32);
void sfx_start(s32);
#define SEC(x) ((((D_801E90E0 << 16) + (x)) % (D_801E90E0 << 8)) & ~0xFF)
void plane_update(void)
{
    VECTOR d;
    s32 c1, c2, k;
    Snd *s = &D_801D3588;
    c1 = 0x13500;
    k = 200;
    if (D_8007C210 < 3)
        c1 = 0xC000;
    c2 = 0xD200;
    if (D_8007C210 < 3)
        c2 = 0xC000;
    if (SEC(D_8007C260) == c1 && D_8007C32C != 2) {
        s->timer = rand() & 0x7F;
        D_801D3588.pos = D_80074D9C;
        D_801D3588.played = 0;
    }
    if (SEC(D_8007C260) == c2 && D_8007C32C == 2) {
        s->timer = rand() & 0x3F;
        s->pos = D_80074D9C;
        s->played = 0;
    }
    if (s->timer > 0) {
        s->timer++;
        if (s->timer > 1800)
            s->timer = 0;
        s->pos.vx += k * D_80074DAC.vx / 65536;
        s->pos.vy += k * D_80074DAC.vy / 65536;
        s->pos.vz += k * D_80074DAC.vz / 65536;
        if (s->played == 0) {
            d.vx = D_8007C268 - s->pos.vx;
            d.vy = D_8007C26C - s->pos.vy;
            d.vz = D_8007C270 - s->pos.vz;
            if (d.vx < 0x1000 && d.vz < 0x1000 && d.vx > -0x1000 && d.vz > -0x1000) {
                if (isqrt(d.vx * d.vx / 4 + d.vy * d.vy / 4 / 2 + d.vz * d.vz / 4) >> 10 <= 0x7FFF) {
                    s->played = 1;
                    sfx_start(0x2B);
                }
            }
        }
    }
}
