#include "common.h"

extern u32 gFrameCounter;
extern f32 gSpeedAccum;
extern s32 gRaceFlags;
extern char gOrderState[];
s32 queueVoiceRecordWithLevel(s32, s32, s32);
s32 start_track_voices(void *);
s32 voicesSetIdleParams(s32);
s32 voicesSetIdleValue(s32);

/* Sets the per-channel gains of a voice object from the state code arg1 (0 =
   silent/stop, 1..9 = fade or play stages). arg2 selects the cue to start. */
/* Sets the per-channel gains of a voice object from state code stateCode (0 = silent/stop, 1..9 = fade or play stages). cueId selects the cue to start. */ void setVoiceChannelGains(void *voice, s16 stateCode, s32 cueId)
{
    *(u8 *)((char *)voice + 0x90) = 0xFF;
    *(u8 *)((char *)voice + 0x91) = 0xFF;
    *(u8 *)((char *)voice + 0x92) = 0xFF;
    *(u8 *)((char *)voice + 0x93) = 0xFF;
    if (stateCode == 0) {
        *(s32 *)((char *)voice + 0x80) |= 4;
        voicesSetIdleParams(1);
        return;
    }
    *(s32 *)((char *)voice + 0x80) &= ~4;
    if (stateCode >= 0xA) {
        return;
    }
    *(u8 *)((char *)voice + 0x90) = 0xFF;
    *(u8 *)((char *)voice + 0x91) = 0;
    *(u8 *)((char *)voice + 0x92) = 0;
    if (!((gFrameCounter >> 3) & 1)) {
        return;
    }
    if (stateCode < 5) {
        *(s32 *)((char *)voice + 0x80) |= 4;
        if (cueId == 0) {
            return;
        }
        if ((gFrameCounter & 0xF) != 0xF) {
            return;
        }
        queueVoiceRecordWithLevel(0x17, stateCode, cueId);
        return;
    }
    if (cueId == 0) {
        return;
    }
    if ((gFrameCounter & 0xF) != 0xF) {
        return;
    }
    queueVoiceRecordWithLevel(0x16, stateCode, cueId);
    if (gRaceFlags & 0x10) {
        return;
    }
    gRaceFlags |= 0x10;
    voicesSetIdleParams(1);
    start_track_voices(gOrderState + 0x8830);
    voicesSetIdleValue((s32)(gSpeedAccum * 80.0f));
}
