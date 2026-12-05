#include "common.h"

s32 cont_port_is_connected(s32, s32);
s32 contCmdSetRate();
extern s32 gPadFlags;
extern void *gRaceCtx;
extern u8 gOrderState[];
extern char stream_state[];
static inline int inline_fn(u8 **obj)
{
  return (*((s32 *) (*obj))) * 0x10;
}

/* Tries to start the voice in slot *(obj+0x48) with the value arg2; returns early if
 * the slot is busy, the pad input is blocked, or the state says not to start. */
/* Starts the order slot that obj's slot index selects, unless the race, pad or slot state blocks it; resets the slot when the port connection changed. */ void tryStartOrderSlot(u8 *obj, s32 channel, s32 value)
{
  s32 slot;
  s32 slotOff;
  u8 portConnected;
  if ((*((u16 *) ((*((u8 **) (stream_state + 0x32F2))) + 0x1E))) == 7)
  {
    return;
  }
  if (gPadFlags & 0x800)
  {
    return;
  }
  slot = *((s32 *) (*((u8 **) (obj + 0x48))));
  if (slot >= 4)
  {
    return;
  }
  if ((*((u8 *) (((u8 *) gRaceCtx) + 0x384))) != 0)
  {
    return;
  }
  if ((*((s32 *) ((*((u8 **) (obj + 0x6C))) + 0x34))) != 0)
  {
    return;
  }
  slotOff = slot << 4;
  if (gOrderState[0x239D + slotOff] != 0)
  {
    return;
  }
  if ((*((s32 *) (obj + 0x14))) & 0x100)
  {
    return;
  }
  portConnected = gOrderState[0x239C + slotOff];
  if (portConnected != cont_port_is_connected(slot & 0xFF, 2))
  {
    *((u8 *) ((gOrderState + 0x239D) + inline_fn((u8 **) (obj + 0x48)))) = 1;
    *((s32 *) ((gOrderState + 0x2394) + inline_fn((u8 **) (obj + 0x48)))) = 0;
  }
  slotOff = (*((s32 *) (*((u8 **) (obj + 0x48))))) << 4;
  if (gOrderState[0x239D + slotOff] != 0)
  {
    return;
  }
  if ((*((s32 *) ((gOrderState + 0x2394) + slotOff))) != 0)
  {
    return;
  }
  *((s32 *) ((gOrderState + 0x2394) + slotOff)) = 1;
  *((u16 *) ((gOrderState + 0x2392) + inline_fn((u8 **) (obj + 0x48)))) = 0;
  *((u8 *) ((gOrderState + 0x2390) + inline_fn((u8 **) (obj + 0x48)))) = value;
  contCmdSetRate(*((u8 *) ((*((u8 **) (obj + 0x48))) + 3)), 2, channel & 0xFF);
}
