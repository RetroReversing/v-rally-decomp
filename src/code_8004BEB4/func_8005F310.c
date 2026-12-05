#include "common.h"

extern u32 gSelectStepMode;
extern s32 gSelectStepHandle;
extern s32 D_800A14BC[];
s32 loadStringTable();
s32 object_free_blocks();
s32 slotSetSelected();

/* Steps the select state back one step while it is at least 2: selects the slot for the new step, frees the old handle and reloads it from D_800A14BC for the current step. Always returns 0. */
s32 selectStepBack(s32 slot)
{
  u32 *step;
  step = &gSelectStepMode;
  if (*step >= 2)
  {
    *step = *step - 1;
    slotSetSelected(slot, *step - 1);
    object_free_blocks(gSelectStepHandle);
    gSelectStepHandle = loadStringTable(D_800A14BC[gSelectStepMode]);
  }
  return 0;
}
