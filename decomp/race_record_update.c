/* 0x8002B024: Race (guessed: replay record): from trigger track positions (0x801D7760) records the player and the rival 0x801E9250 each frame, up to 1800 frames (race_record_frame) */
/* From rr-decomp src/fn/func_8002B024.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 a, b; } E2;
typedef struct { u8 b[0x114]; } Car;
extern s16 D_8007C32C; extern s32 D_8007C338, D_801D34E8, D_8007C260, D_801E90E0, D_80173470, D_801D7E68, D_801D77F0;
extern E2 *D_801D7760; extern u8 D_8007C258[]; extern Car D_801E9250[];
void race_record_frame(s32, void *, Car *);
void race_record_update(void) {
    s32 x;
    E2 *e;
    if ((D_8007C32C == 2 && D_8007C338 < 150) || D_8007C32C == 1) {
        if (D_801D34E8 < 2) {
            x = ((D_8007C260 + (D_801E90E0 << 16)) % (D_801E90E0 << 8)) & ~0xFF;
            e = &D_801D7760[D_80173470];
            if (e->a == x) {
                D_80173470++;
                D_801D34E8 = 1;
                D_801D7E68 = e->b;
            }
        }
        if (D_801D34E8 == 1) {
            race_record_frame(D_801D77F0, D_8007C258, D_801E9250);
            if (++D_801D77F0 == 1800) D_801D34E8 = 2;
            if (--D_801D7E68 == 0) D_801D34E8 = 0;
        }
    }
}
