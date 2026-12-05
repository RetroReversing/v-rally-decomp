#include "common.h"

s32 selectFlushStreamRecord();
extern void *gSelectState;
extern char sHudSlotTileIndex[];
extern char D_800A1684[];
extern char stream_state[];

/* Stores the packed tile order 0x75834210 in the selected stream record, clears its 0x10 flag and
 * flushes it with selectFlushStreamRecord(0x19, 0). Then unpacks the order's nibbles, lowest first,
 * into the two 8-entry tile tables. */
s32 selectApplyTileOrder(void)
{
  s32 tableIdx;
  int recOffset;
  s32 n;
  s8 nibble;
  u32 packed;
  void *streamRec;
  packed = 0x75834210;
  recOffset = (*((s8 *) (((char *) gSelectState) + 0x22A))) * 0x28;
  *((s32 *) (((char *) ((*((void **) (stream_state + 0x32F2))) + recOffset)) + 0x68)) = 0x75834210;
  streamRec = (*((void **) (stream_state + 0x32F2))) + ((*((s8 *) (((char *) gSelectState) + 0x22A))) * 0x28);
  *((u8 *) (((char *) streamRec) + 0x48)) &= 0xEF;
  selectFlushStreamRecord(0x19, 0);
  n = 0;
  do
  {
    nibble = packed & 0xF;
    tableIdx = n & 0xFF;
    n += 1;
    *(sHudSlotTileIndex + tableIdx) = nibble;
    *(D_800A1684 + tableIdx) = nibble;
    packed = packed >> 4;
  }
  while (((u32) (n & 0xFF)) < 8U);
  return 0;
}
