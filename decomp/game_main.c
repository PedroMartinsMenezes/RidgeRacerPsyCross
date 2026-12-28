/* 0x80012360: Boot: the game's main (called by __SN_ENTRY_POINT): SetMem(2), CdInit, game_init, game_load_data, cd_audio_init, menu_music_reset, screen 2; then the main loop, one game frame a turn: the drawing buffer (D_8012CF68), ClearOTag, cd_music_update, sfx_delayed_update, the screen handler from the table 0x80070EA4 (D_801D34F8), tex_swap_step, the 30 fps wait on VSync(1) (D_8012CDB8 * 240 / 256 hblanks), input_update, PutDrawEnv / PutDispEnv / DrawOTag */
/* Hand-written (no rr-decomp counterpart). */
#include "common.h"

typedef void (*ScreenFn)(void);
typedef struct {
    u8 draw[0x5C];              /* DRAWENV */
    u8 disp[0x70 - 0x5C];       /* DISPENV */
    u8 ot[0xB6C - 0x70];        /* the ordering table (0x2C0 entries) */
    u8 hud_ot[4];               /* its last entry: the HUD's */
    u8 prims[0x22BF4 - 0xB70];  /* the primitive area */
} FrameBuf;

extern GFN(ScreenFn) D_80070EA4[];  /* one handler per screen */
extern u16       D_8007B1E0;        /* frame counter */
extern u16       D_8012CDB8;        /* the frame's length: 256 = 240 hblanks (2 VBlanks) */
extern FrameBuf *D_8012CF68;        /* the buffer drawn into */
extern FrameBuf  D_8012D950[2];
extern u16       D_801D34F8;        /* the game screen */
extern s32       D_801D7768;        /* the buffer drawn into (0 / 1) */
void __main(void);
void SetMem(s32 mb);
void CdInit(void);
void ExitCriticalSection(void);
void game_init(void);
void game_load_data(void);
void ResetGraph(s32 mode);
void sfx_keyoff_all(void);
void cd_audio_init(void);
void cd_music_update(void);
void menu_music_reset(void);
void ClearOTag(void *ot, s32 n);
void sfx_delayed_update(void);
void DrawSync(s32 mode);
void tex_swap_step(void);
s32  VSync(s32 mode);
void input_update(void);
void PutDrawEnv(void *env);
void PutDispEnv(void *env);
void DrawOTag(void *ot);

#define SCRATCH_OT      (*GADDR(GPTR(u8) *, 0x1F800038))   /* the renderers' ordering table */
#define SCRATCH_CURSOR  (*GADDR(GPTR(u8) *, 0x1F800000))   /* next free primitive */

void game_main(void) {
    s32 i;
    FrameBuf *fb;

    __main();
    SetMem(2);
    CdInit();
    ExitCriticalSection();
    game_init();
    game_load_data();
    ResetGraph(3);
    sfx_keyoff_all();
    cd_audio_init();
    cd_music_update();
    menu_music_reset();
    D_8012CDB8 = 0x80;
    D_801D34F8 = 2;                     /* title_screen_init */
    D_8007B1E0 = 0;
    for (;;) {
        i = D_8007B1E0 & 1;
        D_801D7768 = i;
        D_8012CF68 = fb = &D_8012D950[i];
        SCRATCH_OT = fb->hud_ot;
        SCRATCH_CURSOR = fb->prims;
        ClearOTag(fb->ot, 0x2C0);
        cd_music_update();
        sfx_delayed_update();
        GCALL(D_80070EA4[D_801D34F8])();
        DrawSync(0);
        tex_swap_step();
        while (VSync(1) < D_8012CDB8 * 240 / 256) {
        }
        VSync(0);
        input_update();
        PutDrawEnv(D_8012CF68->draw);
        PutDispEnv(D_8012CF68->disp);
        DrawOTag(D_8012CF68->ot);
        D_8007B1E0++;
    }
}
