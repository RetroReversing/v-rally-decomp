#include "common.h"

extern volatile int gHeapBusy;

/* Spins until the heap is no longer marked busy. */
void waitHeapNotBusy(void)
{
    s32 *flag;

    flag = &gHeapBusy;
    if ((*flag) == 1)
    {
        do
        {
        }
        while (gHeapBusy == 1);
    }
}
