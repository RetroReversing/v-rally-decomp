#include "common.h"

s32 select_copy_entry_label();
void selectSetEntryCode();
void drawSelectEntry();
extern char *gSelectState;
extern char *gRecords;

/* Stores the selected record index in the select state, installs the two select handlers,
 * and copies the record's byte at +0x32 into the state. */
s32 selectSetRecord(s32 recordIndex)
{
    char *state;
    char *records;
    select_copy_entry_label();
    state = gSelectState;
    *(u8 *)(state + 0x228) = recordIndex;
    records = gRecords;
    *(void (**)())(state + 0x288) = selectSetEntryCode;
    *(void (**)())(state + 0x28C) = drawSelectEntry;
    *(u8 *)(gSelectState + 0x22A) = *(u8 *)(records + recordIndex + 0x32);
    *(u8 *)(gSelectState + 0x22B) = *(u8 *)(gSelectState + 0x228);
    return 0;
}
