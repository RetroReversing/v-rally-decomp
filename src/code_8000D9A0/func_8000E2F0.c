#include "common.h"

/* Truncates value to its low 8 bits. */
s32 truncateToU8(s32 value) {
    return value & 0xFF;
}
