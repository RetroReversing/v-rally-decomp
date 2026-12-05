#include "common.h"

extern void *gZoneEntryHandlers[];
s32 vec3Square(s32 *, s32 *);

typedef struct {
  s32 x;
  s32 y;
  s32 z;
} S_vec3;

/* Checks whether the target (arg1's +0x58 position) is within the entity's range (ent[3]) on
 * the XZ plane. If it is, calls the entity's handler from gZoneEntryHandlers with the distance. */
/* Checks whether the actor (its +0x58 position) is within the zone's radius on the XZ plane. If it is, calls the zone's handler from gZoneEntryHandlers with the distance. */ /* Checks whether the actor (its +0x58 position) is within the zone's radius on the XZ plane. If it is, calls the zone's handler from gZoneEntryHandlers with the distance. */ void zoneCheckRadiusEnter(s32 **zoneRef, s32 *actor)
{
  S_vec3 actorOff;
  S_vec3 relVec;
  u32 dist;
  S_vec3 *actorPos;
  s32 *zone;

  if (*(s32 *)(*(s32 **)((u8 *)actor + 0x48)) < 4)
  {
    actorPos = *(S_vec3 **)((u8 *)actor + 0x58);
    zone = *zoneRef;
    actorOff = *(S_vec3 *)((u8 *)actorPos + 0xC);
    relVec.x = actorOff.x - zone[0];
    relVec.y = 0;
    relVec.z = actorOff.z - zone[2];
    vec3Square((s32 *)&relVec, (s32 *)&relVec);
    dist = relVec.x + relVec.z;
    if (dist < (u32)zone[3])
    {
      ((void (*)(s32 *, s32, s32 *, u32 *))gZoneEntryHandlers[*(u16 *)((u8 *)zone + 0x14)])((s32 *)((u8 *)zone + 0x1C), *(u16 *)((u8 *)zone + 0x16), actor, &dist);
    }
  }
}
