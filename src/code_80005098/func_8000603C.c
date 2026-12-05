#include "common.h"

/* Returns how many 8-byte entries lie between the begin and end pointers stored at offsets 0x10 and 0x14 of list. */
s32 arrayEntryCount(void *list) {
    return (s32) (*(s32 *)((s8 *)list + 0x14) - *(s32 *)((s8 *)list + 0x10)) >> 3;
}
