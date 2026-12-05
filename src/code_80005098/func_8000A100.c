#include "common.h"

extern char stream_state[];
extern void releaseHeapBlock(s32 block);

/* Releases the two saved stream blocks (offsets 0x32FA and 0x32FE of stream_state), then
 * copies the word at stream_state+0x32E6 into stream_state+0x7DA6. */
void releaseSavedStreamBlocks(void) {
    releaseHeapBlock(*(s32 *)(stream_state + 0x32FA));
    releaseHeapBlock(*(s32 *)(stream_state + 0x32FE));
    *(s32 *)(stream_state + 0x7DA6) = *(s32 *)(stream_state + 0x32E6);
}
