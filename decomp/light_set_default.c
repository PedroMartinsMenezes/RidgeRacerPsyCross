/* 0x8001315C: Render: SetColorMatrix(0x8012D090), the default colours */
#include "rr.h"

int SetColorMatrix();
extern int D_8012D090;

void light_set_default(void) {
    SetColorMatrix(&D_8012D090);
}
