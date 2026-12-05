#include "common.h"

/* Car table entry, 0x44 bytes each. Offsets from the matched code. */
typedef struct CarEntry {
  u8 pad00[8];
  u16 flags;
  s16 active;
  s16 unk0C;
  u8 pad0E[0x44 - 0x0E];
} CarEntry;

extern void *gCarEntryTable;
extern s32 gOrderState;
extern s32 stream_state;

/* Updates the car table for the object list at gOrderState. Each object's car index
   (at obj+0x48, a pointer to an s32) selects a CarEntry. The first branch handles the
   player's object when the first-player flag is clear; cars with index below 5 get
   active = 1, the 0x0200 flag cleared, and the field at 0x0C zeroed. */
/* Updates the car table for the object list at gOrderState: marks cars with index below 5 active, clears flag 0x0200, and zeroes the field at 0x0C. */ void updateCarTableActiveFlags(void *obj)
{
  char *__repair_addr;
  char *new_var2;
  s32 carIndex;
  s32 carIndex2;
  char *new_var;
  void *temp_v0;
  void *temp_v0_2;
  void *node;
  void *carTable;
  if ((*((u16 *) (((char *) (*((void **) (((char *) (&stream_state)) + 0x32F2)))) + 0x1E))) == 0)
  {
    if ((*((u16 *) (((char *) (*((void **) (((char *) (&stream_state)) + 0x32F2)))) + 0x1A))) == 1)
    {
      carIndex = *(*((s32 **) (((char *) obj) + 0x48)));
      if (carIndex < 5)
      {
        __repair_addr = (char *) (gCarEntryTable + (carIndex * 0x44));
        *((s16 *) (((char *) __repair_addr) + 0xA)) = 1;
        temp_v0 = gCarEntryTable + ((*(*((s32 **) (((char *) obj) + 0x48)))) * 0x44);
        *((u16 *) (((char *) temp_v0) + 8)) = (u16) ((*((u16 *) (((char *) temp_v0) + 8))) & 0xFDFF);
        new_var = ((char *) obj) + 0x48;
        temp_v0_2 = ((char *) (gCarEntryTable + ((*(*((s32 **) new_var))) * 0x44))) + 0xC;
        *((s16 *) temp_v0_2) = 0;
      }
    }
    else
    {
      goto block_5;
    }
  }
  else
  {
    block_5:
    if (((*((s32 *) (((char *) (&gOrderState)) + 0x2410))) & 0x0200FFFF) != 0x02000001)
    {
      node = *(*((void ***) (((char *) (&gOrderState)) + 0x73F0)));
      if (node != NULL)
      {
        carTable = gCarEntryTable;
        do
        {
          carIndex2 = *(*((s32 **) (((char *) node) + 0x48)));
          if (carIndex2 < 5)
          {
            new_var2 = ((char *) (carTable + (carIndex2 * 0x44))) + 0xA;
            *((s16 *) new_var2) = 1;
            temp_v0_2 = carTable + ((*(*((s32 **) (((char *) node) + 0x48)))) * 0x44);
            *((u16 *) (((char *) temp_v0_2) + 8)) = (u16) ((*((u16 *) (((char *) temp_v0_2) + 8))) & 0xFDFF);
            { char *__repair_store_address = (char *)carTable; __repair_store_address += ((*(*((s32 **) (((char *) node) + 0x48)))) * 0x44); *(s16 *)(__repair_store_address + 0xC) = 0; }
          }
          node = *((void **) (((char *) node) + 4));
        }
        while (node != NULL);
      }
    }

  }
}
