/* 0x8003F164: Sound: (loop, sfx id, immediate) starts the loop with sfx_start when it has volume, stops it (sfx_stop, voice -1) at volume 0 or while D_801D77D0, else applies volume and pitch */
#include "rr.h"

typedef struct {
    short voice;    /* -1 = not playing */
    short volume;
    short pitch;
} SoundLoop;

short sfx_start();
int sfx_stop();
int sfx_set_pitch();
int sfx_set_volume();
extern int D_80173360;
extern u_short D_801D77D0;

void sound_loop_keyed(SoundLoop *loop, int sfx, int immediate) {
    short voice;
    short vol;
    int wait;

    if ((D_801D77D0 != 0) || (loop->volume == 0)) {
        voice = loop->voice;
        if (voice >= 0) {
            sfx_stop(voice);
            loop->voice = -1;
            if (immediate == 0) {
                D_80173360 = 4;
            }
        }
    } else if (loop->voice < 0) {
        if (immediate != 0) {
            loop->voice = sfx_start(sfx);
        } else {
            wait = D_80173360 - 1;
            D_80173360 = wait;
            if (wait == 0) {
                loop->voice = sfx_start(sfx);
            }
        }
        if (loop->voice >= 0) {
            goto block_11;
        }
    } else {
block_11:
        vol = loop->volume;
        sfx_set_volume(loop->voice, vol, vol);
        sfx_set_pitch(loop->voice, loop->pitch);
    }
}
