/* 0x80031840: Memory card: builds the header (card_header_make) and the data (card_data_pack) and writes both blocks to the file */
#include "rr.h"

int close();
int card_header_make();
int card_data_pack();
int open();
int write();
extern int D_800105D4;

int card_file_write(int arg0, int arg1, int arg2, int arg3, int arg4) {
    int temp_v0;

    card_header_make(arg1, &D_800105D4, 0x119, 0x590, 0x100);
    card_data_pack(arg3);
    temp_v0 = open(arg0, 2);
    if (temp_v0 >= 0) {
        if ((write(temp_v0, arg1, arg2) == arg2) && (write(temp_v0, arg3, arg4) == arg4)) {
            close(temp_v0);
            return 1;
        }
        /* Duplicate return node #5. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
