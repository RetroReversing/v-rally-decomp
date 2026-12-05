#include "common.h"

/* Sets the dirty flag byte at +0xCF of obj to 1, then returns ret unchanged. */
s32 objSetDirtyPassthrough(void *obj, s32 ret) {
    *(s8 *)((s8 *)obj + 0xCF) = 1;
    return ret;
}
