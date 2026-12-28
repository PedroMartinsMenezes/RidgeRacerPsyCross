/* 0x80037C74: Scenery texture banks: (n) the VRAM rows from y 256 into RAM bank n in 8 strips of 32 rows, with loading frames (disc_load_game_files after TEX1 / TEX2) */
/* From rr-decomp src/fn/func_80037C74.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s16 x, y, w, h; } RECT;
extern RECT D_80077294; extern u8 D_801734E0[][8][0x6000];
void loading_frame_draw(void); void loading_frame_flip(void); s32 VSync(s32); void StoreImage(RECT *, void *); void DrawSync(s32);
void tex_bank_store(s32 a) {
 s32 i; loading_frame_draw(); for (i = 0; i < 8; i++) { if (VSync(1) >= 200) { loading_frame_flip(); loading_frame_draw(); } D_80077294.y = 0x100 + i * 0x20; StoreImage(&D_80077294, D_801734E0[a][i]); DrawSync(0); }
 loading_frame_flip();
}
