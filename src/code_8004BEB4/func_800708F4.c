#include "common.h"

s32 resetRaceState();
s32 orderLoadPacketSlots();
s32 select_set_text_default();
s32 select_state_init_hooks();
extern void *gSelectState;
extern u8 gSelectMode;
extern char gSelectLabels[];
extern char gOrderState[];
extern char stream_state[];
extern s32 finish_race_results;
extern s32 best_times_select_update;

/* Select-screen update step. In mode 1 it refreshes the flag byte and runs the mode-1
 * path; otherwise it sets up the mode-0 path and installs the select-screen callbacks.
 * Then it copies the flag word into the byte at stream_state+0x7F50. */
s32 selectScreenUpdate(s32 arg0, s32 arg1)
{
  u16 *itemFlags;
  char **itemList;
  if (gSelectMode == 1)
  {
    *((u8 *) (gOrderState + 0x7FC9)) = (u8) (((u16) (*((u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0x20)))) >= 8U);
    resetRaceState((gOrderState + 0x7FC9) - 0x219);
    *((s32 *) (((char *) (*((void **) (((char *) (*((void **) (((char *) (((*((s16 *) (((char *) (*((void **) (stream_state + 0x325A)))) + 2))) * 0x14) + (*((char **) (((char *) (*((void **) (stream_state + 0x325A)))) + 0x10))))) + 8)))) + 4)))) + 0x2C)) = 7;
    select_state_init_hooks(arg0, arg1);
  }
  else
  {
    orderLoadPacketSlots();
    itemFlags = (u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0x20);
    itemList = (char **) (((char *) (*((void **) (stream_state + 0x325A)))) + 0x10);
    *itemFlags = (u16) (((*((u8 *) (gOrderState + 0x7FC9))) != 0) * 8);
    *((s32 *) (((char *) (*((void **) (((char *) (*((void **) (((char *) (((*((s16 *) (((char *) (*((void **) (stream_state + 0x325A)))) + 2))) * 0x14) + (*itemList))) + 8)))) + 4)))) + 0x2C)) = 3;
    select_set_text_default(&gSelectLabels);
    *((s32 **) (((char *) gSelectState) + 0x288)) = &finish_race_results;
    *((s32 **) (((char *) gSelectState) + 0x28C)) = &best_times_select_update;
  }
  *((s8 *) (stream_state + 0x7F50)) = (s8) (*((u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0x20)));
  return 0;
}
