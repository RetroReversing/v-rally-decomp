#include "common.h"

/* Fills the header block of a record at state+0x24 (counter, timestamp and a link) and the
 * eight-slot table at state+0x7C from the source object (`src`, +0x174 for each table entry).
 * The table is cleared first, then one entry is copied per count at src+0x128. */
/* Fills the header of the state's record (counter, stamp, link) and its eight-slot table from the source object; the table is cleared first, then one entry is copied per count. */ void stateCopySnapshot(void *srcObj, void *state)
{
    s32 *slots;
    s32 *slotCursor;
    s32 i;
    s32 *outPtr;
    s32 *record;
    s32 srcValue;

    record = *(s32 **)((u8 *)state + 0x24);
    srcValue = *(s32 *)((u8 *)srcObj + 0x90);
    slots = *(s32 **)((u8 *)state + 0x7C);
    record[1] = srcValue;
    *(s32 *)(*(u8 **)((u8 *)state + 0x24)) = *(s32 *)(*(u8 **)((u8 *)state + 0x24) + 4) + 1;
    *(s32 *)(*(u8 **)((u8 *)state + 0x24) + 0xC) = *(s32 *)((u8 *)srcObj + 0xDC);
    slots[8] = *(s32 *)((u8 *)srcObj + 0x128);
    slotCursor = slots + 7;
    for (i = 7; i >= 0; i--) {
        *slotCursor-- = 0;
    }
    i = 0;
    if (slots[8] >= 0) {
        outPtr = slots;
        do {
            *outPtr++ = *(s32 *)((u8 *)srcObj + 0x174);
            srcObj = (u8 *)srcObj + 0x4C;
            i++;
        } while (slots[8] >= i);
    }
}
