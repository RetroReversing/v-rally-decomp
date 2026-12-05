#include "common.h"

extern u8 gWorkSlots[];
void readMenuInput();
void workSlotDoneNoop();
s32 workSlotInit();

/* Initialises the five 0x24-byte work slots in gWorkSlots, each with the two callbacks. */
void workSlotsInitAll(void)
{
  u8 i;

  for (i = 0; i < 5; i++) {
    workSlotInit(gWorkSlots + i * 0x24, readMenuInput, workSlotDoneNoop);
  }
}
