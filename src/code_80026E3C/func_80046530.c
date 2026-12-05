#include "common.h"

u32 getCounterValue();
void voice_queue_add_slot(s32);
s32 soundEventStartStream();
s32 streamIsBusy();
extern s32 gPadFlags;
extern char stream_state[];
typedef struct 
{
  s32 pad0[4];
  s32 a10;
  s32 a14;
  u32 a18;
  void *a1C;
} Sub70;

/* Handles an event record `evt` for object `obj`. Skipped when the global flags
 * or the object's own flags say so. Otherwise, if `obj` is eligible and the event
 * has a higher priority than the current owner of its sub-slot (the owner is
 * `slot->a1C`), the event claims the slot and its sounds are queued. Clears the
 * claim when the object has no event flag set. */
/* Handles a sound event record for an object: skipped when the global pad flags or the object's own flags block it. Otherwise, if the object is eligible and the event outranks the current owner of its slot (slot->a1C), the event claims the slot and its sounds are queued. Clears the claim when the object has no event flag set. */ void objHandleSoundEvent(u8 *event, s32 arg1, u8 *obj)
{
  u32 unusedWord;
  s32 eventType2;
  char *cfgSlot;
  unsigned int maxPrio;
  u32 score;
  u32 eventType;
  int slotOff;
  u32 prioMask;
  u32 isSpecial;
  Sub70 *slot;
  void *owner;
  if (gPadFlags & 0x800)
  {
    return;
  }
  if ((*((s32 *) (obj + 0x14))) & 0x80)
  {
    return;
  }
  score = getCounterValue(obj);
  maxPrio = 100U;
  if ((*(*((s32 **) (obj + 0x48)))) >= 2)
  {
 return; }
  if (streamIsBusy(obj) == 0)
  {
    return;
  }
  slotOff = 0x14;
  if (!((*((s32 *) (obj + slotOff))) & 0x20))
  {
    slot = *((Sub70 **) (obj + 0x70));
    owner = slot->a1C;
    cfgSlot = stream_state + 0x32F2;
    if (((owner != event) && ((prioMask = (0U - ((u32) (owner != 0))) & maxPrio, prioMask >= slot->a18))) && ((((*((s32 *) event)) & 0xFFFF0000) != 0x06060000) | (score >= 0x50U)))
    {
      eventType = *((s32 *) (event + 4));
      isSpecial = (eventType != 1) & (eventType != 5);
      if (isSpecial)
      {
        if (eventType == 2)
        {
          slot->a14 = event[2];
          (*((Sub70 **) (obj + 0x70)))->a10 = event[3];
        }
        else
        {
          slot->a14 = event[0];
          (*((Sub70 **) (obj + 0x70)))->a10 = event[1];
        }
        isSpecial = 0x7D;
        (*((Sub70 **) (obj + 0x70)))->a18 = isSpecial;
      }
      else
      {
        slot->a10 = 4;
        (*((Sub70 **) (obj + 0x70)))->a14 = event[0];
        (*((Sub70 **) (obj + 0x70)))->a18 = 0x7D;
      }
      (*((Sub70 **) (obj + 0x70)))->a1C = event;
      if ((*((u16 *) ((*((u8 **) cfgSlot)) + 0xE))) < 2U)
      {
        soundEventStartStream(event[1], event[0]);
        if ((*((s32 *) (event + 4))) == 1)
        {
          voice_queue_add_slot(0x13);
          soundEventStartStream(event[3], event[2]);
        }
        eventType2 = *((s32 *) (event + 4));
        if ((eventType2 == 2) | (eventType2 == 5))
        {
          soundEventStartStream(event[3], event[2]);
        }
      }
    }
  }
  else
  {
    (*((Sub70 **) (obj + 0x70)))->a1C = 0;
  }
}
