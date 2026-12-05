#include "common.h"

/* Allocates a chunk from the heap with 8-byte alignment and 1 MB granule checks (shift 0x14, mask 8). */ /* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2 -g3, tried by autopilot */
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

s32 heap_alloc_granule();

void heap_alloc_chunk(s32 arg0, s32 arg1) {
    heap_alloc_granule(arg0, arg1, 8, 0x14, 8);
}
