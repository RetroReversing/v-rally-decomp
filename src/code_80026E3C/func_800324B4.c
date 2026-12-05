#include "common.h"

typedef struct CarInfo { u8 pad0[4]; s16 speedA; s16 speedB; u8 pad8[8]; s16 posX; s16 posY; u8 pad14[4]; u16 limit; u8 laneSide; u8 driveState; } CarInfo;
typedef struct Car { u8 pad0[8]; s32 flags; u8 padC[0x4C]; struct Car *prev; struct Car *next; u8 pad60[0x18]; CarInfo *info; u8 pad7C[0xC]; u16 gridN; u8 pad8A[2]; u16 id; u8 pad8E[4]; u8 key0; u8 key1; } Car;
typedef struct TrackHdr { u8 pad[0x12]; u16 width; } TrackHdr;
typedef struct LimitRule { u8 key0; u8 key1; u16 id; u8 laneSide; u8 driveState; u16 limit; } LimitRule;
typedef struct TrackParam { s32 value; s32 pad[5]; } TrackParam;
extern f32 gTrackWidthScale;
extern s32 gSnapIndex;
extern TrackParam gSnapTable[], gSpeedPenalty[], gDraftFactor[];
extern TrackHdr *g_rec_val;
extern LimitRule gSnapLimitRules[][3];
#define CAR_LOW_FLAGS(c) (*(u16 *)((char *)(c) + 0xA))
/* Sets each car's speed limit (CarInfo.limit) from its speed, its neighbours' speeds and
 * the track penalties, then applies the per-track override rules. Walks the car ring. */
void updateCarSpeedLimits(Car *firstCar)
{
  Car *car;
  s32 trackWidth, innerEdge, outerEdge, posX, posY, laneSide, lateralDist, draftSpeed, maxOwnSpeed, limit, nextFlags, ruleIdx;
  /* posX/posY slots are reused below; the (per-car) kinds and cap flag reuse them too. */
#define curKind posY
#define nextKind posX
#define capped posY
  trackWidth = gTrackWidthScale * (f32)g_rec_val->width;
  laneSide = 0;
  innerEdge = trackWidth * 400 / 4096;
  outerEdge = trackWidth * 900 / 4096;
  car = firstCar;
  do {
    lateralDist = 0;
    if (car->prev != NULL && car->next != NULL) {
      posX = car->info->posX;
      posY = car->info->posY;
      if (posX > innerEdge && posY < -innerEdge) { lateralDist = posX - posY; laneSide = (car->gridN - 1) / 2; }
      if (posX < -innerEdge) if (posY > innerEdge) { lateralDist = posY - posX; laneSide = (car->gridN - 1) / 2; }
      if (posX >= 0 && posY < -outerEdge) { lateralDist = posX - posY; laneSide = (car->gridN - 1) / 2; }
      if (posX > outerEdge && posY < 1) { lateralDist = posX - posY; laneSide = (car->gridN - 1) / 2; }
      if (posX < 1 && posY > outerEdge) { lateralDist = posY - posX; laneSide = (car->gridN - 1) / 2; }
      if (posX < -outerEdge && posY >= 0) { lateralDist = posY - posX; laneSide = (car->gridN - 1) / 2; }
      posY = posX;
      posX = car->prev->info->posY;
      if (posX > innerEdge && posY < -innerEdge) { lateralDist = posX - posY; laneSide = 0; }
      if (posX < -innerEdge) if (posY > innerEdge) { lateralDist = posY - posX; laneSide = 0; }
      if (posX >= 0 && posY < -outerEdge) { lateralDist = posX - posY; laneSide = 0; }
      if (posX > outerEdge && posY < 1) { lateralDist = posX - posY; laneSide = 0; }
      if (posX < 1 && posY > outerEdge) { lateralDist = posY - posX; laneSide = 0; }
      if (posX < -outerEdge && posY >= 0) { lateralDist = posY - posX; laneSide = 0; }
      if (laneSide == 0) {
        if ((CAR_LOW_FLAGS(car) & 0x800) && (CAR_LOW_FLAGS(car->prev) & 0x800) && (CAR_LOW_FLAGS(car->next) & 0x800)) lateralDist = 0;
      } else if (CAR_LOW_FLAGS(car) & 0x800) {
        lateralDist = 0;
      }
    }
    curKind = ((car->flags & 0x402) == 0x402) * 2;
    nextKind = 0;
    if ((car->flags & 0x201) == 0x201) curKind = 1;
    if (car->next != NULL) {
      nextFlags = car->next->flags;
      if ((nextFlags & 0x402) == 2) nextKind = 2;
      if ((nextFlags & 0x201) == 1) nextKind = 1;
    }
    if (nextKind == 1 && curKind == 1) {
      draftSpeed = car->info->speedA + ((u32)(car->next->info->speedA * gDraftFactor[gSnapIndex].value) >> 12);
    } else if (nextKind == 2 && curKind == 2) {
      draftSpeed = car->info->speedB + ((u32)(car->next->info->speedB * gDraftFactor[gSnapIndex].value) >> 12);
    } else {
      draftSpeed = 0;
    }
    maxOwnSpeed = car->info->speedA;
    curKind = car->info->speedB;
    if (maxOwnSpeed < curKind) maxOwnSpeed = curKind;
    capped = 0;
    if (draftSpeed > 300) {
      limit = 12000 - ((u32)(draftSpeed * gSpeedPenalty[gSnapIndex].value) >> 12);
      capped = 1;
      if (limit < 0) limit = 0;
    } else if (maxOwnSpeed > 300) {
      limit = 12000 - ((u32)(maxOwnSpeed * gSpeedPenalty[gSnapIndex].value) >> 12);
      if (limit < 0) limit = 0;
    } else {
      limit = 12000;
    }
    if (lateralDist != 0) {
      limit -= (u32)(lateralDist * gSnapTable[gSnapIndex].value) >> 12;
      car->info->laneSide = laneSide;
      car->info->driveState = 2;
      if (limit < 0) limit = 0;
      car->info->limit = limit;
      car->prev->info->limit = limit;
      car->prev->info->laneSide = *((u8 *)car->prev + 0x89) - 2;
      car->prev->info->driveState = 0;
    }
    if (capped) {
      car->next->info->limit = limit;
      car->next->info->laneSide = 0;
      car->info->laneSide = *((u8 *)car + 0x89) - 2;
    }
    if (car->info->limit == 0) car->info->limit = limit;
    for (ruleIdx = 0; ruleIdx < 3; ruleIdx++) {
      if (gSnapLimitRules[gSnapIndex][ruleIdx].id == 0) break;
      if (gSnapLimitRules[gSnapIndex][ruleIdx].id == car->id && gSnapLimitRules[gSnapIndex][ruleIdx].key0 == car->key0 && gSnapLimitRules[gSnapIndex][ruleIdx].key1 == car->key1) {
        car->info->limit = gSnapLimitRules[gSnapIndex][ruleIdx].limit;
        car->info->laneSide = gSnapLimitRules[gSnapIndex][ruleIdx].laneSide;
        car->info->driveState = gSnapLimitRules[gSnapIndex][ruleIdx].driveState;
      }
    }
    car = car->next;
  } while (car != firstCar && car != NULL);
}
