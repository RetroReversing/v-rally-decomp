#include "common.h"

extern u8 stream_state[];
s32 order_sync_stream_pos(void);
s32 order_stream_next_byte(void);
void inflateAllBlocks(void);
void huftFreeTables(void);
void streamSyncPosition(void);

/* Stream read/transfer entry point: clears the three stream counters, runs the setup in
 * order_sync_stream_pos, then dispatches on the stream mode (labels follow jtbl_800A6CC8). Mode 0
 * copies bytes until the -1 end marker; mode 8 runs two helpers; modes 1-6 just finish; mode 7 and
 * modes above 8 fail. Returns 0 on success, -1 on failure. */
s32 streamTransferByMode(void) {
    u32 byteVal;
    u8 **dstPtr;
    s32 *bytesLeft;
    *(s32 *)(stream_state + 0x309A) = 0;
    *(s32 *)(stream_state + 0x3096) = 0;
    *(s32 *)(stream_state + 0x309E) = 0;
    order_sync_stream_pos();
    switch (*(u16 *)(stream_state + 0x30BC)) {
    case 0:
        { u8 **dstSlot = (u8 **)(stream_state + 0x30F2); bytesLeft = (s32 *)((u8 *)dstSlot - 0x60); dstPtr = dstSlot; }
        *dstPtr = *(u8 **)(stream_state + 0x30EA);
        for (;;) {
            if (--*bytesLeft >= 0) {
                u8 *srcPtr = *(u8 **)(bytesLeft - 1);
                *(u8 **)(bytesLeft - 1) = srcPtr + 1;
                byteVal = *srcPtr; } else { byteVal = order_stream_next_byte(); }
            if (byteVal == -1) break;
            *(*dstPtr)++ = byteVal;
        }
        streamSyncPosition();
        return 0;
    case 8:
        inflateAllBlocks(); huftFreeTables(); goto done;
    case 1: case 2: case 3: case 4: case 5: case 6: goto done;
    case 7: goto fail;
    default: goto fail;
    }
fail: streamSyncPosition(); return -1;
done: streamSyncPosition(); return 0;
}
