/* 0x8002FB5C: Menu: the button configuration screen (called through a pointer): left / right pick the type, digital pad 0..3 (D_8012D908) or NeGcon 0..7 (D_8012D8D0), turning the 3D controller half a turn (D_801E91E0 +- 0x800, eased by 15/16); confirm applies it (pad_config_apply) and goes to screen 0x11 (0x22 with the NeGcon's extra button), cancel restores the old types */
/* From rr-decomp src/fn/func_8002FB5C.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
extern u16 D_801D77D0, D_80173310, D_8007B1E8, D_8012CDD8, D_8012CDC0;
extern u16 D_801D35A8[];
extern u8 D_801D35A9;
extern s16 D_8012D908, D_8012D8D0, D_801D34F8;
extern s32 D_801E9190, D_801E9168, D_801E91E0, D_801D9050, D_8007B1B8, D_8007B1BC;
void menu_music_update(s32);
void SetDispMask(s32);
void sfx_start(s32);
void pad_config_apply(s32, s32);
void key_config_draw(void);
void controller_model_draw(s32);
void menu_background_draw(s32);
void key_config_menu(void)
{
    menu_music_update(1);
    if (D_801D77D0 == 0) {
        if (D_80173310++ == 2)
            SetDispMask(1);
        D_8007B1E8++;
        if (D_801D35A8[3] & 0x90) {
            D_8012D908 = D_8012CDD8;
            D_8012D8D0 = D_8012CDC0;
            sfx_start(0x24);
            D_801D34F8 = 0x11;
        }
        if (D_801D35A8[3] & 0x860) {
            pad_config_apply(D_8012D908, D_8012D8D0);
            sfx_start(0x2D);
            if (D_801D35A9 == 0x23) {
                D_801D34F8 = (D_801D35A8[3] & 0x800) ? 0x22 : 0x11;
            } else {
                D_801D34F8 = 0x11;
            }
        }
        if (D_801D35A8[3] & 0x8000) {
            if (D_801D35A9 == 0x23) {
                if (D_8012D8D0 > 0) {
                    D_8012D8D0--;
                    D_801E9190 = 0;
                    D_801E9168 = 30;
                    D_801E91E0 += 0x800;
                    sfx_start(0x21);
                }
            } else if (D_8012D908 > 0) {
                D_8012D908--;
                D_801E9190 = 0;
                D_801E9168 = 30;
                D_801E91E0 += 0x800;
                sfx_start(0x21);
            }
        }
        if (D_801D35A8[3] & 0x2000) {
            if (D_801D35A9 == 0x23) {
                if (D_8012D8D0 < 7) {
                    D_8012D8D0++;
                    D_801E9190 = 1;
                    D_801E9168 = 30;
                    D_801E91E0 -= 0x800;
                    sfx_start(0x2C);
                }
            } else if (D_8012D908 < 3) {
                D_8012D908++;
                D_801E9190 = 1;
                D_801E9168 = 30;
                D_801E91E0 -= 0x800;
                sfx_start(0x2C);
            }
        }
        if (D_801E9168 > 0) {
            D_801E9168--;
            D_801D9050 = ((u32)D_801E9168 >> 2) & 1;
        }
        D_801E91E0 = D_801E91E0 * 15 / 16;
    }
    key_config_draw();
    controller_model_draw(0);
    menu_background_draw(0xF4);
    D_8007B1B8 = D_8012D8D0;
    D_8007B1BC = D_801D35A9;
}
