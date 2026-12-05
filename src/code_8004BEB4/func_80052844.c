#include "common.h"

extern u8 gOrderState[];

/* Zeroes the 4-column by 5-row order table at gOrderState+0x7EC8 (rows 0x10 bytes apart). */
void clearOrderStateTable(void)
{
    u8 i;
    u8 j;
    u32 off;
    u32 row;
    u32 base;

    base = (u32)(gOrderState + 0x7DB0);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            off = j << 4;
            row = off + base;
            row = row + 0x118;
            *(s32 *)(row + i * 4) = 0;
        }
    }
}
