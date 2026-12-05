#include "common.h"

/* Rolls a two-block parameter history in an object: the current block (+0x10..+0x1B)
 * is copied to the previous block (+0x20..+0x2B). Mode 0 also loads the next current
 * block from the staging bytes at +0x00..+0x0B and clears the flag at +0x1C. */
void objRollParamHistory(u8 *obj, s32 modeArg)
{
    s32 mode;

    mode = modeArg & 0xFF;
    switch (mode) {
    case 0:
        *(s8 *)(obj + 0x2C) = 0;
        *(s8 *)(obj + 0x1C) = 0;
        *(u8 *)(obj + 0x26) = *(u8 *)(obj + 0x16);
        *(u8 *)(obj + 0x27) = *(u8 *)(obj + 0x17);
        *(u8 *)(obj + 0x28) = *(u8 *)(obj + 0x18);
        *(s32 *)(obj + 0x20) = *(s32 *)(obj + 0x10);
        *(u8 *)(obj + 0x24) = *(u8 *)(obj + 0x14);
        *(u8 *)(obj + 0x2A) = *(u8 *)(obj + 0x1A);
        *(u8 *)(obj + 0x2B) = *(u8 *)(obj + 0x1B);
        *(u8 *)(obj + 0x16) = *(u8 *)(obj + 6);
        *(u8 *)(obj + 0x17) = *(u8 *)(obj + 7);
        *(u8 *)(obj + 0x18) = *(u8 *)(obj + 8);
        *(s32 *)(obj + 0x10) = *(s32 *)(obj + 0);
        *(u8 *)(obj + 0x14) = *(u8 *)(obj + 4);
        *(u8 *)(obj + 0x1A) = *(u8 *)(obj + 0xA);
        *(u8 *)(obj + 0x1B) = *(u8 *)(obj + 0xB);
        return;
    case 1:
        *(s8 *)(obj + 0x2C) = 0;
        *(u8 *)(obj + 0x26) = *(u8 *)(obj + 0x16);
        *(u8 *)(obj + 0x27) = *(u8 *)(obj + 0x17);
        *(u8 *)(obj + 0x28) = *(u8 *)(obj + 0x18);
        *(s32 *)(obj + 0x20) = *(s32 *)(obj + 0x10);
        *(u8 *)(obj + 0x24) = *(u8 *)(obj + 0x14);
        *(u8 *)(obj + 0x2A) = *(u8 *)(obj + 0x1A);
        *(u8 *)(obj + 0x2B) = *(u8 *)(obj + 0x1B);
        return;
    }
}
