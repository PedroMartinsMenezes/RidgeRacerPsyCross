/* 0x8001F098: Rendering: the lighting of the race setup menu's car: SetColorMatrix(D_800730E4), SetLightMatrix(D_80073104), back colour (32, 32, 32), far colour (0, 0, 0), SetFogFar(20000, 320) */
#include "rr.h"

int SetColorMatrix();
int SetLightMatrix();
int SetBackColor();
int SetFarColor();
int SetFogFar();
extern int D_800730E4;
extern int D_80073104;

void race_setup_lights(void) {
    SetColorMatrix(&D_800730E4);
    SetLightMatrix(&D_80073104);
    SetBackColor(0x20, 0x20, 0x20);
    SetFarColor(0, 0, 0);
    SetFogFar(0x4E20, 0x140);
}
