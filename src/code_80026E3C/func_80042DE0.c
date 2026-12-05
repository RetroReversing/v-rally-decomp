#include "common.h"

extern char gGameState[];
extern char gOrderState[];

/* Rebuilds the five-slot table of list entries, then walks slot 4 down to slot 0,
   adding each entry's weight into the running total of the entry it links to. */
void raceRebuildSlotWeights(void)
{
  void *slot[5];
  u16 i;
  char *node;
  char *stateTbl;
  char *entry;
  s32 slotIdx;
  char *cur;
  s32 t1;
  s32 val;
  s32 sum;
  char *base4;
  s32 five;
  char *stateTbl2;
  s32 one;
  s32 *list;
  i = 0;
  do
  {
    slot[i] = NULL;
    i++;
  }
  while (i < 5);
  list = *((s32 **) (gOrderState + 0x73F0));
  node = *((char **) list);
  if (node != NULL)
  {
    stateTbl = gGameState + 0x6C00;
    do
    {
      entry = *((char **) (node + 0x6C));
      slotIdx = *((s32 *) (entry + 8));
      val = (*((u8 *) stateTbl)) * 4;
      if ((*((s32 *) ((val + (*((char **) entry))) - 4))) == 0)
      {
        slot[slotIdx] = node;
      }
      node = *((char **) (node + 4));
    }
    while (node != NULL);
  }
  cur = slot[4];
  if (cur != NULL)
  {
    t1 = 4;
    five = 5;
    stateTbl2 = gGameState + 0x6C00;
    one = 1;
    do
    {
      if ((*(*((s32 **) (cur + 0x48)))) == five)
      {
        cur = *((char **) (cur + 0x6C));
        base4 = *((char **) cur);
        base4 += 4;
        sum = *((s32 *) (cur + 0xC));
        val = *((s32 *) (cur + 4));
        if ((*((s32 *) ((base4 + ((*((u8 *) stateTbl2)) * 4)) - 8))) == 0)
        {
          slotIdx = *((s32 *) (cur + 8));
          if (((u32) slotIdx) >= 5)
          {
            slotIdx = 4;
          }
          if (((u32) one) < ((u32) slotIdx))
          {
            i = 1;
            do
            {
              node = slot[i];
              i++;
              if (node != NULL)
              {
                sum += *((s32 *) ((*((char **) (node + 0x6C))) + 0xC));
              }
            }
            while (((u32) i) < ((u32) slotIdx));
          }
          *((s32 *) ((base4 + ((*((u8 *) stateTbl2)) * 4)) - 8)) = val + sum;
        }
      }
      val = t1 - 1;
      t1 = val;
      cur = slot[(u16) val];
    }
    while (cur != NULL);
  }
}
