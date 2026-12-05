#include "common.h"

static inline int __repair_inline_sum(int left, int right)
{
  return left + right;
}

#define CUR_EVENT (*(RaceObj **)(stream_state+0x32F2))
extern u8 stream_state[];
void markStreamSlotsByTag(s32);
typedef struct 
{
  u8 pad[42];
  u16 flags;
  u32 word;
} RaceObj;

/* Rebuilds the 8-byte per-slot table at stream_state+0x327E from the current
 * event object's flag bits, then queues the matching entries for the HUD. */
/* Rebuilds the 8-byte per-slot table at stream_state+0x327E from the current event's flag bits, then queues the matching entries for the HUD. */ void hudRebuildSlotTable(void)
{
  u8 i;
  u8 tier;
  s32 flags;
  s32 w;
  s32 tagBase;
  s32 tagOff;
  s32 bit;
  s32 tagBase2;
  i = 0;
  do
  {
    stream_state[0x327E + i] = 0;
    i++;
  }
  while (i < 8);
  i = 0;
  do
  {
    stream_state[0x327E + i] |= 1;
    i++;
  }
  while (i < 8);
  flags = CUR_EVENT->flags;
  w = flags & 0x1000;
  tier = w != 0;
  if (flags & 0x2000)
  {
    tier++;
  }
  if (flags & 0x4000)
  {
    tier++;
  }
  switch ((u8) tier)
  {
    case 3:
      markStreamSlotsByTag(15);
      markStreamSlotsByTag(16);
      markStreamSlotsByTag(17);

    case 2:
      markStreamSlotsByTag(9);
      markStreamSlotsByTag(10);
      markStreamSlotsByTag(11);
      markStreamSlotsByTag(12);
      markStreamSlotsByTag(13);
      markStreamSlotsByTag(14);

    case 1:
      markStreamSlotsByTag(4);
      markStreamSlotsByTag(5);
      markStreamSlotsByTag(6);
      markStreamSlotsByTag(7);
      markStreamSlotsByTag(8);

    case 0:
      markStreamSlotsByTag(0);
      markStreamSlotsByTag(1);
      markStreamSlotsByTag(2);
      markStreamSlotsByTag(3);

  }

  tagBase = 18;
  i = 0;
  bit = 1;
  tagBase2 = 42;
  for (; i < 12; i++)
  {
    if ((CUR_EVENT->flags & (bit << i)) == (bit << i))
    {
      if (i < 8)
      {
        tagOff = i * 2;
        tagOff += i;
        tagOff = __repair_inline_sum(tagBase, tagOff);
        markStreamSlotsByTag(tagOff);
        markStreamSlotsByTag(tagOff + 1);
        markStreamSlotsByTag(tagOff + 2);
      }
      else
      {
        tagOff = i - 8;
        tagOff = tagOff * 2;
        markStreamSlotsByTag(__repair_inline_sum(tagBase, tagOff + 24) & 65534);
        tagOff = __repair_inline_sum(tagBase2, tagOff);
        markStreamSlotsByTag((tagOff + 1) & 65535);
        tagOff += 2;
        markStreamSlotsByTag(tagOff & 65534);
      }
    }
  }

  if ((CUR_EVENT->word & 0x3000000) == 0x3000000)
  {
    i = 0;
    do
    {
      stream_state[0x327E + i] = 255;
      i++;
    }
    while (i < 8);
  }
}
