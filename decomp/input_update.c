/* 0x8002E778: Player 1 input, each frame: the BIOS pad buffer at 0x80173170 (status, id 0x41 digital pad / 0x23 NeGcon, buttons active low, NeGcon twist / I / II / L) into the input struct at 0x801D35A8 (buttons, previous, newly pressed, steering 0x80 +- speed, analog 0..0x6A); then steering eased toward the target (+0x14, step D_80074358, max D_800771CC) */
/* From rr-decomp src/fn/func_8002E778.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u8 st, type; u16 btn, prev, trig; s16 steer, a, b, c; s16 p10, p12, x14; } Pad;
extern Pad D_801D35A8;
extern u8 D_80173170[];
extern s32 D_8007B1C0;
extern u16 D_8012CFF8, D_8012CFFA, D_8012CFFC, D_801D7808;
extern s16 D_801733D0, D_8012D0B0;
extern s16 D_800771CC[];
extern u16 D_80074358[][2];
void input_update(void)
{

    u8 *rx = D_80173170;
    Pad *p = &D_801D35A8;
    s32 d;
    u16 b;
    s16 v;
    D_8007B1C0 = rx[1];
    p->st = rx[0];
    p->type = rx[1];
    if (rx[0] != 0)
        return;
    if (rx[1] == 0x41) {
        p->prev = p->btn;
        p->btn = b = ~((rx[2] << 8) | rx[3]);
        p->trig = b & ~p->prev;
        d = (p->btn & 0x2000) != 0;
        p->steer = ((b & 0x8000) ? d - 1 : d) * D_800771CC[D_801733D0] + 0x80;
        p->a = (s16)(p->btn << 9) >> 15 & 0x6A;
        p->b = (s16)(p->btn << 8) >> 15 & 0x6A;
        p->c = (s16)(p->btn << 12) >> 15 & 0x6A;
    } else if (rx[1] == 0x23) {
        p->prev = p->btn;
        p->btn = ~((rx[2] << 8) | rx[3]);
        p->steer = rx[4];
        p->a = rx[5] - D_8012CFF8;
        p->b = rx[6] - D_8012CFFA;
        p->c = rx[7] - D_8012CFFC;
        if (p->a < 0)
            p->a = 0;
        if (p->b < 0)
            p->b = 0;
        if (p->c < 0)
            p->c = 0;
        if (p->steer >= 0xA3)
            p->btn |= 0x2000;
        if (p->steer < 0x5E)
            p->btn |= 0x8000;
        if (p->a >= 0x36)
            p->btn |= 0x40;
        if (p->b >= 0x36)
            p->btn |= 0x80;
        if (p->c >= 0x36)
            p->btn |= 4;
        p->trig = p->btn & ~p->prev;
    } else {
        p->st = 1;
        p->btn = 0;
        p->steer = 0x80;
        p->a = 0;
        p->b = 0;
        p->c = 0;
    }
    v = p->steer - (D_801D7808 + 0x80);
    if (v > 0) {
        v -= D_80074358[D_8012D0B0][0];
        if (v < 0)
            v = 0;
        if (v > D_800771CC[D_801733D0])
            v = D_800771CC[D_801733D0];
    } else {
        v += D_80074358[D_8012D0B0][0];
        if (v > 0)
            v = 0;
        if (v < -D_800771CC[D_801733D0])
            v = -D_800771CC[D_801733D0];
    }
    p->x14 = v;
    if (p->a > 0x6A)
        p->a = 0x6A;
    if (p->b > 0x6A)
        p->b = 0x6A;
    if (p->c > 0x6A)
        p->c = 0x6A;
}
