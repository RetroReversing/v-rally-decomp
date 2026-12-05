#include "common.h"

extern char *gVoices;
extern char stream_state[];

/* Marks the first voiceCount voice entries (stride 0x134 from gVoices) as active by setting two flag words to 1. */
void voicesMarkActive(void)
{
    char pad[8];
    s32 voiceCount;
    s32 i;
    s32 flagOn;
    char *voiceBase;
    char *voice;

    voiceCount = *(s32 *)(stream_state + 0x757E);
    voiceBase = gVoices;
    i = 0;
    if (voiceCount > 0) {
        flagOn = 1;
        voice = (char *)voiceBase + 0x18;
        do {
            i += 1;
            *(s32 *)(voice - 0xC) = flagOn;
            *(s32 *)voice = flagOn;
            voice += 0x134;
        } while (i < voiceCount);
    }
}
