#include "common.h"

extern char *gRecords;
void slotSetSelected(int slot, int index);

/* If the count at gRecords+0x16 is nonzero, decrements it and selects the new last index for slot. */
/* If the record count at +0x16 is nonzero, decrements it and selects the new last index for the given slot. */ int decrementSlotSelection(int slot) {
    char *recordsBase = gRecords;
    unsigned short lastIndex = *(unsigned short *)(recordsBase + 0x16);
    if (lastIndex) {
        lastIndex--;
        *(unsigned short *)(recordsBase + 0x16) = lastIndex;
        slotSetSelected(slot, lastIndex);
    }
    return 0;
}
