#include "common.h"

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern M2C_UNK gOrderState;

/* Sets the flag byte at offset 0x11F9 of gOrderState to 1 and returns 0. */
s32 orderSetFlag11F9(void) {
    M2C_FIELD(&gOrderState, s8 *, 0x11F9) = 1;
    return 0;
}
