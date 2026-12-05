#include "common.h"

/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

/* Updates the 4-byte flag record at bytes: bytes[2] becomes (bytes[2] | ~bytes[1] | 0x90),
   and bytes[3] becomes bytes[1] & that new value. */
/* Updates a 4-byte flag record: byte 2 gets the merged flags and byte 3 gets the mask ANDed with them. */ void updateFlagRecord(unsigned char *bytes) {
    unsigned int mask = bytes[1];
    unsigned int flags = bytes[2];
    unsigned int mergedFlags = (flags | (~mask)) | 0x90;
    unsigned int maskedFlags = bytes[1] & mergedFlags;

    bytes[2] = mergedFlags;
    bytes[3] = bytes[1] & mergedFlags;
}
