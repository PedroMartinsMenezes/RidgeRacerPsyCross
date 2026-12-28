/* 0x8002AD68: Replay: the race recording's start: counters cleared, D_801D77C0 = 1 (a recording exists for replay_demo_init), the trigger positions table D_801D7760 for race_record_update by course and extended flag (D_80074108 / 128 / 158 / 188), D_80173478 = the course; race_init (not from screen 0x19) */
/* From rr-decomp src/fn/func_8002AD68.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
#include "m2c_macros.h"
extern M2C_UNK D_80074108;
extern M2C_UNK D_80074128;
extern M2C_UNK D_80074158;
extern M2C_UNK D_80074188;
extern s16 D_8007C210;
extern s16 D_801733B8;
extern s32 D_80173470;
extern s32 D_80173478;
extern s32 D_801734B0;
extern s32 D_801D34E8;
extern M2C_UNK *D_801D7760;
extern s16 D_801D77C0;
extern s32 D_801D77F0;

void race_record_init(void) {
    M2C_UNK *var_v1;

    D_80173470 = 0;
    D_801D77F0 = 0;
    D_801D34E8 = 0;
    D_801D77C0 = 1;
    if (D_801733B8 != 0) {
        var_v1 = &D_80074188;
        if (D_8007C210 < 3)
            var_v1 = &D_80074158;
        D_801D7760 = var_v1;
    } else {
        var_v1 = &D_80074128;
        if (D_8007C210 < 3)
            var_v1 = &D_80074108;
        D_801D7760 = var_v1;
    }
    D_801734B0 = 0;
    D_80173478 = (s32) D_8007C210;
}
