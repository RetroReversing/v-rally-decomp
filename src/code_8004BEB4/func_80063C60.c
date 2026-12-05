#include "common.h"

typedef struct {
    u8 pad0[0x14];
    u16 count;
    u8 pad16[0x2C4 - 0x16];
} Obj;
typedef struct {
    u8 pad0[0x20];
    u16 id;
    s16 cur;
} St;
extern u8 D_800C352C[];
extern St *gRecords;
extern Obj *gRoomTable;
void selectSetActiveSub(s32, u16);

/* Walks the active-bit table D_800C352C backwards from the saved bit index in gRecords[0x23]
 * and across the entries. Selects the first set bit found, stores it as the current slot, and
 * calls selectSetActiveSub with it. Always returns 0. */
s32 selectFindActiveBit(s32 slot)
{
    St *entry;
    s8 foundBit = -1;
    s8 bitIndex;
    s8 tryCount;
    s32 bitMask;
    u16 entryId;
    Obj *rooms = gRoomTable;

    bitIndex = ((u8 *)gRecords)[0x23];
    tryCount = 0;
    if (rooms[gRecords->id].count - 1 > 0) {
        entry = gRecords;
        do {
            if (bitIndex > 0) {
                bitIndex--;
            } else {
                bitIndex = ((u8 *)&rooms[entry->id])[0x15] - 1;
            }
            entryId = entry->id;
            bitMask = 1 << bitIndex;
            if ((D_800C352C[entryId] & bitMask) == bitMask) {
                foundBit = bitIndex;
                break;
            }
            tryCount++;
            rooms = gRoomTable;
        } while (tryCount < rooms[entryId].count - 1);
    }
    if (foundBit != -1) {
        gRecords->cur = foundBit;
        selectSetActiveSub(slot, foundBit);
    }
    return 0;
}
