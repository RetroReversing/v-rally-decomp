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

s32 poolAlloc(M2C_UNK, s32);                    /* extern */
extern s32 heapRegionHead;
extern s32 heapRegionFreeSize;

/* Allocates the heap region block from pool 1 and records its size and the free size left in it. */ void heap_region_init(s32 regionSize, s32 freeSize) {
    heapRegionHead = poolAlloc(1, regionSize);
    heapRegionFreeSize = freeSize;
}
