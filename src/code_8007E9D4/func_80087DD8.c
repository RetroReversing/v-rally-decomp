#include "common.h"

/* Clears the flag byte at obj+0xCF and passes arg back unchanged. */
s32 clearObjectFlagCF(u8 *obj, s32 arg) {
    *(s8 *)(obj + 0xCF) = 0;
    return arg;
}
