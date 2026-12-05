#include "common.h"

extern u8 *gRecords;
extern char gOrderState[];
extern char stream_state[];

/* Finds the node in the list at gOrderState+0x73F0 whose id matches this car's kind (+0xA8 owner),
 * then sets the car's value at +0x7A from that node's record slot. Does nothing if no node matches. */
/* Finds the order node whose kind matches this car's kind (+0xA8 owner) and sets the car's +0x7A value from that node's record slot; does nothing if no node matches. */ void setCarSlotOffset(void *car)
{
  void *carOwner;
  u32 kind;
  char *orderList;
  s32 kindStep;
  s32 slotValue;
  s16 baseOffset;
  void *node;
  u8 *slotPtr;
  carOwner = *((void **) (((u8 *) car) + 0xA8));
  node = *((void **) (((u8 *) carOwner) + 0x24));
  if (node != NULL)
  {
    kind = *((u32 *) (((u8 *) (*((void **) (((u8 *) (*((void **) (((u8 *) carOwner) + 0x24)))) + 0x6C)))) + 8));
    if (kind >= 2)
    {
      kindStep = -1;
      baseOffset = (*((u16 *) (((u8 *) (*((void **) (((u8 *) carOwner) + 0x178)))) + 0xA))) + 6;
    }
    else
    {
      kindStep = 1;
      baseOffset = (*((u16 *) (((u8 *) (*((void **) (((u8 *) carOwner) + 0x178)))) + 0xA))) + 0x10;
    }
    orderList = gOrderState + 0x73F0;
    *((s16 *) (((u8 *) car) + 0xE)) = baseOffset;
    for (node = *(*((void ***) orderList)); node != NULL; node = *((void **) (((u8 *) node) + 4)))
    {
      if ((*((s32 *) (((u8 *) (*((void **) (((u8 *) node) + 0x6C)))) + 8))) == (kind + kindStep))
      {
        break;
      }
    }

    if (node != NULL)
    {
      slotPtr = ((u8 *) ((gRecords + ((*((u8 *) ((gRecords + (*((s32 *) (((u8 *) (*((void **) (((u8 *) node) + 0x48)))) + 0x2C)))) + 0x32))) * 0x28)) + (*((u16 *) (((u8 *) car) + 0x78))))) + 0x44;
      slotValue = *slotPtr;
      if (slotValue < 0x41)
      {
        *((s16 *) (((u8 *) car) + 0x7A)) = slotValue - 0x16;
      }
      else
        if (1)
      {
        *((s16 *) (((u8 *) car) + 0x7A)) = slotValue - 0x41;
      }
    }
  }
}
