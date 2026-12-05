#include "common.h"

void orderStateSpawnFromSource(void);
extern s32 stream_state;

/* Runs orderStateSpawnFromSource when the stream state field at 0x32AA is 3. */
void streamRunSpawnIfReady(void) {
    if (*(s32 *)((s8 *)&stream_state + 0x32AA) == 3) {
        orderStateSpawnFromSource();
    }
}
