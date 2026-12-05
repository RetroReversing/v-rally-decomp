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

s16 lerp_q7();

/* Steps 12 fade entries: an entry whose countdown (+0xC) is still running
   just counts down; once it reaches zero its level (+0x24) moves toward
   target by a 40/128 fraction of the remaining distance. */
/* Steps 12 fade entries: an entry whose countdown (+0xC) is still running just counts down; once it reaches zero its level (+0x24) moves toward target by a 40/128 fraction of the remaining distance. */ void stepSelectFadeEntries(void *entries, s32 targetLevel) {
    u16 timer;
    u32 index;
    void *fade;

    index = 0;
    fade = entries;
loop_1:
    timer = *(u16 *)((char *)fade + 0xC);
    if (timer == 0) {
        goto block_3;
    }
    *(u16 *)((char *)fade + 0xC) = (u16) (timer - 1);
    goto block_4;
block_3:
    *(s16 *)((char *)fade + 0x24) = lerp_q7(*(s16 *)((char *)fade + 0x24), targetLevel, 0x28);
block_4:
    index += 1;
    fade += 2;
    if (index < 0xCU) {
        goto loop_1;
    }
    return;
}
