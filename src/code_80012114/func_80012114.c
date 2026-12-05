#include "common.h"

/* Voice/channel state block; offsets from voiceLoadChannelState and voiceInitIntroChannel. */
typedef struct VRChannelState {
    u8 pad00[16];
    s32 volume;      /* +0x10 */
    s32 pitch;       /* +0x14 */
    s32 pan;         /* +0x18 */
    u8 pad1C[0x4E];
    s16 rate;        /* +0x6A, 0x1000 = unity */
} VRChannelState;

extern s32 gIntroActive;
void voiceLoadChannelState(VRChannelState *state, s32 table, s32 index);

/* Loads sound table entry 4 into the channel, sets gIntroActive, then writes the fixed
 * default volume, pitch, pan and rate. */
void voiceInitIntroChannel(VRChannelState *chan, s32 soundTable) {
    voiceLoadChannelState(chan, soundTable, 4);
    gIntroActive = 1;
    chan->volume = 0x80;
    chan->pitch = 0x14;
    chan->pan = 5;
    chan->rate = 0x1000;
}
