#include "common.h"

void slotSetSelected();
extern char stream_state[];

/* Reports the current select state to the slot (slot 3). Mode 2 reports one of two
 * halves, the first time it is set; mode 1 reports both halves at once. */
s32 selectReportState(void)
{
    u16 *selState;
    s32 slotIndex;
    s32 selected;

    selState = *(u16 **)(stream_state + 0x32F2);
    if (selState[7] == 2)
    {
        if (selState[0xC] != 0)
            return 0;
        slotIndex = 3;
        if (selState[0xD] != 0)
        {
            selState[0xC] = 1;
            selected = 1;
        }
        else
        {
            selState[0xD] = 1;
            selected = 0;
        }
    }
    else if (selState[7] == 1)
    {
        slotIndex = 3;
        selected = 1;
        selState[0xC] = 1;
        selState[0xD] = 1;
    }
    else
        return 0;
    slotSetSelected(slotIndex, selected);
    return 0;
}
