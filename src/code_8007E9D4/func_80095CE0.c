#include "common.h"

s32 osDisableInt();
s32 osRestoreInt();
s32 func_80091920();
extern void *D_800A255C;
extern char gOrderState[];
extern char stream_state[];

/* Initialises the record at stream_state+0x5D5E (type 2, status 0xA5000000 and the fields that follow),
 * sets up its 0x60-byte block, links it as the head of D_800A255C, stores it at gOrderState+0x72A8 and returns it. */
void *pushStreamRecord(void)
{
  s32 irqState;
  void *node;
  void *rec;
  void *prevHead;
  char *link;
  rec = stream_state + 0x5D5E;
  *((s8 *) (stream_state + 0x5D5E)) = 2;
  *((s32 *) (stream_state + 0x5D66)) = 0xA5000000;
  *((s8 *) (stream_state + 0x5D5F)) = 3;
  *((s8 *) (stream_state + 0x5D62)) = 6;
  *((s8 *) (stream_state + 0x5D60)) = 6;
  *(stream_state + 0x5D61) = 2;
  *((s8 *) (stream_state + 0x5D63)) = 1;
  *((s32 *) (stream_state + 0x5D6A)) = 0;
  func_80091920(rec + 0x10, 0x60);
  node = rec - 4;
  irqState = osDisableInt();
  prevHead = D_800A255C;
  D_800A255C = node;
  link = ((char *) rec) + (-4);
  *((void **) (gOrderState + 0x72A8)) = node;
  *((void **) link) = prevHead;
  osRestoreInt(irqState);
  return node;
}
