#include "common.h"

typedef struct { s32 pad10[4]; s32 w20,w24,w28,w2C,w30,w34,w38,w3C,w40,w44,w48,w4C; u8 b50[12]; u8 b5C[4]; s32 pad60[2]; } FuncBuf;
void drawGfxQuad(s32, FuncBuf *, s32, s32);
void drawEdgeSegment(s32 arg0,s32 arg1,s32 arg2,s32 arg3,u16 arg4,u8 arg5) ;

extern int gSelectStepMode;
extern int gSelectStepHandle;
s32 setSoundEntryTable();
s32 loadStringTable();
s32 object_free_blocks();
s32 selectResetText();
s32 carStatePackRecord();
s32 saveRaceToPak();
s32 stream_refresh_car_flags();
extern u8 *gSelectState;
extern s32 gStepStringTable;
extern u8 stream_state[];
extern s32 selectResetState;
extern s32 refreshLeagueHud;

/* Stream frame setup: refreshes the car flags and the sound entry table for the stream's set,
 * reloads the sound handle when the stream's counter is zero, then installs the two
 * select-state callbacks. */
/* Stream frame setup: refreshes the car flags and the sound entry table for the stream's set, reloads the sound handle when the stream's counter is zero, then installs the two select-state callbacks. */ s32 setupStreamFrame(s32 arg0, s32 arg1)
{
  u8 *setId;
  char *streamSetData;
  char *streamBase;
  streamSetData = stream_state + 0x32AA;
  stream_refresh_car_flags();
  setId = (u8 *) (((char *) streamSetData) + 3);
  setSoundEntryTable(*setId);
  carStatePackRecord();
  saveRaceToPak();
  if (*(s32 *)streamSetData == 0)
  {
    streamBase = stream_state;
    if (streamBase)
    {
      object_free_blocks(gSelectStepHandle);
      gSelectStepHandle = loadStringTable(gStepStringTable);
    }
    else
    {
      object_free_blocks(gSelectStepHandle);
      gSelectStepHandle = loadStringTable(gStepStringTable);
    }
  }
  selectResetText(arg0, arg1);
  *((s32 **) (((char *) gSelectState) + 0x288)) = &selectResetState;
  setId = &refreshLeagueHud;
  *((s32 **) (((char *) gSelectState) + 0x28C)) = setId;
  return 0;
}
