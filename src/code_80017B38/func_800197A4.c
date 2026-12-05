#include "common.h"

typedef struct 
{
  u8 *data;
  u16 count;
} Obj197;
typedef struct 
{
  u16 a;
  u16 mask;
} MaskEnt;
extern s16 gSlotArgOffsets[][17];
extern MaskEnt gSlotMasks[][17];
extern u8 gDarkMode;
extern u16 gTrackFlags;
void objEmitModelVerts(void *, void *, void *, s32, void *);

/* Draws each enabled slot of obj: a slot is skipped when its entry in the
 * mode table is negative, when the caller's mask doesn't select it, or when
 * the hide bits in gTrackFlags turn it off (slots 3-6 and 9-11; labels follow jtbl_800A41F8). Each slot's arguments
 * are offset by its entry in gSlotArgOffsets. */
/* Draws each enabled slot of slotObj; slots are skipped by mode table, caller mask, or hide bits in gTrackFlags. */ void drawEnabledSlots(Obj197 *slotObj, s32 *slotPos, void *drawCtx, s32 drawParam, u32 mask, s32 *slotMaskPos)
{
  s32 i;
  s16 argOffset;
  int slotStride;
  for (i = 0; i < slotObj->count; i++)
  {
    if (gSlotArgOffsets[gDarkMode][i] < 0)
    {
      continue;
    }
    if (!(mask & gSlotMasks[gDarkMode][i].a))
    {
      continue;
    }
    switch (i)
    {
      case 3: case 5:
        if (gTrackFlags & 0x8000)
      {
        continue;
      }
        break;

      case 4: case 6:
        if (gTrackFlags & 0x4000)
      {
        continue;
      }
        break;

      case 10:
        if (gTrackFlags & 0x800)
      {
        continue;
      }
        break;

      case 11:
        if (gTrackFlags & 0x2000)
      {
        continue;
      }
        break;

      case 9:
        if (gTrackFlags & 0x1000)
      {
        continue;
      }
        break;

      case 7:

      case 8:
        break;

    }

    slotStride = i * 0x24;
    argOffset = gSlotArgOffsets[gDarkMode][i];
    objEmitModelVerts(slotObj->data + slotStride, slotPos + argOffset, drawCtx, drawParam, slotMaskPos + argOffset);
  }

}
