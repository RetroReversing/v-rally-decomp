#include "common.h"

typedef struct 
{
  u8 pad0[0x22C];
  u8 current;
  u8 frame;
} VRQueueHead;
typedef struct 
{
  u8 pad0[0x44];
  s32 count;
  u8 pad1[0x94];
  s32 x;
  u8 pad2[0x48];
  s32 y;
} VRItem;
typedef struct 
{
  u8 pad0[0xE4];
  s32 results[256];
} VRResultBlock;
typedef struct 
{
  u8 pad0[0x134];
  s32 values[256];
} VRValueBlock;
extern VRQueueHead *gSelectState;
extern u8 sResourcePathNames;
s32 resolvePath(u8 *);
s32 streamLoadEntryFlush(s32, void *);
s32 rectSetCreate(s32);
void rectSetSetScale(s32, f32, f32, f32);
void rectSetSetItemPos(s32, s32, s32);
void fontSetColor(void *, s32, s32, s32, u8);

/* Queues one result rect per entry of the item (three entries per group, 0xE4
 * bytes each), stores them in the current queue slot and advances the frame. */
void hudQueueItemRects(VRItem *item)
{
  s32 i;
  s32 count;
  s32 entryOff;
  unsigned int a1;
  count = item->count;
  i = 0;
  if (count > 0)
  {
    s32 limit = count;
    do
    {
      i += 3;
    }
    while (((u8) i) < limit);
  }
  resolvePath(&sResourcePathNames);
  i = 0;
  *((u8 *) ((((u8 *) gSelectState) + 0xD0) - (-(gSelectState->frame * 2)))) = gSelectState->current;
  *((s8 *) ((((u8 *) gSelectState) + 0xD1) - (-(gSelectState->frame * 2)))) = item->count / 3;
  if ((item->count / 3) > 0)
  {
    do
    {
      entryOff = ((u8) i) * 0xE4;
      a1 = entryOff + 0x4C;
      ((VRValueBlock *) gSelectState)->values[gSelectState->current] = streamLoadEntryFlush(6, ((u8 *) item) + a1);
      ((VRResultBlock *) gSelectState)->results[gSelectState->current] = rectSetCreate(((VRValueBlock *) gSelectState)->values[gSelectState->current]);
      rectSetSetScale(((VRResultBlock *) gSelectState)->results[gSelectState->current], 1.0f, 1.0f, 1.0f);
      i++;
      #ifdef PORT
      rectSetSetItemPos(((VRResultBlock *) gSelectState)->results[gSelectState->current], *((s32 *) (((u8 *) item + entryOff) + 0xDC)), *((s32 *) (((u8 *) item + entryOff) + 0x128)));
#else
      rectSetSetItemPos(((VRResultBlock *) gSelectState)->results[gSelectState->current], *((s32 *) ((entryOff + ((s32) item)) + 0xDC)), *((s32 *) ((entryOff + ((s32) item)) + 0x128)));
#endif
      #ifdef PORT
      fontSetColor((void *)(uintptr_t)(((VRResultBlock *) gSelectState)->results[gSelectState->current]), (s32)(200), (s32)(200), (s32)(200), (u8)(255));
#else
      fontSetColor((void *)(((VRResultBlock *) gSelectState)->results[gSelectState->current]), (s32)(200), (s32)(200), (s32)(200), (u8)(255));
#endif
      gSelectState->current++;
    }
    while (((u8) i) < (item->count / 3));
  }
  gSelectState->frame++;
}
