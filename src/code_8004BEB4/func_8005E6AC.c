#include "common.h"

extern s32 gCountdownTicks; extern u32 gRecordTimeScale; extern u8 gSecondsFormat[]; extern u8 stream_state[];void *textObjGet(u32); extern s32 group_set_color(void *,u8,u8,u8,s32); void draw_palette_sprite(void *, s16, s16, void *); extern s32 format_to_buffer(s32 *,u8 *,s32);

/* Counts the timer down by one tick per call (once it reaches zero it stops the timer
 * entry), then formats the seconds value into a string and draws it with text object 5. */
/* Counts the countdown down one tick per call (stopping the timer entry at zero), then formats the seconds left into a string and draws it with text object 5. */ void drawCountdownTimer(void)
{
 s32 textLen;
 u8 *streamEntry;
 u8 *timerEntry;
 s32 ticksLeft;
 void *timerText;
 u32 secondsLeft;

 streamEntry = *(u8 **)(stream_state + 0x325A);
 timerEntry = *(u8 **)(streamEntry + 0x10) + *(s16 *)(streamEntry + 2) * 20;
 if (gCountdownTicks > 0)
 {
  ticksLeft = gCountdownTicks - 1;
  gCountdownTicks = ticksLeft;
  if (ticksLeft == 0)
  {
   *(s32 *)(timerEntry + 0x10) = 1;
   *(s16 *)(streamEntry + 4) = 0;
  }
 }
 else
 {
  *(s32 *)(timerEntry + 0x10) = 1;
 }
 secondsLeft = gCountdownTicks / gRecordTimeScale;

 format_to_buffer(&textLen, gSecondsFormat, secondsLeft & 0xffff);
 timerText = textObjGet(5);
 group_set_color(timerText, *((u8 *)timerText + 0xB), *((u8 *)timerText + 0xC), *((u8 *)timerText + 0xD), *((u8 *)timerText + 0xE));
 draw_palette_sprite((void *)(timerText), (s16)(*(s16 *)((u8 *)timerText + 6)), (s16)(*(s16 *)((u8 *)timerText + 8)), (void *)(&textLen));
}
