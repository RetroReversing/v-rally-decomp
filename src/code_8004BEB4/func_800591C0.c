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

extern void *gSelectState;
extern M2C_UNK gOrderState;
extern M2C_UNK stream_state;

/* Copies the order mode byte into the stream state and sets the select-state flag at +0x29B. */ void selectStateSyncFromOrder(void) {
    M2C_FIELD(&stream_state, u8 *, 0x5D56) = (u8) M2C_FIELD(&gOrderState, u8 *, 0x120C);
    M2C_FIELD(gSelectState, s8 *, 0x29B) = 1;
}
