#include "common.h"

typedef struct { s32 a,b; s16 c; s8 d; } S_D800A54A4;
typedef void (*Fn)(void);
extern u8 stream_state[]; extern S_D800A54A4 *gSelectState; extern S_D800A54A4 D_800A54A4;
extern s32 selectStateReset(s32); extern s32 selectSetItem(u8,s32,void*); extern void selectUpdateMenuFromRecords(void),selectEmptyHook(void),select_refresh_entry(void);

/* Stage select entry: reads the stream mode, resets the select state, copies the
 * default record when mode 3 is active, and installs the handler for the mode. */
/* Stage select entry: reads the stream mode, resets the select state, copies the default record for mode 3, and installs the handler for the mode. */ s32 selectInitForStreamMode(void)
{
  s32 streamMode;
  S_D800A54A4 *selState;
  s32 modeThree;

  streamMode = stream_state[0x5D56];
  selectStateReset(0);
  selState = gSelectState;
  modeThree = 3;
  *(void **)((u8 *)selState + 0x1F4) = (u8 *)selState + 0x204;
  if (streamMode == modeThree)
  {
    __builtin_memcpy((S_D800A54A4 *)((u8 *)selState + 0x204), &D_800A54A4, 11);
  }
  selectSetItem(streamMode, 0, selState);
  if (streamMode == 2)
  {
    *(Fn *)((u8 *)gSelectState + 0x288) = selectUpdateMenuFromRecords;
  }
  else if (streamMode == 1)
  {
    *(Fn *)((u8 *)gSelectState + 0x288) = selectEmptyHook;
  }
  else if (streamMode == modeThree)
  {
    *(Fn *)((u8 *)gSelectState + 0x288) = select_refresh_entry;
  }
  return 0;
}
