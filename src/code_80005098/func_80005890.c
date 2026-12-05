#include "common.h"

typedef struct { s32 w0; s32 w1; s32 w2; s32 w3; } Chunk;
extern char D_800A2590[];
extern char gViMode[];
extern char D_800B42E4[];
extern char stream_state[];
s32 scene_setup_frame_buffers();
s32 osViBlack();
s32 osViSetEvent();
s32 osViSetMode();
s32 osViSetSpecialFeatures();
void osViSetYScale(f32);
s32 osCreateViManager();

/* Video setup: starts the VI manager at priority 0xFE, copies the 0x50-byte VI mode table
 * from D_800A2590+0x730 into gViMode (the mode in use), sets that mode, Y scale 1.0,
 * blanks the screen, marks stream_state+0x5BA6 as 4, sets the VI event and special features. */
/* Video setup: starts the VI manager, copies the 0x50-byte VI mode table into gViMode, sets that mode and the Y scale, blanks the screen and sets the VI event and special features. */ s32 videoInit(void)
{
  char *modeTable;
  Chunk *modeEntry;
  Chunk *modeDst;

  scene_setup_frame_buffers(0x2217);
  osCreateViManager(0xFE);
  modeDst = (Chunk *)gViMode;
  modeTable = D_800A2590;
  modeEntry = (Chunk *)(modeTable + 0x730);
  do {
    *modeDst = *modeEntry;
    modeEntry++;
    modeDst++;
  } while (modeEntry != (Chunk *)(modeTable + 0x780));
  osViSetMode(gViMode);
  osViSetYScale(1.0f);
  osViBlack(1);
  stream_state[0x5BA6] = 4;
  osViSetEvent(D_800B42E4, 0, 1);
  osViSetSpecialFeatures(0x4A);
  return 1;
}
