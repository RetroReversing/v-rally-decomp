#include "common.h"

void *selectGetEntry(u32);
extern char stream_state[];

/* Sets up the select entry at `slot` (relative to the stream's first slot) with `count` sub-items:
 * stores the count at +0x4D, marks it ready at +0x4E, and clears the active flag (+0x1B) on every
 * sub-item in the linked list at +0x28. */
/* Sets up the select entry at slot (relative to the stream's first slot) with count sub-items: stores the count at +0x4D, marks it ready at +0x4E, and clears the active flag (+0x1B) on each sub-item in the linked list at +0x28. */ void selectSetupEntry(s32 slot, s32 count)
{
    s32 n;
    char *selectState;
    char *subItem;
    char *entry;
    char *entryTable;
    selectState = *(char **)(stream_state + 0x325A);
    entryTable = *(char **)(selectState + 0x10);
    slot -= *(u8 *)(entryTable + *(s16 *)(selectState + 2) * 0x14 + 0xD);
    entry = selectGetEntry(slot);
    *((s8 *)entry + 0x4D) = count;
    *((s8 *)entry + 0x4E) = 1;
    subItem = *(char **)(entry + 0x28);
    n = 0;
    if (count > 0) {
        do {
            *((s8 *)subItem + 0x1B) = 0;
            subItem = *(char **)subItem;
            n++;
        } while ((n & 0xFF) < count);
    }
}
