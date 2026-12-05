#include "common.h"

s32 findObjectById(s32);
s32 objComputeViewAngles(s32, s32);
s32 drawSpriteSegments(s32, s32);

/* Looks up the object for 1-based slot number (slot & 0xFF) with id ((slot-1)*2)|1, then passes it and value to objComputeViewAngles and drawSpriteSegments. */
/* Finds the object for a 1-based slot number and computes its view angles and draws its sprite segments. */ void drawEntrySlot(s32 view, s32 slotNum)
{
    s32 obj;

    obj = findObjectById((((slotNum & 0xFF) - 1) * 2) | 1);
    objComputeViewAngles(obj, view);
    drawSpriteSegments(obj, view);
}
