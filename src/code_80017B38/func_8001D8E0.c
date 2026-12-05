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

M2C_UNK orderAddShadowRecord(void *, u8, u8, u8);          /* extern */

/* Builds the texture record for an object: its record at +0x4C, with the colour bytes at +0xDF, +0x12B and +0x177. */
/* Adds a shadow record for an object, using its record at +0x4C and its three colour bytes. */ void objAddShadowRecord(char *obj) {
    orderAddShadowRecord(obj + 0x4C, *(u8 *)(obj + 0xDF), *(u8 *)(obj + 0x12B), *(u8 *)(obj + 0x177));
}
