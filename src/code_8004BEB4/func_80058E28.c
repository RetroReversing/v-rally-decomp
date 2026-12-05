#include "common.h"

typedef struct Cfg
{
  u8 pad[0x22B];
  s8 ctrl;
} Cfg;
extern Cfg *gSelectState;
extern u32 gMenuHeldBits;
extern u16 gMenuHoldFrames;
extern u8 gMenuRepeating;
extern u32 gRecordTimeScale;
extern u8 gPadCount;
extern u8 gLastInputPad;
extern s8 input_get_stick_axis(u8, s32);
extern s32 input_get_buttons(u8);

/* Turns the selected pad's stick and buttons into the menu input bits in the
 * return value (1=left, 2=right, 4=up, 8=down, 0x10/0x20/0x80 buttons). Stick
 * direction is used when the stick is past its dead zone. A held direction only
 * repeats after a delay, and the repeat rate is taken from gRecordTimeScale. */
/* Turns the selected pad's stick and buttons into the menu input bits in the return value (1=left, 2=right, 4=up, 8=down, 0x10/0x20/0x80 buttons). Stick direction is used when the stick is past its dead zone. A held direction only repeats after a delay, and the repeat rate is taken from gRecordTimeScale. */ s32 readMenuInput(void)
{
  u8 pad[8];
  s32 ctrlIdx;
  s32 stickBits;
  s32 result;
  s32 anyPadSelected;
  s8 ctrl;
  s32 buttons;
  s32 pressedBits;
  s32 tmp;
  s8 i;
  s32 stickX;
  s32 stickY;
  u16 holdFrames;
  result = 0;
  stickY = 0;
  ctrlIdx = gSelectState->ctrl;
  stickX = 0;
  i = 0;
  result = i;
  ctrl = ctrlIdx;
  anyPadSelected = ctrlIdx >= 0;
  loop1:
  tmp = gPadCount;
  if ((tmp = i < tmp))
  {
    if ((anyPadSelected & (pressedBits = ctrlIdx == i)) || (ctrlIdx < 0))
    {
      stickX = input_get_stick_axis(i, 0x10000);
      stickY = input_get_stick_axis(i, 0x20000);
    }
    i++;
    if (!(stickY | stickX))
    {
      goto loop1;
    }
  }

  stickBits = 0;
  if (stickX >= 0x50)
  {
    stickBits = 0x800;
  }
  else
    if (stickX < (-0x4F))
  {
    stickBits = 0x400;
  }
  if (stickY >= 0x60)
  {
    stickBits |= 0x100;
  }
  else
    if (stickY < (-0x5F))
  {
    stickBits |= 0x200;
  }
  buttons = 0;
  i = 0;
  stickX = (s8) ctrl;
  anyPadSelected = stickX >= 0;
  loop2:
  tmp = gPadCount;
  if ((tmp = i < tmp))
  {
    if ((anyPadSelected & (tmp = stickX == i)) || (stickX < 0))
    {
      pressedBits = input_get_buttons(i);
      buttons |= pressedBits;
      if (pressedBits)
      {
        gLastInputPad = i;
      }
    }
    i++;
    if (!buttons)
    {
      goto loop2;
    }
  }

  if (buttons == 0)
  {
    buttons = stickBits;
  }
  for (i = 0; i < 32; i++)
  {
    if ((buttons & (1 << i)) == (1 << i))
    {
      buttons &= 1 << i;
      break;
    }
  }

  if (buttons)
  {
    if (gMenuHeldBits == 0)
    {
      gMenuHoldFrames = 0;
      gMenuHeldBits = buttons;
    }
    else
      if (gMenuHeldBits == buttons)
    {
      holdFrames = ++gMenuHoldFrames;
      if (!gMenuRepeating)
      {
        if (holdFrames == ((gRecordTimeScale * 3) >> 2))
        {
          gMenuRepeating = 1;
          gMenuHoldFrames = 0;
        }
        else
        {
          buttons = 0;
        }
      }
      else
        if (holdFrames == (gRecordTimeScale / 6))
      {
        gMenuHoldFrames = 0;
      }
      else
      {
        buttons = 0;
      }
    }
    else
    {
      gMenuHeldBits = buttons;
      gMenuHoldFrames = 1;
      gMenuRepeating = 0;
    }
  }
  else
  {
    gMenuHeldBits = 0;
    gMenuHoldFrames = 0;
    gMenuRepeating = 0;
  }
  if (buttons & 0x800)
  {
    result |= 1;
  }
  if (buttons & 0x400)
  {
    result |= 2;
  }
  if (buttons & 0x200)
  {
    result |= 4;
  }
  if (buttons & 0x100)
  {
    result |= 8;
  }
  if (buttons & 0x4000)
  {
    result |= 0x20;
  }
  if (buttons & 0x8000)
  {
    result |= 0x10;
  }
  if (buttons & 0x1000)
  {
    result |= 0x80;
  }
  return result;
}
