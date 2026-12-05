#include "common.h"

extern u32 osRomBase;
extern char rom_read_assert_file[];
extern char rom_read_assert_msg[];
s32 emptyAssertHook(void *, void *, s32);

/* Reads one 32-bit word from cartridge ROM at romOffset (relative to osRomBase) through the
 * uncached window into *dst, after waiting for PI to go idle. Asserts when dst is NULL.
 * Always returns 0. */
s32 osPiRawReadIo(s32 romOffset, s32 *dst)
{
  s32 *dstWord;
  s32 romAddr;
  romAddr = romOffset;
  dstWord = dst;
  if (dstWord == NULL)
  {
    emptyAssertHook(rom_read_assert_file, rom_read_assert_msg, 0x3D);
  }
  while ((*((vu32 *) 0xA4600010)) & 3)
  {
  }

#ifdef PORT
  *dstWord = *((s32 *) (uintptr_t) (((*((u32 *) &osRomBase)) | romAddr) | 0xA0000000));
#else
  *dstWord = *((s32 *) (((*((u32 *) &osRomBase)) | romAddr) | 0xA0000000));
#endif
  do { } while (0);
  return 0;
}
