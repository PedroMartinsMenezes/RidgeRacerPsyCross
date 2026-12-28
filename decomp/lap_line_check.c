/* 0x80013D40: Race: crossing the lap line (track position D_8012CDA0; crossing back counts in +0xD6 and must be undone): the lap time (+0xEC.., plus rand & 0x1F), the best lap record at 0x801D7628 (sfx 1 when beaten, else the lap jingle from 0x80071D64), lap count +0xD4, time extended (D_8012CD20 += table * 30, 'EXTENDED' timer D_8012CF58 = 150) */
/* From rr-decomp src/fn/func_80013D40.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef struct { s16 h0, a, bonus, bonus2, h8, b; } Crs;
typedef struct { s32 pad[2]; s32 pos; u8 pad2[0xC0]; s16 hCC; s16 best; s32 prev; s16 lap; s16 back; u8 pad4[0x18]; s32 laps[1]; } Car;
extern s32 D_801E90E0, D_8012CDA0, D_801D35A0, D_8012D088, D_8012CD20;
extern s16 D_801733B8, D_8007C210, D_8012CF58;
extern s16 D_80071D64[];
extern s32 D_801D7628[][2][4];
extern Crs D_8005E90C[];
s32 rand(void);
void sfx_start(s32);
#define SEC(x) ((((D_801E90E0 << 16) + (x)) % (D_801E90E0 << 8)) & ~0xFF)
void lap_line_check(Car *c)
{
    s32 dir, snd;
    dir = 0x100;
    if (D_801733B8)
        dir = -0x100;
    if (SEC(c->pos) == D_8012CDA0 && SEC(c->prev) == dir + D_8012CDA0) {
        if (c->back > 0) {
            c->back--;
        } else {
            snd = D_80071D64[D_801D35A0 - c->lap];
            if (c->lap > 0) {
                c->laps[c->lap - 1] += rand() & 0x1F;
                if (c->laps[c->lap - 1] < D_801D7628[D_8012D088][D_801733B8][D_8007C210 - 1]) {
                    D_801D7628[D_8012D088][D_801733B8][D_8007C210 - 1] = c->laps[c->lap - 1];
                    snd = 1;
                    c->best = c->lap - 1;
                }
            }
            if (snd > 0)
                sfx_start(snd);
            c->lap++;
            if (c->lap >= 2 && c->lap <= D_801D35A0) {
                D_8012CF58 = 150;
                if (D_801733B8)
                    D_8012CD20 += D_8005E90C[D_8007C210 - 1].b * 30;
                else
                    D_8012CD20 += D_8005E90C[D_8007C210 - 1].a * 30;
            }
        }
    } else if (SEC(c->pos) == dir + D_8012CDA0 && SEC(c->prev) == D_8012CDA0) {
        c->back++;
    }
}
