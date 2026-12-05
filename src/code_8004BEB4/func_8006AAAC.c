#include "common.h"

void *obj_get_owner(s32);
extern s32 gSceneSlot0;

/* Copies a rectangle of 16-bit pixels from a 320-pixel-wide source image into the scene's 320-pixel-wide
 * buffer (obj_get_owner of gSceneSlot0), at the same position. rect is {x, y, width, height}. */
/* Copies a rect of 16-bit pixels from a 320-pixel-wide source image into the scene buffer at the same position; rect is {x, y, width, height}. */ void copyImageRect(u16 *srcImage, s16 *rect)
{
  s16 buf[8];
  s32 dstRowOffset;
  u8 *dstImage;
  s32 colIdx;
  s32 rowIdx;
  s32 dstColIdx;
  u16 pixel;
  s32 srcOffset;
  dstImage = obj_get_owner(gSceneSlot0);
  rowIdx = 0;
  if (rect[3] > 0)
  {
    dstRowOffset = 0;
    do
    {
      colIdx = 0;
      if (rect[2] > 0)
      {
        dstColIdx = dstRowOffset;
        do
        {
          srcOffset = (((rect[1] + rowIdx) * 0x140) + rect[0] + colIdx) * 2;
          pixel = *(u16 *)(srcOffset + (u8 *)srcImage);
          *((u16 *) (dstImage + ((dstColIdx + colIdx) * 2))) = *(u16 *)(srcOffset + (u8 *)srcImage);
          colIdx += 1;
        }
        while (colIdx < rect[2]);
      }
      rowIdx += 1;
      dstRowOffset += 0x140;
    }
    while (rowIdx < rect[3]);
  }
}
