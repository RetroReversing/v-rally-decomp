#include "common.h"

extern char gOrderState[];
extern s32 order_check_and_release;
s32 flag_test_bit0(void *);
s32 flag_set_then_call(void *, s32 *);
s32 pool_alloc_cleared_node(void);

/* Returns 0 if the flag at gOrderState+0x73C0 is already set. Otherwise it stores pool_alloc_cleared_node()'s result at +0x87F4, registers order_check_and_release on that flag, and returns 1. */
/* Initializes the order pool's shadow record once: returns 0 if the init flag at gOrderState+0x73C0 is already set, otherwise allocates a cleared node, stores it at +0x87F4, registers order_check_and_release on the flag, and returns 1. */ s32 orderPoolInitShadow(void)
{
    void *initFlag;
    s32 result;

    initFlag = gOrderState + 0x73C0;
    if (flag_test_bit0(initFlag)) {
        result = 0;
    } else {
        *((s32 *) (gOrderState + 0x87F4)) = pool_alloc_cleared_node();
        flag_set_then_call(initFlag, &order_check_and_release);
        result = 1;
    }
    return result;
}
