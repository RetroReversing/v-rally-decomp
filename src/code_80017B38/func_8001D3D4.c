#include "common.h"

void order_sync_slot(void);
extern s32 stream_state;

/* Runs order_sync_slot when the stream state field at 0x32AA is below 2. */
void streamMaybeSyncSlot(void) {
    if ((u32)*(u32 *)((s8 *)&stream_state + 0x32AA) < 2U) {
        order_sync_slot();
    }
}
