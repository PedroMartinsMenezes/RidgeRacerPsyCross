/* 0x800140A4: Race: the checkpoint at track position D_801734B8 (crossing back counts in +0xD8): time extended by the course table 0x8005E910 */
/* From rr-decomp src/fn/func_800140A4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef struct { s16 bonus; s16 pad[5]; } Crs;
typedef struct { s32 pad[2]; s32 pos; u8 pad2[0xC4]; s32 prev; s32 pad3; s16 cnt; } Car;
extern s32 D_801E90E0;
extern s32 D_801734B8;
extern s16 D_8007C210;
extern Crs D_8005E910[];
extern s16 D_8012CF58;
extern s32 D_8012CD20;
#define SEC(x) ((((D_801E90E0 << 16) + (x)) % (D_801E90E0 << 8)) & ~0xFF)
void checkpoint_a_check(Car *p)
{
    s32 pad;
    if (SEC(p->pos) == D_801734B8 && SEC(p->prev) == D_801734B8 + 0x100) {
        if (p->cnt > 0) {
            p->cnt--;
        } else {
            D_8012CF58 = 150;
            D_8012CD20 += D_8005E910[D_8007C210 - 1].bonus * 30;
        }
    } else if (SEC(p->pos) == D_801734B8 + 0x100 && SEC(p->prev) == D_801734B8) {
        p->cnt++;
    }
}
