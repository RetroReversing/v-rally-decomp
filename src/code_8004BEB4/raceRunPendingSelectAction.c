#include "common.h"

extern u8 gPendingSelectAction;
extern u8 gOrderState[];
extern u8 stream_state[];
void raceResetObjSlot(void *, s32);
void orderListClearFlags(void);

/* Runs the pending select action for the current list node, then clears the action and
 * calls orderListClearFlags. Case 3 falls through into case 2 when the list is not a single entry. */
/* Runs the pending select action (gPendingSelectAction) for the current list node, then clears the action and calls orderListClearFlags. Case 3 falls through into case 2 when the list is not a single entry. */ void raceRunPendingSelectAction(void)
{
  void **listHead = *((void ***) (gOrderState + 0x73F0));
  s32 action = gPendingSelectAction;
  s32 one = 1;
  void *node = (void *) (*listHead);
  switch (action)
  {
    case 0:
      return;

    case 1:
      raceResetObjSlot(node, 0);
      break;

    case 3:
      if ((*((u16 *) ((*((void **) (stream_state + 0x32F2))) + 0xE))) == one)
    {
      raceResetObjSlot(node, 0);
      break;
    }
      raceResetObjSlot(node, 0);

    case 2:
      node = *((void **) (node + 4));
      if (((*((u16 *) ((*((void **) (stream_state + 0x32F2))) + 0x1E))) == 0) && ((*((u16 *) ((*((void **) (stream_state + 0x32F2))) + 0x1A))) == one))
    {
      node = *((void **) (node - -4));
    }
      raceResetObjSlot(node, 1);
      break;

  }

  gPendingSelectAction = 0;
  orderListClearFlags();
}
