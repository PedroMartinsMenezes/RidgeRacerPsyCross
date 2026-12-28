/* 0x8003BB88: Screen 0xE: the name entry: left / right turn the letter wheel (sfx 0x21 / 0x2C), confirm takes a letter (the 40th = END), cancel removes one; then records_insert and screen 0xF; name_entry_wheel_draw, name_entry_backdrop_draw */
/* From rr-decomp src/fn/func_8003BB88.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
extern u16 D_80173310, D_801D77D0, D_801D35AA, D_801D35AE;
extern s32 D_80173138, D_801D35D8, D_8012CF60;
extern u8 D_801D7770[];
extern s16 D_801D34F8;
void SetDispMask(s32);
void sfx_start(s32);
void cd_music_set_fade(s32);
void records_insert(void);
void name_entry_wheel_draw(void);
void name_entry_backdrop_draw(void);
void name_entry_update(void)
{
    s32 old, cur, up, dn;
    if (D_80173310 == 2)
        SetDispMask(1);
    if (D_801D77D0 == 0) {
        D_80173310++;
        if (D_80173138 == 0) {
            old = ((D_801D35D8 + 0x80) / 256 + 19) % 40;
            dn = D_801D35AA;
            up = dn & 0x8000;
            dn &= 0x2000;
            if (up)
                D_801D35D8 -= 0x20;
            if (dn)
                D_801D35D8 += 0x20;
            D_801D35D8 = (D_801D35D8 + 0x2800) % 0x2800;
            cur = ((D_801D35D8 + 0x80) / 256 + 19) % 40;
            if (cur != old) {
                if (up)
                    sfx_start(0x21);
                else if (dn)
                    sfx_start(0x2C);
            }
            if (D_801D35AE & 0x860) {
                sfx_start(0x2D);
                if (cur == 39) {
                    D_80173138 = 1;
                    cd_music_set_fade(-1);
                } else {
                    D_801D7770[D_8012CF60++] = cur + 'A';
                    if (D_8012CF60 == 3)
                        D_80173138 = 1;
                }
            }
            if ((D_801D35AE & 0x90) && D_8012CF60 > 0) {
                D_8012CF60--;
                sfx_start(0x24);
            }
        } else if (++D_80173138 == 91) {
            records_insert();
            D_801D34F8 = 15;
            cd_music_set_fade(-1);
        }
    }
    name_entry_wheel_draw();
    name_entry_backdrop_draw();
}
