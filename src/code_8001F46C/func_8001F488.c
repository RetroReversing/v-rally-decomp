#include "common.h"

extern char gOrderState[];

/* Copies order fields from src (+0x90 and +0xDC) into gOrderState and marks the third byte 0xFF. */
void copyOrderStateFields(char *src) {
    *(u8 *)(gOrderState + 0x18B4) = *(s32 *)(src + 0x90);
    {
        s32 field;

        field = *(s32 *)(src + 0xDC);
        *(u8 *)(gOrderState + 0x18B6) = 0xFF;
        *(u8 *)(gOrderState + 0x18B5) = field;
    }
}
