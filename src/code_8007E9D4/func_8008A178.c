#include "common.h"

char *findRecordByRange(int a, int b);

/* Finds the record covering index `entryIndex` in range set `rangeSet`, and stores `entryWord` in
 * the first word of that index's 12-byte entry (entries start at record+8, first index at record+0xD). */
void rangeSetEntryWord(int rangeSet, int entryIndex, int entryWord) {
    int slot = entryIndex & 0xFFFF;
    char *record = findRecordByRange(rangeSet, slot);
#ifdef PORT
    *(int *)(*(char **)(record + 8) + (slot - *(unsigned char *)(record + 0xD)) * 0xC) = entryWord;
#else
    *(int *)(*(int *)(record + 8) + (slot - *(unsigned char *)(record + 0xD)) * 0xC) = entryWord;
#endif
}
