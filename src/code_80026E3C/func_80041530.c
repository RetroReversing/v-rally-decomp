#include "common.h"

extern s32 gRoomTable[];

/* Returns the address of record recordIndex within the block for slot slotIndex in gRoomTable;
 * records are 0x2C4 bytes. */
s32 slotRecordAddr(s32 slotIndex, s32 recordIndex) {
    s32 base;

    base = gRoomTable[slotIndex];
    return base + recordIndex * 0x2C4;
}
