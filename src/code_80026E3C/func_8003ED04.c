#include "common.h"

extern char stream_state[];
s32 getRaceDataOffset();

/* Sets node's 0x7A field from the table entry of the current slot: a raw code below 0x41 maps
 * to raw - 0x16, otherwise to code - 0x41. Negative results are clamped to 0. */
/* Sets node's 0x7A code from the current slot's table entry: codes below 0x41 map to raw - 0x16, others to code - 0x41; negatives clamp to 0. */ void nodeSetCodeFromSlotEntry(void *node) {
    u8 *trackInfo;
    u8 *streamBase;
    s32 slotIndex;
    s32 rawCode;
    u32 code;
    u8 *entry;

    trackInfo = *(u8 **)((u8 *)(*(u8 **)((u8 *)node + 0xA8)) + 0x24);
    getRaceDataOffset();
    streamBase = *(u8 **)(stream_state + 0x32F2);
    slotIndex = *(u8 *)(streamBase + **(s32 **)(trackInfo + 0x48) + 0x32);
    entry = streamBase + slotIndex * 40;
    entry = entry + *(u16 *)((u8 *)node + 0x78);
    rawCode = *(u8 *)(entry + 0x44);
    code = rawCode & 0xFF;
    if (code < 0x41) {
        *(s16 *)((u8 *)node + 0x7A) = rawCode - 0x16;
    } else {
        *(s16 *)((u8 *)node + 0x7A) = code - 0x41;
    }
    if (*(s16 *)((u8 *)node + 0x7A) < 0) {
        *(s16 *)((u8 *)node + 0x7A) = 0;
    }
}
