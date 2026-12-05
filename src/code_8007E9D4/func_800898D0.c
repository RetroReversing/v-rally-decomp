#include "common.h"

extern s32 gVoiceSerial;
extern s32 *gVoiceProgramTable;
extern void voice_reset(void);

/* Starts a voice: resets the voice hardware, stamps it with the next serial number, sets its
   volume to full, stores the program index and parameters, and loads the table entry for
   the program into the voice's first two words. Returns the serial number. */
s32 voiceStart(u8 *voice, s32 program, s16 param1, s16 param2, s32 param3) {
    s32 voiceSerial;
    s32 firstWord;
    s32 *programTable;

    voice_reset();
    voiceSerial = gVoiceSerial;
    gVoiceSerial = voiceSerial + 1;
    voice[0xB3] = 0x7F;
    programTable = gVoiceProgramTable;
    *(s16 *)(voice + 0x9E) = program;
    program <<= 2;
    *(s16 *)(voice + 0x96) = param1;
    *(s16 *)(voice + 0xA8) = param2;
    *(s32 *)(voice + 0x40) = voiceSerial;
    *(s32 *)(voice + 0x44) = param3;
#ifdef PORT
    firstWord = *(s32 *)((u8 *)programTable + program);
#else
    firstWord = *(s32 *)(program + (s32)programTable);
#endif
    *(s32 *)(voice + 0x78) = firstWord;
    *(s32 *)voice = firstWord;
    return *(s32 *)(voice + 0x40);
}
