#include "common.h"

extern char *gCarEntryTable;
extern char *gSlotTable;
extern char stream_state[];

/* Resets the two per-slot tables (0x44-byte entries) at index 0x114; then resets slot
   `index` in the car table, and in the slot table too when the stream state is 1
   (also clearing the 0x0400 flag there and setting its state to 4). */
/* Resets the per-slot and per-car table entries at index 0x114, then resets entryIndex in the car table, and in the slot table too when the stream state is 1 (also clearing its 0x0400 flag and setting its state to 4). */ void slotResetEntryPair(s32 entryIndex)
{
    u8 carIndex;
    u8 slotIndex;
    char *slotEntry;
    char *carTable;

    slotEntry = gSlotTable;
    carTable = gCarEntryTable;
    slotEntry[0x114] = 0;
    carTable[0x114] = 0;
    carIndex = entryIndex;
    if (*((u16 *) (*((char **) (stream_state + 0x32F2)) + 0x1A)) == 1) {
        slotIndex = entryIndex;
        slotEntry = slotEntry + (slotIndex * 0x44);
        *((u16 *) (slotEntry + 0xA)) = 4;
        *((u16 *) (slotEntry + 0xC)) = 0;
        *((u16 *) (slotEntry + 0x8)) &= 0xFBFF;
        carIndex = entryIndex;
    }
    slotEntry = carTable + (carIndex * 0x44);
    *((u16 *) (slotEntry + 0xC)) = 0;
    *((u16 *) (slotEntry + 0xA)) = 1;
}
