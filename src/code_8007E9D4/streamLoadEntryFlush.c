#include "common.h"

s32 streamLoadEntry(s32, s32);
void osWritebackDCacheAll(void);

/* Calls streamLoadEntry with the arguments swapped, writes back the data cache, and returns its result. */
/* Calls streamLoadEntry with its two arguments swapped, writes back the whole data cache, and returns the load result. */ s32 streamLoadEntryFlush(s32 arg0, s32 arg1) {
    s32 result;

    result = streamLoadEntry(arg1, arg0);
    osWritebackDCacheAll();
    return result;
}
