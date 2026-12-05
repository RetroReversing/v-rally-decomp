#include "common.h"

extern u8 *gControllerInputContext;

/* Stores two bytes into the controller context entry for slotIndex (20-byte entries):
   the pair at +0x5E/+0x60 for flag 0x20000, or at +0x63/+0x65 for flag 0x10000. */
void controllerSetSlotBytes(s32 slotIndex, s32 flagBits, s8 firstByte, s8 secondByte)
{
  unsigned short entryOffset;
  if (flagBits == 0x20000)
  {
    u8 *ctxBase = gControllerInputContext;
    entryOffset = (slotIndex & 0xFF) * 0x14;
    *((s8 *) ((ctxBase + entryOffset) + 0x5E)) = firstByte;
    *((s8 *) ((gControllerInputContext + entryOffset) + 0x60)) = secondByte;
  }
  else if (flagBits == 0x10000)
  {
    u8 *ctxBase = gControllerInputContext;
    entryOffset = (slotIndex & 0xFF) * 0x14;
    *((s8 *) ((ctxBase + entryOffset) + 0x63)) = firstByte;
    *((s8 *) ((gControllerInputContext + entryOffset) + 0x65)) = secondByte;
  }
}
