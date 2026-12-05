#include "common.h"

extern char gOrderState[];
extern char stream_state[];

/* Walks the order-state chain for the entry at index entry->0x114 of the
 * 0x44-byte entry array at arg0, stepping once per index (twice when the
 * slot's flag at +0x1B is set), and returns the node reached. */
/* Walks the order-state chain for the entry at index slotTable[0x114] of the 0x44-byte entry array, stepping once per index (twice when the slot's flag at +0x1B is set), and returns the node reached. */ void *orderWalkNodesForSlot(char *slotTable)
{
    char *streamSlot;
    void *cursor;
    char *slotPtr;
    u8 slotIndex;
    u16 slotFlags;
    u8 slotFlag;
    u8 step;

    slotIndex = slotTable[0x114];
    streamSlot = *((char **) (stream_state + 0x32F2));
    slotPtr = slotTable + (slotIndex * 0x44);
    slotFlags = *((u16 *) (slotPtr + 8));
    cursor = *((void **) (*((void **) (gOrderState + 0x73F0))));
    slotPtr = streamSlot;
    slotFlags = slotFlags >> 4;
    slotFlag = slotPtr[0x1B];
    if (slotFlags & 1)
    {
        cursor = *((void **) (((char *) cursor) + 4));
    }
    step = 0;
    if (slotIndex != 0)
    {
        slotFlag = slotFlag;
        do
        {
            cursor = *((void **) (((char *) cursor) + 4));
            if (slotFlag != 0)
            {
                cursor = *((void **) (((char *) cursor) + 4));
            }
            step++;
        }
        while (step < slotIndex);
    }
    return cursor;
}
