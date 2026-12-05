#include "common.h"

extern unsigned short D_800C730C;
extern unsigned short D_800C34F8;
extern int D_800C7824;
extern int D_800B68EC;
s32 alSynSetPan(void *, s32, u8);
s32 alSynSetVol(void *, s32, s16, s32);
extern char gOrderState[];
extern char stream_state[];

/* Refreshes the synth volume and pan of one voice (arg0 is the voice record, arg1 its index).
 * Volume is the product of the voice's level fields, scaled by the master volume of the voice's
 * bank and clamped to 0x7FFF. Only calls alSynSetVol / alSynSetPan when the value has changed. */
/* Refreshes the synth volume and pan of one voice, calling alSynSetVol/alSynSetPan only when the value changed. */ void voiceRefreshVolPan(void *voice, s32 voiceIndex)
{
  u32 bankMaster;
  u32 value;
  u8 unusedTemp;
  u8 pan;
  value = ((u32) ((((*((u8 *) (((char *) voice) + 0xB4))) * (*((u8 *) (((char *) voice) + 0xBC)))) * (*((u8 *) (((char *) voice) + 0xB3)))) * (*((s16 *) (((char *) voice) + 0x96))))) >> 0xD;
  if (value > 0x7FFFU)
  {
    value = 0x7FFF;
  }
  if ((*((u16 *) (((char *) voice) + 0x9E))) == 0)
  {
    bankMaster = D_800C730C; }
  else
  {
    bankMaster = D_800C34F8;
  }
  value = (u32) (value * bankMaster);
  value = value >> 0xF;
  if ((*((s32 *) (((char *) voice) + 0xC))) != (-1))
  {
    *((s32 *) (((char *) voice) + 0x18)) = 0;
  }
  if (value != (*((u16 *) (((char *) voice) + 0x98))))
  {
    if (D_800B68EC)
    {
      *((u16 *) (((char *) voice) + 0x98)) = value;
      alSynSetVol(gOrderState + 0x2304, D_800C7824 + (voiceIndex * 0x1C), (s16) value, 0xF4240 / ((s32) D_800B68EC));
    }
    else
    {
      *((u16 *) (((char *) voice) + 0x98)) = value;
      alSynSetVol(gOrderState + 0x2304, D_800C7824 + (voiceIndex * 0x1C), (s16) value, 0xF4240 / ((s32) D_800B68EC));
    }
  }
  pan = *((u8 *) (((char *) voice) + 0xB5));
  if (pan != (*((u8 *) (((char *) voice) + 0xB6))))
  {
    if (D_800C730C)
    {
      value = (((s32) (pan * (*((s16 *) (((char *) voice) + 0xA8))))) >> 7) & 0x7F;
      *((u8 *) (((char *) voice) + 0xB6)) = value;
      alSynSetPan(gOrderState + 0x2304, D_800C7824 + (voiceIndex * 0x1C), (u8) value);
    }
    else
    {
      value = (((s32) (pan * (*((s16 *) (((char *) voice) + 0xA8))))) >> 7) & 0x7F;
      *((u8 *) (((char *) voice) + 0xB6)) = value;
      alSynSetPan(gOrderState + 0x2304, D_800C7824 + (voiceIndex * 0x1C), (u8) value);
    }
  }
  value = (u16) value;
}
