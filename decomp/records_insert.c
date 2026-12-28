/* 0x8003B960: Records: puts the race time D_801D77C8 with the entered name (D_801D7770) and the car D_8007C25A into the 6-entry table D_8007C488 (12 bytes each), shifting the slower ones down */
/* From rr-decomp src/fn/func_8003B960.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef struct { u8 name[4]; s32 time; s32 car; } Rec;
extern Rec D_8007C488[6];
extern s32 D_801D77C8;
extern u8 D_801D7770[];
extern u8 *D_80077300;
extern s16 D_8007C25A;
void records_insert(void)
{
    s32 i, j;
    for (i = 0; i < 6; i++)
        if (D_801D77C8 < D_8007C488[i].time)
            break;
    for (j = 5; j > i; j--)
        D_8007C488[j] = D_8007C488[j - 1];
    D_8007C488[i].time = D_801D77C8;
    for (j = 0; j < 3; j++)
        D_8007C488[i].name[j] = D_80077300[D_801D7770[j] - 0x41];
    D_8007C488[i].car = D_8007C25A;
}
