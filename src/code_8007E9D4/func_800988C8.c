#include "common.h"

extern u8 gNumberBuf[];
extern u8 *gDigitChars;
extern s64 __udivdi3(s64, s64);
extern s64 __umoddi3(s64, s64);

/* Formats an unsigned 64-bit value in base `base`, writing the digits backwards into
 * the end of gNumberBuf. Returns a pointer to the first digit. */
/* Formats an unsigned 64-bit value in base `base`, writing the digits backwards into the end of gNumberBuf, and returns a pointer to the first digit. */ u8 *formatU64Digits(s64 value, s32 base)
{
  u8 *digitPtr = gNumberBuf;
  s64 valueCopy;
  union
  {
    s64 q;
    struct
    {
      s32 hi;
      u32 lo;
    } w;
  } y;
  s32 baseHi = base >> 31;
  vu32 digitIndex;

  do
  {
    {
      y.w.lo = base;
      valueCopy = value;
      y.w.hi = baseHi;
      digitIndex = (s32) __umoddi3(value, (s64)base);
      digitPtr--;
    }
    *digitPtr = gDigitChars[digitIndex];
    value = __udivdi3(value, (s64)base);
  }
  while (value != 0);
  return digitPtr;
}
