#include "common.h"

/* Stores value into word 0 of 5-word entry entryIndex of the table at owner+0x10. */ /* Stores value into word 0 of 5-word entry `index` of the table at obj->0x10. */ void tableSetEntryWord0(char *owner, int entryIndex, int value) { unsigned int entryNo = entryIndex & 0xFFFF; int *entryTable = *(int **)(owner + 0x10); entryTable[entryNo * 5] = value; }
