#include "common.h"

/* Picks the next mode word for obj's mode record (+0x4C). Does nothing unless the record at
 * obj+0x70 has a status (+0x28) other than -1. Mode 0x18 is used when the record at obj+0x6C
 * has a level of at least 2 and the value behind obj+0x48 is not 5. Otherwise mode 0x10. */
void objPickModeWord(void *obj)
{
    if (*(s32 *)(*(u8 **)((u8 *)obj + 0x70) + 0x28) != -1) {
        if (((u32) *(u32 *)(*(u8 **)((u8 *)obj + 0x6C) + 8) >= 2U) && (**(s32 **)((u8 *)obj + 0x48) != 5)) {
            *(s32 *)(*(u8 **)((u8 *)obj + 0x4C) + 0x14) = 0x18;
            return;
        }
        *(s32 *)(*(u8 **)((u8 *)obj + 0x4C) + 0x14) = 0x10;
    }
}
