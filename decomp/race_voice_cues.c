/* 0x8001445C: Race (guessed: the announcer): once-per-race sounds at fixed track positions (flags D_8007C508): sfx 9 at D_8012D8D8, sfx 0xA at D_8007C4F0 on laps 1..3, sfx 2 at four points (0x8012D940) when faster than 95% of top speed */
/* From rr-decomp src/fn/func_8001445C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef struct { s32 pad[2]; s32 pos; u8 pad2[0x90]; s32 x9C; s32 spd; u8 pad3[0x2C]; s32 prev; s16 lap; } Car;
extern s16 D_801733B8, D_8007C210;
extern u16 D_8007C508;
extern s32 D_801E90E0, D_8012D8D8, D_8007C4F0;
extern s32 D_8012D940[];
void sfx_start(s32);
#define SEC(x) ((((D_801E90E0 << 16) + (x)) % (D_801E90E0 << 8)) & ~0xFF)
void race_voice_cues(Car *c)
{
    s32 i, b, k, sh, m;
    s16 f;
    if (D_801733B8 != 0)
        return;
    if (!(D_8007C508 & 1) && SEC(c->pos) == D_8012D8D8) {
        D_8007C508 |= 1;
        sfx_start(9);
    }
    if (!(D_8007C508 & 2) && SEC(c->pos) == D_8007C4F0 && c->lap == 1) {
        D_8007C508 |= 2;
        sfx_start(10);
    }
    if (!(D_8007C508 & 4) && SEC(c->pos) == D_8007C4F0 && c->lap == 2) {
        D_8007C508 |= 4;
        sfx_start(10);
    }
    if (!(D_8007C508 & 8) && SEC(c->pos) == D_8007C4F0 && c->lap == 3) {
        D_8007C508 |= 8;
        sfx_start(10);
    }
    i = 0;
    if (D_8007C210 >= 2) {
        sh = 0x10;
        m = -0x100;
    loop:
        {
            f = D_8007C508;
            if (!(f & (b = sh << i)) && (k = ((D_801E90E0 << 16) + c->pos) % (D_801E90E0 << 8) & m) == D_8012D940[i] && (((D_801E90E0 << 16) + c->prev) % (D_801E90E0 << 8) & m) == k + 0x100) {
                if (c->x9C * 95 / 100 < c->spd) {
                    D_8007C508 = f | b;
                    sfx_start(2);
                }
                return;
            }
                }
        if (++i < 4)
            goto loop;
    }
}
