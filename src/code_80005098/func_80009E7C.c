#include "common.h"

extern u8 gOrderState[];
extern s32 gOrderSlot;

/* Flips the 0/1 order slot and copies the entry at the old slot's mirror into the new one. */
void orderSwapSlot(void)
{
  s32 *slotPtr;
  s32 oldSlot;
  s32 byteOff;
  s32 entry;
  ((void (*)(void)) (*((void **) (gOrderState + 0x11F4))))();
  slotPtr = &gOrderSlot;
  oldSlot = *slotPtr;
  *slotPtr = 1 - oldSlot;
  byteOff = gOrderSlot * 4;
  entry = *((s32 *) ((((u8 *) slotPtr) - (-byteOff)) - 0x10));
  slotPtr -= 2;
  *((s32 *) (((u8 *) slotPtr) + byteOff)) = entry;
}
