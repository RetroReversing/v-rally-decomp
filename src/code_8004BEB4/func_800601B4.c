#include "common.h"

extern char *gRecords;
void slotSetSelected(int a, int b);

/* Toggles bit 0x2 in the flags (+0x2C) of gRecords, then reports the new state
 * (1 when the bit was set) to the given slot. */
/* Toggles the selected bit (0x2) in the flags at +0x2C of gRecords, then reports the new state to the given slot. Returns 0. */ int toggleRecordSelected(int slotIndex)
{
    char *record = gRecords;
    unsigned short flags = *(unsigned short *)(record + 0x2C);
    int isSelected;

    if (flags & 2) {
        *(unsigned short *)(record + 0x2C) = flags & 0xFFFD;
        isSelected = 0;
    } else {
        *(unsigned short *)(record + 0x2C) = flags | 2;
        isSelected = 1;
    }
    slotSetSelected(slotIndex, isSelected);
    return 0;
}
