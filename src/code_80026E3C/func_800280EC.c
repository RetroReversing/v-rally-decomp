#include "common.h"

s32 seqNextEntry(void *);
void updateFlagRecord(s32);
void seqRecordStoreU32(s32, s32);
extern char *gSlotTable;

/* If the slot selected by obj's sub-record has bit 0x10 set in its flag word, stores the next
 * sequence entry into rec and then updates rec's flag record. */
void seqStepIfFlagged(void **obj, s32 rec)
{
    u8 *subRec;
    u8 slotIndex;
    u16 *slotFlags;

    subRec = *(u8 **)((char *)(*obj) + 0x48);
    slotIndex = subRec[3];
    slotFlags = (u16 *)(gSlotTable + (0x44 * slotIndex) + 8);
    if (*slotFlags & 0x10)
    {
        seqRecordStoreU32(seqNextEntry(gSlotTable), rec);
        updateFlagRecord(rec);
    }
}
