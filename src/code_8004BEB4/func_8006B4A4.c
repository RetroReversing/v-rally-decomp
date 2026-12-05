#include "common.h"

s32 slotSetSelected(s32, s32);
s32 select_stream_char(u8, u8, u8);
extern void *gSelectState;
extern s32 stream_state;

/* Steps the stream entry chosen by select_stream_char: if its count at +0x14 is non-zero it is
 * decremented and the new count is passed to slotSetSelected. Always returns 1. */
/* Decrements the count of the stream entry picked by select_stream_char and passes the new count to slotSetSelected; returns 1. */ s32 selectStepStreamEntry(s32 slot) {
    u8 count;
    u8 nextCount;
    char *trackGroup;
    char *streamEntry;

    trackGroup = *(char **)((char *)&stream_state + 0x32F2) + ((*(u8 *)(*(char **)((char *)&stream_state + 0x32F2) + *(s8 *)((char *)gSelectState + 0x228) + 0x32) * 0x28) + 0x44);
    streamEntry = trackGroup + (select_stream_char(*(u8 *)(*(char **)((char *)&stream_state + 0x32F2) + 0x1F), *(u8 *)(*(char **)((char *)&stream_state + 0x32F2) + 0x21), *(u8 *)(*(char **)((char *)&stream_state + 0x32F2) + 0x23)) & 0xFF);
    count = *(u8 *)(streamEntry + 0x14);
    if (count != 0) {
        nextCount = count - 1;
        *(u8 *)(streamEntry + 0x14) = nextCount;
        slotSetSelected(slot, nextCount & 0xFF);
    }
    return 1;
}
