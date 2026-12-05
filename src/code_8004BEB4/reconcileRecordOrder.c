#include "common.h"

typedef struct
{
  u8 x[4];
} Four;
extern Four D_800A56F0;
extern u8 *gRecords;
void recordGlyphPack(u8);
void glyph_record_reset(u8);
s32 saveRaceToPak(void);

/* Walks the two-place record order against the saved table. Slots whose name
 * is still blank are free; if the place being filled is free, the new record
 * is written into it, otherwise the two places are swapped. */
void reconcileRecordOrder(void)
{
  u8 inOrder[4];
  u8 freeSlot[4];
  u8 changed;
  s8 pass;
  s8 slot;
  s8 m;
  s8 found;
  s8 *placeOrder;
  u8 *entryNames;
  s8 tmp;
  s8 k;

  *((Four *) inOrder) = D_800A56F0;
  *((Four *) freeSlot) = D_800A56F0;
  changed = 0;
  entryNames = gRecords + 0x44;
  placeOrder = (s8 *) gRecords + 0x32;
  for (pass = 0; pass < 2; pass++)
  {
    for (slot = 0; slot < 4; slot++)
    {
      if (entryNames[slot * 40] < 0x5B)
      {
        freeSlot[slot] = 0;
      }
      for (m = 0; m < 2; m++)
      {
        if (placeOrder[m] == slot)
        {
          inOrder[placeOrder[m]] = 0;
        }
      }
    }
    if (freeSlot[placeOrder[pass]])
    {
      for (slot = 0; slot < 4; slot++)
      {
        if (inOrder[slot] && !freeSlot[slot])
        {
          break;
        }
      }
      if (slot == 4)
      {
        s8 *place = &placeOrder[pass];
        glyph_record_reset(*place);
        entryNames[*place * 40] = 0x50;
        entryNames[*place * 40 + 1] = 0x4C;
        entryNames[*place * 40 + 2] = *place + 0x41;
        recordGlyphPack(*place);
        changed = 1;
      }
      else
      {
        found = slot;
        for (slot = 0; slot < 4 && placeOrder[slot] != found; slot++)
        {
        }
        tmp = placeOrder[pass];
        placeOrder[pass] = found;
        placeOrder[slot] = tmp;
      }
    }
  }
  if (changed)
  {
    saveRaceToPak();
  }
}
