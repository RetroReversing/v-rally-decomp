#include "common.h"

typedef struct 
{
  s32 x;
  s32 y;
  s32 z;
  s32 w;
} Vec4_80046804;
extern void (*gZoneEntryHandlers[])(u8 *, s32, u8 *, s32);

/* Zone trigger for one car against a zone. When the car is within range of the zone's
 * centre, it sets this car's bit in the zone's flag word; if the car is moving towards the
 * zone and the bit was not yet set, it runs each of the zone's entry handlers (u16 handler,
 * u16 arg, s32 size, data) once. Moving away clears the bit. */
void checkZoneTrigger(u8 **zoneRef, u8 *car)
{
  Vec4_80046804 dv;
  Vec4_80046804 carPos;
  Vec4_80046804 dd;
  s32 unused[2];
  s32 *zone;
  s32 carBit;
  u16 bitWord;
  s32 t;
  s32 i;
  s32 bitShift;
  u8 *entry;
  zone = (s32 *) (*zoneRef);
  carPos.x = *((s32 *) ((*((u8 **) (car + 0x80))) + 0x2B8));
  carPos.z = *((s32 *) ((*((u8 **) (car + 0x80))) + 0x2C0));
  dd.x = carPos.x - zone[0];
  dd.z = carPos.z - zone[2];
  if (((u32) (((dd.x >> 4) * (dd.x >> 4)) + ((dd.z >> 4) * (dd.z >> 4)))) < 50000)
  {
    carBit = 1;
    bitShift = (u16) (((*((u16 *) ((*((u8 **) (car + 0x48))) + 0x2E))) * 2) | 1);
    i = 0;
    if (bitShift > 0)
    {
      do
      {
        carBit = (carBit & 0xFFFF) << 1;
        i++;
      }
      while (i < bitShift);
    }
    dv.x = carPos.x - zone[0];
    dv.y = carPos.y - zone[1];
    dv.z = carPos.z - zone[2];
    t = (carBit & 0xFFFF) << 1;
    bitWord = t;
    if (((dv.x * zone[3]) + (dv.z * zone[5])) < 0)
    {
      if (((*((u16 *) (((u8 *) zone) + 0x1A))) & t) == bitWord)
      {
        i = 0;
        entry = ((u8 *) zone) + 0x1C;
        if (i < (*((u16 *) (((u8 *) zone) + 0x18))))
        {
          loop:
          gZoneEntryHandlers[*((u16 *) entry)](entry + 8, *((u16 *) (entry + 2)), car, 0);

          i++;
          entry += (*((s32 *) (entry + 4))) + 8;
          if (i < (*((u16 *) (((u8 *) zone) + 0x18))))
          {
            goto loop;
          }
        }
      }
      *((u16 *) (((u8 *) zone) + 0x1A)) = ((*((u16 *) (((u8 *) zone) + 0x1A))) | carBit) & (~bitWord);
    }
    else
    {
      *((u16 *) (((u8 *) zone) + 0x1A)) = ((*((u16 *) (((u8 *) zone) + 0x1A))) | bitWord) & (~carBit);
    }
  }
}
