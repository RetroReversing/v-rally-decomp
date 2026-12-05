#include "common.h"

extern char stream_state[];
extern void *gSelectState;
s32 select_stream_char(u8, u8, u8);
void slotSetSelected(s32, s32);

/* Advances the selected slot's counter (capped at 2) for the stream under the current select state,
 * then tells slotSetSelected about the new count. Always returns 1. */
/* Advances the selected slot's count (capped at 2) for the current stream, then tells slotSetSelected the new value. Always returns 1. */ s32 selectAdvanceSlotCount(s32 slot)
{
    char *stream;
    char *slotBase;
    char *entry;
    u8 count;
    u8 nextCount;

    stream = *(char **)(stream_state + 0x32F2);
    slotBase = stream + (*(u8 *)((stream + *(s8 *)((char *)gSelectState + 0x228)) + 0x32) * 0x28 + 0x44);
    entry = slotBase + (select_stream_char(*(u8 *)(stream + 0x1F), *(u8 *)(stream + 0x21), *(u8 *)(stream + 0x23)) & 0xFF);
    count = *(u8 *)(entry + 0x14);
    if (count < 2U) {
        nextCount = count + 1;
        *(u8 *)(entry + 0x14) = nextCount;
        slotSetSelected(slot, nextCount & 0xFF);
    }
    return 1;
}
