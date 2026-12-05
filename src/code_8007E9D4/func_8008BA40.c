#include "common.h"

/* Returns the queue word (+0x14) of the given stream slot, or of __osRunningThread when slot is NULL. */
extern void *__osRunningThread;

s32 stream_slot_queue_or_default(void *slot) {
    void *var_a0;

    var_a0 = slot;
    if (var_a0 == NULL) {
        var_a0 = __osRunningThread;
    }
    return *(s32 *)((s8 *)var_a0 + 0x14);
}
