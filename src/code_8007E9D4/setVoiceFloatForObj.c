#include "common.h"

extern s32 gVoiceCount;
extern char gOrderState[];

/* Sets the float at +0x2C of every voice entry whose +0x14 word equals the word at +4 of
 * obj to value. Entries are 0x134 bytes apart in the table that gOrderState points to at +0x80A0.
 * The loop stops after the first match. */
/* Sets the float at +0x2C of the first voice whose +0x14 word equals obj's +4 word to value; voices are 0x134 bytes apart. */ void setVoiceFloatForObj(void *obj, f32 value)
{
    s32 pad[2];
    s32 voiceCount;
    s32 index;
    u8 *voiceTable;
    u8 *voice;

    voiceTable = *(u8 **)(gOrderState + 0x80A0);
    index = 0;
    voiceCount = gVoiceCount;
    if (voiceCount > 0) {
        voice = voiceTable + 0x2C;
        do {
            if (*(s32 *)(voice + 0x14) == *(s32 *)((u8 *)obj + 4)) {
                *(f32 *)voice = value;
                index = voiceCount;
            }
            index++;
            voice += 0x134;
            voiceCount = gVoiceCount;
        } while (index < voiceCount);
    }
}
