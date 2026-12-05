#include "common.h"

extern void *gSelectState;
extern char stream_state[];
s32 slotSetSelected(s32, s32);
s32 select_stream_char(u8, u8, u8);

/* Steps the option count of the stream slot picked by select_stream_char (up to 2) and
 * then selects that option on the slot's entry list. Always returns 1. */
/* Steps the option count (up to 2) of the stream slot picked by select_stream_char, then selects that option on the slot's entry list. Always returns 1. */ s32 selectStepStreamOption(s32 selectIdx) {
    u8 optCount;
    u8 optCountNext;
    void *slotEntry;
    void *optEntry;

    slotEntry = *(void **) (stream_state + 0x32F2) + ((*(u8 *) ((*(void **) (stream_state + 0x32F2) + *(s8 *) (((char *) gSelectState) + 0x228)) + 0x32) * 0x28) + 0x44);
    optEntry = slotEntry + (select_stream_char(*(u8 *) (*(void **) (stream_state + 0x32F2) + 0x1F), *(u8 *) (*(void **) (stream_state + 0x32F2) + 0x21), *(u8 *) (*(void **) (stream_state + 0x32F2) + 0x23)) & 0xFF);
    optCount = *(u8 *) (optEntry + 0x10);
    if (optCount < 2U) {
        optCountNext = optCount + 1;
        *(u8 *) (optEntry + 0x10) = optCountNext;
        slotSetSelected(selectIdx, optCountNext & 0xFF);
    }
    return 1;
}
