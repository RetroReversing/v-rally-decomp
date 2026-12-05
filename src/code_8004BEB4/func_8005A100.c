#include "common.h"

typedef struct PoolNode
{
  void *next;
} PoolNode;
typedef struct PoolGroup
{
  void *next;
  char pad4[0x28 - 4];
  void *subs;
  char pad2C[0x4C - 0x2C];
  u8 nsub;
} PoolGroup;
typedef struct SelectState
{
  void *list0;
  void *tail0;
  s32 count0;
  void *grp;
  void *grp_tail;
  s32 count1;
  void *list2;
  void *tail2;
  s32 count2;
  void *list3;
  void *tail3;
  s32 count3;
  char pad30[0x222 - 0x30];
  s16 sel;
  char pad224[0x294 - 0x224];
  void (*cb)(void);
} SelectState;
extern void freeStreamSlotNodes(s32);
extern void poolFreeLinkedNodes(void);
extern void stream_list_free_all(void);
extern void heapFreeBlock(void *);
extern SelectState *gSelectState;

/* Resets the select pools: runs and clears the pending callback, frees every
 * group with its sub-nodes, then frees the three node lists and zeroes their
 * counts and tails. Finally it calls the module reset helpers. */
void resetSelectPools(void)
{
  s32 subRemaining;
  PoolGroup *group;
  PoolGroup *nextGroup;
  PoolNode *node;
  s32 remaining;
  PoolNode *freeNode;
  if (gSelectState->cb != NULL)
  {
    gSelectState->cb();
    gSelectState->cb = NULL;
  }
  remaining = gSelectState->count1;
  gSelectState->sel = -1;
  if (remaining != 0)
  {
    nextGroup = gSelectState->grp;
    while (remaining--)
    {
      group = nextGroup;
 do { subRemaining = group->nsub; nextGroup = group->next; } while (0);
      node = group->subs;
      if (subRemaining != 0)
      {
        while (subRemaining--)
        {
          freeNode = node;
          node = freeNode->next;
          heapFreeBlock(freeNode);
        }

      }
      heapFreeBlock(group);
    }

    gSelectState->count1 = 0; gSelectState->grp_tail = NULL;
  }
  remaining = gSelectState->count0;
  if (remaining != 0)
  {
    node = gSelectState->list0;
    while (remaining--)
    {
      freeNode = node;
      node = freeNode->next;
      heapFreeBlock(freeNode);
    }

    gSelectState->count0 = 0;
    gSelectState->tail0 = 0;
  }
  remaining = gSelectState->count2;
  if (remaining != 0)
  {
    PoolNode *r = gSelectState->list2;
    while (remaining--)
    {
      PoolNode *t = r;
      r = t->next;
      heapFreeBlock(t);
    }

    gSelectState->count2 = 0;
    gSelectState->tail2 = 0;
  }
  remaining = gSelectState->count3;
  if (remaining != 0)
  {
    PoolNode *r = gSelectState->list3;
    while (remaining--)
    {
      PoolNode *t = r;
      r = t->next;
      heapFreeBlock(t);
    }

    gSelectState->count3 = 0;
    gSelectState->tail3 = 0;
  }
  freeStreamSlotNodes(1);
  freeStreamSlotNodes(4);
  poolFreeLinkedNodes();
  stream_list_free_all();
}
