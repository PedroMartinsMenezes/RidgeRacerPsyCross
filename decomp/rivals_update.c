/* 0x80025268: Rivals: each racing car (rivals: the car table at 0x801E9250, 0x114 bytes each; index 11 handled apart): route and lane, speed target, steering, movement on the track, jumps, contacts; then the race order against the player */
/* From rr-decomp src/fn/func_80025268.c (MIT License, Copyright (c) 2026 kazuyette;
 * decomp/LICENSE.rr-decomp). Names from symbols.toml. */
#include "common.h"
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct {
    s16 active; s16 _2; u8 _4[4]; s32 w8; s32 wC; VECTOR pos; VECTOR f20; u8 _30[8]; s32 w38; u8 _3c[4]; s32 w40;
    s16 h44; s16 _46; s32 w48; s32 w4C; s32 w50; u8 _54[4]; s32 w58; u8 _5c[4]; s32 w60; u8 _64[0x20];
    s32 w84; s32 w88; u8 _8c[0xE]; s16 h9A; s16 h9C; s16 h9E; u8 _a0[2]; s16 hA2; u8 _a4[0x18]; s32 wBC; s32 wC0; s32 wC4;
    u8 _c8[0x30]; s32 wF8; u8 _fc[0xC]; s32 w108; u8 _10c[8];
} Car;
extern Car D_801E9250[];
extern u8 *D_801733D8;
extern u8 D_8005A44C[];
extern s32 D_801E90E0;
extern s16 D_801D77B8, D_801D9060, D_8007C210, D_8007C250, D_8007C324, D_8012CFD0;
extern u16 D_801D7E58;
extern Car *D_801D35E0;
extern s32 D_8012CD80, D_8007C510;
void player_progress_update(void); void track_points_select(Car *); void rival_ahead_update(Car *, s32); void rival_near_update(Car *, s32);
void rival_route_select(Car *); void rival_grid_place(Car *, s32); void rival_track_lookahead(Car *); void rival_traffic_check(Car *, s32);
void rival_special_update(Car *); void rival_lane_update(Car *, s32); void rival_steer(Car *); void rival_speed_update(Car *, s32);
void rival_roll_update(Car *); void rival_move(Car *); void rival_spin_decay(Car *); void rival_jump_update(Car *);
void rival_bump_update(Car *); void track_locate(VECTOR *, VECTOR *, s32, s32 *, s32 *); void rival_lap_update(Car *, s32);
s32 rsin(s32); s32 rcos(s32); void rival_pass_sound_update(Car *); void rival_heading_blend(void *, s32);
s16 race_leader_compare(Car *, s16 *, s32 *, s32); s16 rival_order_vs_player(s32);
void rivals_update(void) {
    VECTOR pos;
    VECTOR f;
    s32 seg;
    s32 w4c;
    s16 best;
    s32 bd;
    u8 *sv1 = D_801733D8;
    s32 sv2 = D_801E90E0;
    Car *c;
    s16 i;
    s32 cnt, r, k, n, t;
    s16 sel;
    c = D_801E9250;
    cnt = 0;
    sel = -1;
    best = -1;
    D_801D35E0 = 0;
    if (D_801D77B8 == 0) bd = 0x20000;
    else if (D_801D77B8 == 1) bd = -1;
    player_progress_update();
    for (i = 0; i < 12; i++, c++) {
        track_points_select(c);
        if (c->active == 1) {
            if (i == 0 || i == 11) D_8007C250 = 1; else D_8007C250 = 0;
            if (D_801D77B8 == 0) {
                if ((((D_801E90E0 << 16) + c->w8) % (D_801E90E0 << 8) & ~0xFF) == 0x2700
                    && (((D_801E90E0 << 16) + c->w84) % (D_801E90E0 << 8) & ~0xFF) == 0x2800) c->h9C++;
            } else {
                t = 0x12900;
                if (D_801733D8 == D_8005A44C) t = 0xB900;
                if ((((D_801E90E0 << 16) + c->w8) % (D_801E90E0 << 8) & ~0xFF) == t
                    && (((D_801E90E0 << 16) + c->w84) % (D_801E90E0 << 8) & ~0xFF) == t - 0x100) c->h9C++;
            }
            if (D_801D9060 < 4) rival_ahead_update(c, i);
            if (D_8007C210 != 4) rival_near_update(c, i);
            if (c->w58 == 1) {
                rival_route_select(c);
                if (c->h9A == -3 && i != 11) rival_grid_place(c, i);
                rival_track_lookahead(c);
                k = i;
                rival_traffic_check(c, k);
                if (k == 11) rival_special_update(c);
                rival_lane_update(c, k);
                rival_steer(c);
                if (D_801D9060 >= 2) rival_speed_update(c, k);
                rival_roll_update(c);
                rival_move(c);
                if (c->h44 == 0) {
                    if (c->wBC) rival_spin_decay(c);
                    rival_jump_update(c);
                } else if (c->h44 == 1) {
                    rival_bump_update(c);
                    if (c->h9A != -3) {
                        pos.vx = c->w48 / 256 + c->pos.vx;
                        pos.vz = c->w50 / 256 + c->pos.vz;
                        pos.vy = c->w4C / 256 / 8 + c->pos.vy;
                        f.vy = c->f20.vy + c->wBC;
                    } else {
                        pos.vx = c->pos.vx;
                        pos.vz = c->pos.vz;
                        f.vy = c->f20.vy;
                    }
                    c->w48 = c->w48 * 3 / 4;
                    c->w4C = c->w4C * 3 / 4;
                    c->w50 = c->w50 * 3 / 4;
                    track_locate(&pos, &f, c->w84, &seg, &w4c);
                    if (D_801D77B8 == 0) {
                        if (w4c > D_8012CD80 || w4c < D_8007C510) {
                            rival_lap_update(c, w4c);
                            r = c->w60;
                        } else {
                            r = c->wC0;
                        }
                    } else if (D_801D77B8 == 1) {
                        if (w4c > D_8007C510 || w4c < D_8012CD80) {
                            rival_lap_update(c, w4c);
                            r = c->w60;
                        } else {
                            r = c->wC0;
                        }
                    }
                    pos.vx += rcos(f.vy) * r / 2048;
                    pos.vz -= rsin(f.vy) * r / 2048;
                    c->pos = pos;
                    c->pos.vy -= 12;
                    c->w40 = c->pos.vy;
                    c->f20 = f;
                    c->f20.vz = 0;
                    c->w38 = (c->w38 + c->w88) & 0xFFF;
                    if (c->w88 > 800) c->w38 |= 0x1000;
                }
                if (D_801D9060 < 4) rival_pass_sound_update(c);
            } else if (c->w58 == 0) {
                if (D_801D9060 < 2) {
                    c->w88 = 0;
                } else {
                    c->hA2 = 0;
                    if (c->w88 < c->wF8 * 8 / 10) c->w88 += c->w108;
                }
                if (c->h9A == -3) rival_grid_place(c, i);
                rival_track_lookahead(c);
                rival_traffic_check(c, i);
                rival_heading_blend(&c->w58, (u8)c->w8);
                c->pos.vx += rsin(c->wC4) * c->w88 / 256 / 256;
                c->pos.vz += rcos(c->wC4) * c->w88 / 256 / 256;
                track_locate(&c->pos, &c->f20, c->w84, &seg, &w4c);
                n = ((D_801E90E0 << 16) + seg) % (D_801E90E0 << 8);
                c->f20.vy = c->wC4;
                c->w84 = c->w8;
                c->wC = w4c;
                c->w8 = n;
            } else {
                c->h9E = 0;
            }
            if (D_801D9060 < 4) {
                if (c->h9E == 1) cnt++;
                if (race_leader_compare(c, &best, &bd, i) == 1) sel = i;
            }
        } else {
            c->h44 = 0;
            c->w50 = 0;
            c->w4C = 0;
            c->w48 = 0;
            c->h9E = 0;
        }
        if (c->hA2 == -2) D_801D35E0 = c;
    }
    if (D_801D9060 < 4) {
        D_8007C324 = D_801D7E58 - cnt;
        D_8012CFD0 = rival_order_vs_player(sel);
    }
    D_801733D8 = sv1;
    D_801E90E0 = sv2;
}
