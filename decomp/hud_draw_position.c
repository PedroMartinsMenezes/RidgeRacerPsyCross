/* 0x8002037C: "POSITION nn" -- the race position as two big digits. */

void hud_draw_sprite(int x, int y, int digit, int colour);

void hud_draw_position(int pos)
{
    hud_draw_sprite(150, 16, pos / 10, 0x80);
    hud_draw_sprite(172, 16, pos % 10, 0x80);
}
