#include "common.h"

/* Updates one sequence group: calls the handler of each active member entry,
 * then the group's own handler. Groups are 0x14 bytes, members 0xC bytes. */
/* Updates the current group of a sequence: calls the handler of each active member entry, then the group's own handler. Groups are 0x14 bytes, members 0xC bytes. */ void updateCurrentSequenceGroup(u8 *seq)
{
  u8 *curGroup;
  u8 memberIdx;
  s32 slotNum;
  curGroup = (*((u8 **) (seq + 0x10))) + ((*((s16 *) (seq + 2))) * 0x14);
  memberIdx = 0;
  if (curGroup[0xC] != 0)
  {
    do
    {
      ;
      if (((*((void (**)(s32, s32, s32)) ((*((u8 **) (curGroup + 8))) + (memberIdx * 0xC)))) != NULL) && (((*((u8 **) (curGroup + 8))) + (memberIdx * 0xC))[0xA] != 0))
      {
        slotNum = memberIdx + curGroup[0xD];
        (*((void (**)(s32, s32, s32)) ((*((u8 **) (curGroup + 8))) + (memberIdx * 0xC))))(slotNum == curGroup[0xE], slotNum, memberIdx);
      }
      memberIdx++;
    }
    while (memberIdx < curGroup[0xC]);
  }
  if ((*((void (**)()) curGroup)) != NULL)
  {
    (*((void (**)()) curGroup))();
  }
}
