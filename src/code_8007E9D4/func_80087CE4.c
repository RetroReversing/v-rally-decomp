#include "common.h"

/* Sets the flag byte at +0xB2 of obj to 1, then returns val unchanged. */
s32 objSetFlagPassthrough(void *obj, s32 val) {
    *(s8 *)((s8 *)obj + 0xB2) = 1;
    return val;
}
