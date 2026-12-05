#include "common.h"

extern int gOrderSlot;
extern int sOrderRecordOffset[];

/* Returns the current offset for the active order slot and advances it by 0x60 (one record). */
/* Returns the current record offset for the active order slot and advances it by one 0x60-byte record. */ int allocOrderRecordOffset(void)
{
    int slotIndex = gOrderSlot;
    int *offsetPtr = &sOrderRecordOffset[slotIndex];
    int offset = *offsetPtr;
    *offsetPtr = offset + 0x60;
    return offset;
}
