#include "common.h"

extern unsigned int stream_free_all_blocks();
extern void select_copy_entry_label(s32, s32);
extern void carSelectRefreshScreen(void);
extern u8 *gSelectState;
extern u8 gStreamPhase;
extern u8 stream_state[];

/* Resets the select-screen state: installs the update handler at +0x288, sets the mode byte
 * gStreamPhase to 3, and sets the select-screen field +0x228 to the current entry's
 * timing value minus an offset chosen by the stream record's mode (+0x1E). */
/* Resets the car select screen: installs the refresh handler, sets the stream phase to 3, and sets the select timing from the current entry minus an offset chosen by the stream record's mode. */ s32 initCarSelectScreen(s32 menu, s32 slot)
{
  u8 *selState;
  u8 *streamState;
  u8 *streamRecord;
  u8 *entry;
  s32 entryIdx;
  s32 timingOffset;
  void **handler;
  s32 mode;

  timingOffset = 0;
  stream_free_all_blocks();
  select_copy_entry_label(menu, slot);
  selState = gSelectState;
  streamState = *((u8 **) (stream_state + 0x325A));
  handler = (void **) (selState + 0x288);
  *handler = carSelectRefreshScreen;
  entryIdx = *((s16 *) (streamState + 2));

  gStreamPhase = 3;
  entry = (*((u8 **) (streamState + 0x10))) + 20 * entryIdx;
  streamRecord = *((u8 **) (stream_state + 0x32F2));
  mode = *((u16 *) (streamRecord + 0x1E));
  switch (mode)
  {
    case 0:
      timingOffset = 25;
      break;

    case 1:
    case 2:
    case 3:
    case 4:
      timingOffset = 15;
      break;

    case 5:
      timingOffset = 38;
      break;
  }

  *((u8 *) (gSelectState + 0x228)) = entry[0xE] - timingOffset;
  return 1;
}
