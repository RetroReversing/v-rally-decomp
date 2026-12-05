#include "common.h"

/* Sets up the two league result slots: picks a winner flag for each from the current
 * select state and the stored entry, then draws both slots through select_propagate_values. */
extern unsigned char D_800C7112;
extern int gLeague;
void *selectGetEntry(u32);
s32 slotSetSelected();
void select_propagate_values(s32, u32, u32);
s32 select_flag_4000_set();
s32 recordSetByte9();
extern void *gSelectState;
extern char stream_state[];
/* Sets up the two league result slots: picks a winner flag for each from the current select state and the stored entry, then draws both slots through select_propagate_values. */ void setLeagueResultSlots(void)
{
  s32 propMode;
  s8 winFlag;
  void *slotEntry;
  s32 hasEntry;
  slotEntry = selectGetEntry(1);
  hasEntry = select_flag_4000_set();
  winFlag = 0;
  if (hasEntry != 0)
  {
    propMode = 1;
    if ((D_800C7112 & 3) == (*((u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0xE))))
    {
      winFlag = 1;
      propMode = 0;
    }
  }
  else
  {
    propMode = 1;
  }
  recordSetByte9(gLeague, 1, winFlag);
  *((s8 *) (((char *) slotEntry) + 0x41)) = winFlag;
  select_propagate_values(1, propMode, *((s32 *) (((char *) gSelectState) + 0x14)));
  slotEntry = selectGetEntry(2);
  if ((*((u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0x38))) != 0)
  {
    winFlag = 1;
    propMode = 0;
  }
  else
  {
    winFlag = 0;
    propMode = 1;
  }
  recordSetByte9(gLeague, 2, winFlag);
  *((s8 *) (((char *) slotEntry) + 0x41)) = winFlag;
  slotSetSelected(2, ((u16) (*((u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0x20)))) >= 8U);
  select_propagate_values(2, propMode, *((s32 *) (((char *) gSelectState) + 0x14)));
}
