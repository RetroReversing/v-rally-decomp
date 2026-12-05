#include "common.h"

void updateMaxExtent(void *list, s32 *n);

/* Walks the object's part record list: each record adds its value to *extentX or *extentY (by
 * type), tracks the highest record index, and stores the count in obj+0xA and adds it to *total. */
void objSumPartExtents(u8 *obj, s32 *extentX, s32 *extentY, s32 *total)
{
  struct { s32 n; s32 pad[2]; } scratch;
#define maxIndex scratch.n
  u8 *partInfo;
  s32 recCount;
  s32 *recs;
  u16 *cmdPtr;
  s32 idx;
  if ((*((s16 *) (obj + 0x8))) != (-1))
  {
    partInfo = *((u8 **) (obj + 0x18));
    recCount = *((u16 *) (partInfo + 0x10));
    maxIndex = 0;
    recs = *((s32 **) (partInfo + 0x14));
    idx = 0;
    if (recCount != 0)
    {
      ;
      do
      {
        /* port: the cases of the console's jump table (jtbl_800A41A0). The matched C had 0 and 1 here, which
           compile to the same code but a different table: no slot got its vertex records. */
        switch ((u32) (((u16 *) (((u8 *) recs) + 4))[1] - 0x18))
        {
          case 11:
            *extentY += ((u16 *) (((u8 *) recs) + 4))[0];
            break;
          case 2:
          case 6:
            *extentX += ((u16 *) (((u8 *) recs) + 4))[0];
            break;
          case 0:
          case 4:
            break;
          default:
            while (1)
          {
          }
        }
        updateMaxExtent(recs, &maxIndex);
        cmdPtr += 4;
        recs += 2;
      }
      while ((++idx) < recCount);
    }
    { s32 n = maxIndex + 1; maxIndex = n;
      *((s16 *) (obj + 0xA)) = n;
      *total += n;
    }
  }
}
