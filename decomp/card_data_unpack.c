/* 0x80031668: Memory card: a save's data into the game: options at 0x8007C488 and the record tables (0x8012CD38, ...) */
/* From rr-decomp src/fn/func_80031668.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 a, b, c; } E3;
typedef struct { E3 e[6]; s32 a[2][2][4]; s32 b[2][2][4]; s16 h[16]; } Save;
extern E3 D_8007C488[]; extern s32 D_8012CD38[2][2][4], D_801D7628[2][2][4];
extern s16 D_801733C0;
extern s16 D_8012D908;
extern s16 D_8012D8D0;
extern s16 D_801D7808;
extern s16 D_8012CFF8[];
extern s16 D_8012CFFA[];
extern s16 D_8012CFFC[];
extern s16 D_8012D0B0;
extern s16 D_801733D0;
extern s16 D_801733B8;
extern s16 D_8007C210;
extern s16 D_8007C2D8[];
extern s16 D_8007C25A[];
extern s16 D_801D34E0;
extern s16 D_801D35C8;
extern s16 D_801D77D8;
void pad_config_apply(s32, s32);
void card_data_unpack(Save *sv) {
    E3 *d = D_8007C488, *s = sv->e;
    s32 k, n, i, j;
    for (n = 0; n < 18; n += 3) { *d = *s; d++; s++; }
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 2; i++) {
            for (k = 0; k < 4; k++) D_8012CD38[j][i][k] = sv->a[j][i][k];
            for (k = 0; k < 4; k++) D_801D7628[j][i][k] = sv->b[j][i][k];
        }
    }
    D_801733C0 = sv->h[0];
    D_8012D908 = sv->h[1];
    D_8012D8D0 = sv->h[2];
    D_801D7808 = sv->h[3];
    D_8012CFF8[0] = sv->h[4];
    D_8012CFFA[0] = sv->h[5];
    D_8012CFFC[0] = sv->h[6];
    D_8012D0B0 = sv->h[7];
    D_801733D0 = sv->h[8];
    D_801733B8 = sv->h[9];
    D_8007C210 = sv->h[10];
    D_8007C2D8[0] = sv->h[11];
    D_8007C25A[0] = sv->h[12];
    D_801D34E0 = sv->h[13];
    D_801D35C8 = sv->h[14];
    D_801D77D8 = sv->h[15];
    pad_config_apply(D_8012D908, D_8012D8D0);
}
