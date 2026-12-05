#include "common.h"

extern s32 stream_state[];
s32 voice_queue_add(s32, s32);

/* Passes the 12-byte record for voice voiceIndex (table at stream_state+0x7F26) and the level at stream_state+0x332E, scaled by 128, to voice_queue_add. */
/* Queues the 12-byte record for voiceIndex (table at stream_state+0x7F26) with the level at stream_state+0x332E scaled by 128. */ void queueVoiceRecordWithLevel(s32 voiceIndex)
{
    voice_queue_add(*((s32 *) (((u8 *) stream_state) + 0x7F26)) + ((voiceIndex & 0xFF) * 0xC), (s32) (*((f32 *) (((u8 *) stream_state) + 0x332E)) * 128.0f));
}
