/* 0x80021DB4: Track: the usable lane limits D_8007C510 / D_8012CD80 from the track point's half-widths */
/* From rr-decomp src/fn/func_80021DB4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef struct { u8 pad[0xE]; s16 l, r; s16 pad2; } Seg;
typedef struct { s32 pad[12]; s32 spd; } Car;
extern s32 D_801E90E0;
extern Seg *D_801733D8;
extern s16 D_801D77B8;
extern s32 D_8007C510;
extern s32 D_8012CD80;
void track_lane_limits(Car *c, s32 pos)
{
    Seg *s;
    s32 off = 0;
    s = &D_801733D8[((pos >> 8) + D_801E90E0 * 256) % D_801E90E0];
    if (D_801D77B8 == 0) {
        if (c->spd > 0x280) {
            if (s->l + s->r < 0x2000)
                off = 20;
            else
                off = 10;
        }
        D_8007C510 = off - s->l / 34;
        D_8012CD80 = s->r / 34 - off;
    } else if (D_801D77B8 == 1) {
        if (c->spd > 0x280) {
            if (s->l + s->r < 0x2000)
                off = -20;
            else
                off = -10;
        }
        D_8007C510 = s->r / 34 + off;
        D_8012CD80 = -(s->l / 34) - off;
    }
}
