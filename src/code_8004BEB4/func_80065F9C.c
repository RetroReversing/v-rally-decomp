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

/* Select-screen setup: frees the saved block in gSelectBuffer if there is one, runs the setup chain
 * selectResetText, installs three state handlers in the select state (+0x288, +0x28C, +0x290) and stores the
 * last record index (count at record block +0xF, minus one) at +0x228. Returns 0. */
s32 selectScreenSetup(int arg0, s32 arg1)
{
  char *state;
  char *countPtr;

  select_arm_if_clear();
  if (gSelectBuffer != 0)
  {
    heapFreeBlock(gSelectBuffer);
    gSelectBuffer = 0;
  }
  selectResetText(arg0, arg1);
  state = (char *) gSelectState;
  countPtr = ((char *) (*((void **) (stream_state + 0x32F2)))) + 0xF;
  *((s32 **) (((char *) gSelectState) + 0x288)) = &rebuildCarEntryLists;
  *((s32 **) (((char *) gSelectState) + 0x28C)) = &selectRefreshEntryState;
  *((s32 **) (state + 0x290)) = &resetSelectView;
  *((s8 *) (((char *) gSelectState) + 0x228)) = (s8) ((*((u8 *) countPtr)) - 1);
  return 0;
}
