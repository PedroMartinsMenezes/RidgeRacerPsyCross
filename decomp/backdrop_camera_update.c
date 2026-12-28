/* 0x800262B0: Menu: the camera of the menu backdrop (also title_screen_update): with a debug button combination held (D_801D35AA & 9 and & 6) the pad turns the angles D_800771A0 and the distance D_80074064 (0x300..0xC00) and a button toggles D_8012CD78; then RotMatrix(angles) into 0x801E91F0, TransMatrix, SetRotMatrix, SetTransMatrix */
/* From rr-decomp src/fn/func_800262B0.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef int s32;
typedef short s16;
typedef unsigned short u16;
extern u16 D_801D35A8[];
extern s16 D_800771A0[];
extern s32 D_8007405C[];
extern s32 D_8012CD78;
extern s32 D_801E91F0[];
void RotMatrix(s16 *, s32 *);
void TransMatrix(s32 *, s32 *);
void SetRotMatrix(s32 *);
void SetTransMatrix(s32 *);
void backdrop_camera_update(void)
{
    u16 b = D_801D35A8[1];
    if ((b & 9) && (b & 6)) {
        if (b & 0x80)
            D_800771A0[2] += 16;
        if (b & 0x20)
            D_800771A0[2] -= 16;
        if (b & 0x8000)
            D_800771A0[1] += 16;
        if (b & 0x2000)
            D_800771A0[1] -= 16;
        if (b & 0x1000)
            D_800771A0[0] -= 16;
        if (b & 0x4000)
            D_800771A0[0] += 16;
        if (b & 0x40)
            D_8007405C[2] -= 16;
        if (b & 0x10)
            D_8007405C[2] += 16;
        if (D_8007405C[2] > 0xC00)
            D_8007405C[2] = 0xC00;
        if (D_8007405C[2] < 0x300)
            D_8007405C[2] = 0x300;
        if (D_801D35A8[3] & 0x800)
            D_8012CD78 = !D_8012CD78;
        D_801D35A8[3] &= ~0x860;
    }
    RotMatrix(D_800771A0, D_801E91F0);
    TransMatrix(D_801E91F0, D_8007405C);
    SetRotMatrix(D_801E91F0);
    SetTransMatrix(D_801E91F0);
}
