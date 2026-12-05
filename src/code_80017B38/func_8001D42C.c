#include "common.h"

void order_sync_slot(void);
extern s32 stream_state;

/* Runs the step order_sync_slot when the stream state field at 0x32AA is 3. */
/* Calls order_sync_slot when the stream state field at 0x32AA equals 3 (ready). */ void streamReadySyncSlot(void) {
    if (*(s32 *)((s8 *)&stream_state + 0x32AA) == 3) {
        order_sync_slot();
    }
}
