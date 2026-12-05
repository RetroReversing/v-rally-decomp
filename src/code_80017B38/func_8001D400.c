#include "common.h"

void order_sync_slot(void);
extern s32 stream_state;

/* Runs the step order_sync_slot when the stream state field at 0x32AA is 2. */
/* Runs order_sync_slot when the stream state field at +0x32AA equals 2 (ready). */ void streamSyncIfReady(void) {
    if (*(s32 *)((s8 *)&stream_state + 0x32AA) == 2) {
        order_sync_slot();
    }
}
