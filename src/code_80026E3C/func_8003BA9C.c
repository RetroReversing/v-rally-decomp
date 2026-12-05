#include "common.h"

extern void *gRecords;
/* Copies a position value from the linked sub-record into obj+0x7A, adding 4 when the global mode word is 2. */ /* Copies a value from the linked sub-record into obj+0x7A, adding 4 when the global mode word is 2. */ void setHudIconPosFromLink(void *obj)
{
  s32 posValue;
  u16 *modePtr;
  void *subRec;
  subRec = *((void **) (((s8 *) (*((void **) (((s8 *) obj) + 0xA8)))) + 0x24));
  if (subRec != NULL)
  {
    modePtr = (u16 *) (((s8 *) gRecords) + 0xE);
    posValue = *((s32 *) (((s8 *) (*((void **) (((s8 *) subRec) + 0x5C)))) + 0x60));
    *((s16 *) (((s8 *) obj) + 0x7A)) = (s16) posValue;
    if ((*modePtr) == 2)
    {
      *((s16 *) (((s8 *) obj) + 0x7A)) = (s16) (posValue + 4);
    }
  }
}
