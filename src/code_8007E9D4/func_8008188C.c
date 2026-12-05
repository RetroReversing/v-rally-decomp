#include "common.h"

extern void *gStreamSeekPos;
extern s32 D_800B7320;
extern s32 D_800B731C;

extern s32 D_800B7300;
extern s32 D_800B7308;
typedef struct VRTransferArgs
{
  s32 a;
  s32 b;
  s32 c;
  s32 d;
  s32 e;
  s32 f;
} VRTransferArgs;
extern VRTransferArgs D_800B0BA8;
void dmaCopyChunks(s32, s32, u32, VRTransferArgs);
void *order_table_search(void *, s32);
s32 streamTransferByMode(void);
s32 allocate_stream_entry(s32);
typedef struct VRLoadState
{
  s32 x0;
  s32 x4;
  s32 x8;
  u8 padC[0x10];
  s32 x1C;
  u8 pad20[0x10];
  u16 x30;
  u16 x32;
  s32 x34;
  s32 x38;
  u8 pad3C[0x24];
  s32 x60;
} VRLoadState;
extern VRLoadState D_800C3338[];
typedef struct VREntry
{
  u8 pad0[0x10];
  s32 x10;
  s32 x14;
  u16 x18;
  u16 x1A;
  s32 x1C;
  s32 x20;
  s32 x24;
  s32 x28;
} VREntry;
static inline static VRLoadState *getState(void *q)
{
  VRLoadState *p;
  int k = 0;
  if (q)
    p = D_800C3338;
  else
    p = D_800C3338 + k;
  return p;
}

/* Looks up the entry for index, copies its timing/position fields into the load
 * state, queues the transfer for the entry's data, then starts the load with
 * flags. Returns the state's x60 field. */
s32 streamLoadEntry(s32 index, s32 flags)
{
  VREntry *entry;
  VRLoadState *state;
  s32 *valPtr;
  entry = (VREntry *)order_table_search(*((void **) 0x800B7308), index);
  state = getState(entry);
  do
  {
    dmaCopyChunks((*((s32 *) 0x800B7300)) + entry->x1C, D_800C3338[0].x0, 0x2000, D_800B0BA8);
    state = getState(entry);
    state->x38 = entry->x10;
    state->x34 = entry->x14;
    state->x32 = entry->x1A;
    state->x30 = entry->x18;
  }
  while (0);
  do
  {
    state->x4 = entry->x28;
    state->x8 = entry->x24;
  }
  while (0);
  valPtr = &entry->x20;
  do
  {
    *((s32 *) 0x800B731C) = entry->x14;
    (*((s32 **) 0x800B7334))[0] = *valPtr;
  }
  while (0);
  do
  {
    ((s32 *) gStreamSeekPos)[1] = entry->x14;
    *((s32 *) 0x800B7320) = entry->x10;
  }
  while (0);
  state->x1C = entry->x1C;
  allocate_stream_entry(flags);
  streamTransferByMode();
  return state->x60;
}
