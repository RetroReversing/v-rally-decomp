#include "common.h"

s32 order_start(s32, s32);

/* Starts the order stored in the object for the given argument. */
/* Starts the order stored at object offset 0x20, passing orderArg through to order_start. */ void objStartOrder(s32 orderArg, void *obj) {
    order_start(*(s32 *)((s8 *)obj + 0x20), orderArg);
}
