#include "common.h"

s32 cont_port_is_connected(s32, s32);
s32 controllerSlotCompleteRequest();
extern char gOrderState[];

/* Updates the timers for the 4 controller ports in gOrderState+0x2390. Each 16-byte entry holds:
 * limit (u8, +0), count (u16, +2), active flag (s32, +4), kind (u8, +0xC), and the new kind to
 * store (u8, +0xD). A port whose kind changed is restarted; an active port counts up and is
 * stopped when the count reaches its limit. */
void updateControllerPortTimers(void)
{
  s32 restartKind;
  s32 entryBase;
  u8 port;
  u8 portIdx;
  s32 entryOff;
  s32 entry;

  port = 0;
  restartKind = 1;
  entryBase = (s32)(gOrderState + 0x2390);
  do
  {
    portIdx = port;
    entryOff = portIdx << 4;
    if (*((u8 *)(gOrderState + 0x239C + entryOff)) != cont_port_is_connected(portIdx, 2))
    {
      *((u8 *)(gOrderState + 0x239D + entryOff)) = restartKind;
      *((s32 *)(gOrderState + 0x2394 + entryOff)) = 0;
    }
    if (*((s32 *)(gOrderState + 0x2394 + entryOff)) != 0)
    {
      entry = entryOff + entryBase;
      *((s16 *)(entry + 2)) = *((u16 *)(gOrderState + 0x2392 + entryOff)) + 1;
      if (*((u8 *)(gOrderState + 0x2390 + entryOff)) <= *((u16 *)(gOrderState + 0x2392 + entryOff)))
      {
        *((s32 *)(gOrderState + 0x2394 + entryOff)) = 0;
        controllerSlotCompleteRequest(portIdx, 2, 0);
      }
    }
    port++;
  } while (port < 4);
}
