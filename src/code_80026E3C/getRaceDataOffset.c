#include "common.h"

extern char stream_state[];

/* Returns a byte offset into the stream state: the table entry at 0x10386 indexed by the
 * record's u16 at +0x1E, plus the record's u16 at +0x20 times 0x2C4. */
/* Returns the stream-state offset of the current race data entry: the table entry at 0x10386 selected by the record's tableIndex, plus strideIndex times 0x2C4. */ s32 getRaceDataOffset(void) {
    void *rec;
    u16 tableIndex;
    u16 strideIndex;

    rec = *(void **)(stream_state + 0x32F2);
    tableIndex = *(u16 *)((u8 *)rec + 0x1E);
    strideIndex = *(u16 *)((u8 *)rec + 0x20);
    return *(s32 *)(stream_state + 0x10386 + tableIndex * 4) + strideIndex * 0x2C4;
}
