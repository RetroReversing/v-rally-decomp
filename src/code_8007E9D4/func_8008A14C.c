#include "common.h"

void *findRecordByRange(s32, s32);

/* Sets the byte at offset 0xE of the record whose range covers key to value (low byte). */
/* Finds the record whose range covers rangeKey and stores the low byte of auxValue at its offset 0xE. */ void setRecordAuxByte(s32 rangeKey, s32 auxValue)
{
    ((s8 *)findRecordByRange(rangeKey, auxValue & 0xFFFF))[0xE] = (s8)auxValue;
}
