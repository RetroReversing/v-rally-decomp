#include "common.h"

extern u8 gOrderState[];
extern u8 stream_state[];
extern s32 setNodeFlags(void);
extern s32 clearNodeFlags(void);
extern s32 updateObjectFlagsFromMask(void);
extern s32 nodeListForEach(s32, s32 (*)(void), s32);

/* Chooses the play-flag callback for the current stream's object list, based on the stream's
 * mode and state: setting or clearing the flags, or returning early for mode 2 tracks. */
void updateStreamPlayFlags(void) {
    s32 mode;
    u8 *stream;
    stream = *(u8 **)(stream_state + 0x32F2);
    mode = *(u16 *)(stream + 0x1E);
    if (mode == 0) {
        if (*(u16 *)(stream + 0x1A) == 0) {
            nodeListForEach(*(s32 *)(gOrderState + 0x73F0), updateObjectFlagsFromMask, 0x40); } else {
            nodeListForEach(*(s32 *)(gOrderState + 0x73F0), setNodeFlags, 0x40);
        }
    } else if (mode == 5 && *(u8 *)(gOrderState + 0x7FC8) == 0) {
        nodeListForEach(*(s32 *)(gOrderState + 0x73F0), setNodeFlags, 0x40);
    } else {
        u8 *streamCur = *(u8 **)(stream_state + 0x32F2);
        if (*(u16 *)(streamCur + 0xE) == 2) {
            u16 trackType = *(u16 *)(streamCur + 0x1E);
            if ((trackType != 0 && trackType < 5) || trackType == 5) {
                nodeListForEach(*(s32 *)(gOrderState + 0x73F0), updateObjectFlagsFromMask, 0x40);
                return;
            }
        }
        nodeListForEach(*(s32 *)(gOrderState + 0x73F0), clearNodeFlags, 0x40);
    }
}
