#include "common.h"

/* Sets the three parameter bytes of entry `index` in the table at owner+0x70 and clears
 * the entry's pending flag (bit 0 of its u16 flags at +6), only when that flag was set. */
void setEntryParamsIfPending(void *owner, s32 index, s8 param0, s8 param1, u8 param2) {
    s32 offset;
    u16 flags;
    void *entry;

    offset = (index & 0xFFFF) * 0x10;
    entry = (u8 *) (offset + *(s32 *) ((u8 *) owner + 0x70));
    flags = *(u16 *) ((u8 *) entry + 6);
    if (flags & 1) {
        *(u16 *) ((u8 *) entry + 6) = (u16) (flags & 0xFFFE);
        *(s8 *) ((u8 *) (offset + *(s32 *) ((u8 *) owner + 0x70)) + 0xC) = param0;
        *(s8 *) ((u8 *) (offset + *(s32 *) ((u8 *) owner + 0x70)) + 0xD) = param1;
        *(u8 *) ((u8 *) (offset + *(s32 *) ((u8 *) owner + 0x70)) + 0xE) = param2;
    }
}
