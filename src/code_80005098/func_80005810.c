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

/* Writes the s16 value at offset 0x1C of both sub-objects (pointers at 0x20 and 0x24) of obj. */ void set_both_subobj_s16(void *obj, s16 value) {
    M2C_FIELD(M2C_FIELD(obj, void **, 0x20), s16 *, 0x1C) = value;
    M2C_FIELD(M2C_FIELD(obj, void **, 0x24), s16 *, 0x1C) = value;
}
