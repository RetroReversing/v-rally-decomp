#include "common.h"

void *selectGetEntry(u32);
extern void *gSelectState;

/* Sets the select state's flag at +0x24E, then writes a code to field +8 of
 * entry 0: 0x1AB if the flag at +0x228 is set, otherwise 0x1A4. */
/* Sets the select state's flag at +0x24E, then writes a display code to field +8 of entry 0: 0x1AB if the flag at +0x228 is set, otherwise 0x1A4. */ void selectSetEntryCode(void) {
    s16 entryCode;
    void *firstEntry;

    *(s8 *)((u8 *)gSelectState + 0x24E) = 1;
    firstEntry = selectGetEntry(0);
    entryCode = 0x1A4;
    if (*(s8 *)((u8 *)gSelectState + 0x228) != 0) {
        entryCode = 0x1AB;
    }
    *(s16 *)((u8 *)firstEntry + 8) = entryCode;
}
