#include "common.h"

s32 streamReleaseEntry();
extern int gOrderState[];

/* Releases the nine entry handles stored in the gOrderState table at 0x87F8. */
/* Releases the nine stream handles stored in the order-slot table of gOrderState. */ void releaseOrderSlotHandles(void)
{
    u8 slot;

    for (slot = 0; slot < 9; slot++) {
        streamReleaseEntry(*(s32 *)((char *)gOrderState + 0x87F8 + slot * 4));
    }
}
