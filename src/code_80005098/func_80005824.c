#include "common.h"

/* Stores first and second into the pooled-list header of obj, at +0x3C and +0x40. */
void poolHeaderSetWords(void *obj, s32 first, s32 second) {
    *(s32 *)((s8 *)obj + 0x3C) = first;
    *(s32 *)((s8 *)obj + 0x40) = second;
}
