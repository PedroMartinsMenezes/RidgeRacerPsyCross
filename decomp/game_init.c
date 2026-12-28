/* 0x800121F4: Boot: once from game_main: graphics off, pad_init, memory card (InitCARD / StartCARD / _bu_init), sound_load, the option / record / cheat defaults (pad_config_apply_saved, cheats_reset, records_init_defaults), replay_load_builtin, view_clip_init, obj_draw_setup(5), course 1 */
/* From rr-decomp src/fn/func_800121F4.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"

extern s16 D_8007C210;      /* the course */
extern s16 D_8007C25A;      /* the player car's model */
extern s16 D_8007C2D8;
extern s32 D_8012CD78;
extern s16 D_8012CFF8;      /* NeGcon I, II, L centres */
extern s16 D_8012CFFA;
extern s16 D_8012CFFC;
extern s32 D_8012D088;      /* mirrored */
extern s16 D_8012D0B0;      /* NeGcon twist setting */
extern s16 D_8012D8D0;
extern s16 D_8012D908;
extern s16 D_80173390;
extern s16 D_80173398;      /* track viewer fly mode */
extern s16 D_801733B8;      /* reversed course */
extern s16 D_801733C0;      /* course clear bits */
extern s16 D_801D34E0;
extern s16 D_801D35D0;
extern s16 D_801D77D8;      /* the black car unlocked */
extern s16 D_801D7808;      /* NeGcon twist centre */
extern s16 D_801E91A0;
void InitCARD(s32 val);
void StartCARD(void);
void _bu_init(void);
void view_clip_init(void);
void replay_load_builtin(void);
void pad_config_apply_saved(void);
void pad_init(void);
void cheats_reset(void);
void sound_load(void);
void obj_draw_setup(s32 detail);
void records_init_defaults(void);
void ResetGraph(s32 mode);
void SetGraphDebug(s32 level);
void SetDispMask(s32 mask);
void psyq_8004D8C4(void);

#define SCRATCH_U8(off)  (*GADDR(u8 *, 0x1F800000 + (off)))

/* boot, once: graphics, pads, memory card, sound, the defaults, the object renderers' colours */
void game_init(void) {
    ResetGraph(0);
    SetGraphDebug(0);
    SetDispMask(0);
    pad_init();
    InitCARD(1);
    StartCARD();
    _bu_init();
    psyq_8004D8C4();
    sound_load();
    D_801733C0 = 0;
    D_8012D908 = 0;
    D_8012D8D0 = 0;
    D_801D7808 = 0;
    D_8012CFF8 = 0;
    D_8012CFFA = 0;
    D_8012CFFC = 0;
    D_8012D0B0 = 0;
    D_8012D088 = 0;
    D_80173398 = 1;
    D_80173390 = 0;
    D_801E91A0 = 0;
    D_8012CD78 = 0;
    pad_config_apply_saved();
    cheats_reset();
    records_init_defaults();
    replay_load_builtin();
    view_clip_init();
    SCRATCH_U8(0x22) = 0xFF;        /* colour 1 */
    SCRATCH_U8(0x21) = 0xFF;
    SCRATCH_U8(0x20) = 0xFF;
    SCRATCH_U8(0x26) = 0x80;        /* colour 2 */
    SCRATCH_U8(0x25) = 0x80;
    SCRATCH_U8(0x24) = 0x80;
    obj_draw_setup(5);
    D_8007C210 = 1;
    D_801733B8 = 0;
    D_8007C2D8 = 0;
    D_8007C25A = 0;
    D_801D34E0 = 0;
    D_801D77D8 = 0;
    D_801D35D0 = 0;
}
