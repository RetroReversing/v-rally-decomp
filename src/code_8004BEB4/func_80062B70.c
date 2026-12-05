#include "common.h"

void *selectGetEntry(u32);
void slotSetSelected(s32, s32);
extern s32 gSelectStepMode;
extern void *gRecords;

/* Updates the menu selections from the records. In mode 2 it first nudges the first three
 * entries of list 3 down by 0x10, then sets list 2 from record byte 0x30 and list 3 from the
 * record's state words at 0xE, 0x18 and 0x1A. */
/* Updates the menu selections from the records. In step 2 it first nudges the first three entries of list 3 down by 0x10, then sets list 2 from record byte 0x30 and list 3 from the record's state words at 0xE, 0x18 and 0x1A. */ void selectUpdateMenuFromRecords(void) {
    s32 i;
    void *listItem;
    void *record;

    if (gSelectStepMode == 2) {
        listItem = *((void **)(((char *)selectGetEntry(3)) + 0x28));
        i = 0;
        do {
            i += 1;
            *((u16 *)(((char *)listItem) + 6)) += 0x10;
            listItem = *((void **)listItem);
        } while ((u8)i < 3);
    }
    slotSetSelected(2, ((u8 *)gRecords)[0x30]);
    record = gRecords;
    if (*((u16 *)(((char *)record) + 0xE)) == 1) {
        if (*((s32 *)(((char *)record) + 0x18)) == 0x10001) {
            slotSetSelected(3, 1);
        } else {
            *((u16 *)(((char *)record) + 0x18)) = 0;
            *((u16 *)(((char *)record) + 0x1A)) = 1;
            slotSetSelected(3, 0);
        }
    } else {
        if (*((u16 *)(((char *)record) + 0x18)) != 0) {
            slotSetSelected(3, 1);
        } else {
            slotSetSelected(3, (*((u16 *)(((char *)record) + 0x1A)) == 0) * 2);
        }
    }
}
