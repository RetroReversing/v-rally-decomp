#include "common.h"

#ifdef PORT
static inline u8 *__repair_pointer_bits(void *value)
#else
static inline int __repair_pointer_bits(void *value)
#endif
{
  #ifdef PORT
  return (u8 *)value;
#else
  return (int)value;
#endif
}

typedef struct Node
{
  s32 x0;
  s32 x4;
  s32 x8;
  s32 xc;
  s32 x10;
  s32 x14;
  u16 x18;
  u16 x1a;
  u16 x1c;
  s32 x20;
  s16 x24[2];
  u8 b28[20];
} Node;

typedef struct Control
{
  Node *node;
  s16 state;
  s16 enabled;
} Control;

typedef struct
{
  u8 pad00[0x24];
  s32 x24;
  s32 x28;
  s32 x2c;
  u8 pad30[0x20];
  s32 inited;
  u8 *table;
  u8 pad58[0x10];
  Control *ctrl;
  u8 pad6c[0x1e];
  u16 first_idx;
} Ctx;

extern void *poolAlloc(s32, s32);

/* Per-frame update of one recorder control. state 3 starts a new segment: it allocates a
 * 60-byte node and fills its start/end coordinates from the table entries at idx and
 * first_idx. state 0 appends one 8-byte record to the node, or ends the segment once the
 * node's record slot is used up (skipRecord flags that case, so no record is written). */
void pathRecorderStep(Ctx *ctx, s32 recTime, s32 byte8, s32 byte9, s32 byteA, s32 byteB, s32 idx)
{
  u8 *rec = 0;
#ifdef PORT
  u8 *tableBase;
#else
  s32 tableBase;
#endif
  s32 skipRecord = 0;
#ifdef PORT
  u8 *q;
#else
  s32 q;
#endif
  s32 firstOffset;
  s32 tableOffset;
  s32 zFirst;
  s32 zCur;
  s32 unusedEb;
  Node *node;
  Control *control;
  if (ctx->inited == 0)
  {
    ctx->ctrl = poolAlloc(1, 8);
    ctx->ctrl->enabled = 1;
    ctx->ctrl->state = 3;
    ctx->inited = 1;
  }
  control = ctx->ctrl;
  if (control->state == 3)
  {
    control->state = 0;
    node = poolAlloc(1, 60);
    node->x0 = (*((s16 *) ((idx * 6) + ctx->table))) + ctx->x24;
    tableOffset = idx * 6;
    node->x4 = (*((s16 *) (ctx->table + ((idx * 6) + 2)))) + ctx->x28;
    node->x8 = (*((s16 *) (ctx->table + (tableOffset + 4)))) + ctx->x2c;
    tableBase = __repair_pointer_bits(ctx->table);
    q = tableBase;
    firstOffset = (idx - ctx->first_idx) * 6;
    node->xc = (*((s16 *) (firstOffset + q))) - (*((s16 *) ((idx * 6) + q)));
    q = __repair_pointer_bits(ctx->table);
    node->x10 = (*((s16 *) ((((idx - ctx->first_idx) * 6) + q) + 2))) - (*((s16 *) (((idx * 6) + q) + 2)));
    q = __repair_pointer_bits(ctx->table);
    zFirst = *((s16 *) ((((idx - ctx->first_idx) * 6) + q) + 4));
    zCur = *((s16 *) ((tableOffset + q) + 4));
    rec = ((u8 *) node) + 0x1c;
    node->x18 = 1;
    node->x1a = 0;
    node->x14 = zFirst - zCur;
    control->node = node;
  }
  else
    if (control->state == 0)
  {
    node = control->node;
    rec = ((u8 *) node) + 0x1c;
    if ((*((u16 *) rec)) == 0)
    {
      rec = ((u8 *) node) + 0x28;
      node->x20 = 4;
      node->x18++;
    }
    else
    {
      skipRecord = 1;
    }
  }
  else
  {
    skipRecord = 1;
  }
  if (skipRecord == 0)
  {
    *((s16 *) rec) = 5;
    *((s32 *) (rec + 4)) = 0;
    *((s16 *) (rec + 2)) = 1;
    rec[8] = byte8;
    rec[9] = byte9;
    unusedEb = (rec[0xa] = byteA);
    rec[0xb] = byteB;
    *((s32 *) (rec + 0xc)) = recTime;
  }
}
