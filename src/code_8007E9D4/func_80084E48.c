#include "common.h"

extern u8 *gControllerInputContext;

/* Stores per-controller values for one entry of the controller input context (0x14-byte entries).
   kind 0x20000 writes the high half of packed at +0x5C, valB at +0x5D and valA at +0x5F; kind 0x10000
   writes the high half of packed at +0x61, valA at +0x62 and +0x64. */
void controllerSetEntryValues(s32 index, s32 kind, s8 valA, s8 valB, s32 packed)
{
  unsigned short entryOff;
  s32 packedHi = ((u16 *) (&packed))[1];
  if (kind == 0x20000)
  {
    u8 *base = gControllerInputContext;
    if (1)
    {
      entryOff = (index & 0xFF) * 0x14;
      *((s8 *) ((base + entryOff) + 0x5F)) = valA;
      *((s8 *) ((gControllerInputContext + entryOff) + 0x5C)) = packedHi;
    }
    *((s8 *) ((gControllerInputContext + entryOff) + 0x5D)) = valB;
  }
  else
    if (kind == 0x10000)
  {
    u8 *base = gControllerInputContext;
    entryOff = (index & 0xFF) * 0x14;
    *((s8 *) ((base + entryOff) + 0x64)) = valA;
    *((s8 *) ((gControllerInputContext + entryOff) + 0x61)) = packedHi;
    *((s8 *) ((gControllerInputContext + entryOff) + 0x62)) = valA;
  }
}
