#include "common.h"

s32 selectResetText();
s32 select_arm_if_clear();
s32 heapFreeBlock();
extern void *gSelectState;
extern s32 gSelectBuffer;
extern char stream_state[];
extern s32 rebuildCarEntryLists;
extern s32 selectRefreshEntryState;
extern s32 resetSelectView;

/* Resets the select screen: frees the cached block at gSelectBuffer, resets the select text, installs the three
 * select callbacks in gSelectState and stores the stream count minus one at +0x228. */
s32 selectScreenReset(int arg0, s32 arg1)
{
  char *sel;
  char *countPtr;

  select_arm_if_clear();
  if (gSelectBuffer != 0)
  {
    heapFreeBlock(gSelectBuffer);
    gSelectBuffer = 0;
  }
  selectResetText(arg0, arg1);
  sel = (char *) gSelectState;
  countPtr = ((char *) (*((void **) (stream_state + 0x32F2)))) + 0xF;
  *((s32 **) (((char *) gSelectState) + 0x288)) = &rebuildCarEntryLists;
  *((s32 **) (((char *) gSelectState) + 0x28C)) = &selectRefreshEntryState;
  *((s32 **) (sel + 0x290)) = &resetSelectView;
  *((s8 *) (((char *) gSelectState) + 0x228)) = (s8) ((*((u8 *) countPtr)) - 1);
  return 0;
}
