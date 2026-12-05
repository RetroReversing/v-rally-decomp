#include "common.h"

s32 format_time_text(s32, void *);
extern u8 gTimeModeChars[];

/* Refreshes a HUD timer digit from its linked target. The time is read from the target's
 * table at +0x6C, indexed by the digit position at +0x76. The HUD flag at +0x80 bit 2
 * marks a digit that shows blank. When the time is zero, the digit shows blank (0xE). */
/* Refreshes a HUD timer digit from its linked target's time table, indexed by the digit position. The digit shows blank (0xE) when the time is zero; the HUD flag at +0x80 bit 2 marks a blank digit. */ void refreshHudTimerDigit(void *digit)
{
  u8 *timeSlot;
  s32 digitPos;
  s32 blankCode;
  u16 modeIdx;
  s32 hudFlags;
  void *timerSrc;

  timerSrc = *(void **)((char *)*(void **)((char *)digit + 0xA8) + 0x24);
  if (timerSrc != NULL)
  {
    timeSlot = *(u8 **)(*(u8 **)((char *)timerSrc + 0x6C));
    digitPos = *(u16 *)((char *)digit + 0x76);
    timeSlot = timeSlot + digitPos * 4;
    if (*(s32 *)((char *)timerSrc + 0x14) & 0x100)
    {
      *(s32 *)((char *)digit + 0x80) |= 4;
    }
    if (*(u16 *)((char *)digit + 0x78) == 0)
    {
      format_time_text(*(s32 *)timeSlot, gTimeModeChars);
    }
    blankCode = 0xE;
    if (*(s32 *)timeSlot != 0)
    {
      modeIdx = *(u16 *)((char *)digit + 0x78);
      hudFlags = *(s32 *)((char *)digit + 0x80);
      *(s16 *)((char *)digit + 0x7A) = (s16)(gTimeModeChars[modeIdx] - 0x30);
      *(s32 *)((char *)digit + 0x80) = hudFlags & ~4;
      return;
    }
    *(s16 *)((char *)digit + 0x7A) = blankCode;
    *(s32 *)((char *)digit + 0x80) |= 4;
  }
}
