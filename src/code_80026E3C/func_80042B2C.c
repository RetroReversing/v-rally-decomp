#include "common.h"

extern char gOrderState[];
extern s32 orderFlushPendingList;
s32 flag_test_bit0(void *);
s32 flag_set_then_call(void *, s32 *);
s32 pool_alloc_cleared_node(void);

/* Returns 0 if the flag at gOrderState+0x73E8 is already set. Otherwise it stores pool_alloc_cleared_node()'s result at +0x2354, registers orderFlushPendingList on that flag, and returns 1. */
/* Returns 0 if the flush flag at gOrderState+0x73E8 is already set. Otherwise it stores pool_alloc_cleared_node()'s result at +0x2354, registers orderFlushPendingList on that flag, and returns 1. */ s32 orderPoolInitOnce(void)
{
    void *flushFlag;
    s32 initialized;

    flushFlag = gOrderState + 0x73E8;
    if (flag_test_bit0(flushFlag)) {
        initialized = 0;
    } else {
        *((s32 *) (gOrderState + 0x2354)) = pool_alloc_cleared_node();
        flag_set_then_call(flushFlag, &orderFlushPendingList);
        initialized = 1;
    }
    return initialized;
}
