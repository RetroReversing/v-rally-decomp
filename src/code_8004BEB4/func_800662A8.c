#include "common.h"

s32 asset_list_teardown();
s32 records_restore_from_order();
s32 selectResetText();
s32 select_arm_if_clear();
extern void *gSelectState;
extern s8 gStreamPhase;
extern char stream_state[];
extern s32 league_season_setup;
extern s32 updateSelectedMenuEntry;

/* Ends the current stream phase: marks it done, installs the two select-screen callbacks,
 * clears the asset-list flag and tears the asset list down. Returns 1. */
/* Ends the current stream phase: marks it done, installs the two select-screen callbacks, clears the asset-list flag and tears the asset list down. Returns 1. */ s32 streamEndPhase(s32 textArg0, s32 textArg1)
{
  char *selectState;
  s16 *listFlag;
  if (gSelectState)
  {
    select_arm_if_clear();
    selectResetText(textArg0, textArg1);
    gStreamPhase = 2;
    listFlag = (s16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0x22);
    selectState = (char *) gSelectState;
    *((s32 **) (selectState + 0x288)) = &league_season_setup;
    *((s32 **) (((char *) gSelectState) + 0x28C)) = &updateSelectedMenuEntry;
    *listFlag = 0;
    asset_list_teardown(*((void **) (stream_state + 0x32F2)));
    records_restore_from_order();
    return 1;
  }
  else
  {
    select_arm_if_clear();
    selectResetText(textArg0, textArg1);
    gStreamPhase = 2;
    listFlag = (s16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0x22);
    selectState = (char *) gSelectState;
    *((s32 **) (selectState + 0x288)) = &league_season_setup;
    *((s32 **) (((char *) gSelectState) + 0x28C)) = &updateSelectedMenuEntry;
    *listFlag = 0;
    asset_list_teardown(*((void **) (stream_state + 0x32F2)));
    records_restore_from_order();
    return 1;
  }
}
