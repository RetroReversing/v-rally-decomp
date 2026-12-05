#include "common.h"

extern u8 stream_state[];
extern u8 gOrderState[];
s32 getRecordRank(s32 arg0);

/* Resets the stream controller: clears the two u16 counters at stream state +0x6E60/+0x6E62,
 * sets the top-byte mask and bit 26 of the u32 at +0x6E76, and rewrites the u16 control
 * register at +0x6E5E (bits 0x44, 0x2000 and 0x8000 manipulated). */
void streamResetControl(void)
{
  u32 word;
  u32 mask;
  u32 ctrl;
  u32 bits;
  vu16 *reg = (vu16 *) (stream_state + 0x6e5e);
  word = *((u32 *) (stream_state + 0x6e76));
  mask = 0xf0ffffff;
  *((u16 *) (stream_state + 0x6e60)) = 0;
  *((u16 *) (stream_state + 0x6e62)) = 0;
  word &= mask;
  ctrl = *reg;
  word |= 0x04000000;
  ctrl &= 0xff44;
  ctrl |= 0x44;
  bits = ctrl | 0x2000;
  *reg = ctrl;
  bits &= 0x2044;
  ctrl &= 0x7fff;
  *((u32 *) (stream_state + 0x6e76)) = word;
  *reg = ctrl;
  *((u16 *) (stream_state + 0x6e5e)) = bits;
}
