#include "common.h"

typedef struct 
{
  u32 a;
  s32 b;
} Split;
typedef struct 
{
  u8 pad0[8];
  s16 checkpoint;
  u8 pad0A[0x24 - 0xA];
  s32 x;
  u8 pad28[4];
  s32 z;
  u8 pad30[0x54 - 0x30];
  s16 *verts;
  u8 pad58[0x74 - 0x58];
  Split *splits;
  u8 pad78[0x8A - 0x78];
  u16 n;
} Track;
typedef struct 
{
  u8 pad0[0x28];
  Track *track;
} TrackRef;
typedef struct 
{
  u8 pad0[0x28];
  u32 seg;
} Progress;
typedef struct 
{
  u8 pad0[0x2B8];
  s32 x;
  u8 pad2BC[4];
  s32 z;
} Body;
typedef struct 
{
  s32 *times;
  u32 total;
  s32 position;
  s32 gap;
} RaceInfo;
typedef struct 
{
  s32 laps;
  u32 checkpoint;
  s32 count;
} LapInfo;
typedef struct Car
{
  u8 pad0[4];
  struct Car *next;
  u8 pad8[0x14 - 0x8];
  u32 flags;
  u8 pad18[0x48 - 0x18];
  s32 *p48;
  u8 pad4C[0x60 - 0x4C];
  Progress *progress;
  u8 pad64[0x6C - 0x64];
  RaceInfo *race;
  LapInfo *lap;
  u8 pad74[0x80 - 0x74];
  Body *body;
  u8 pad84[0x8C - 0x84];
  TrackRef *ref;
} Car;
typedef struct 
{
  Car *first;
} CarList;
typedef struct Cursor { s16 marker; u16 position; } Cursor;
extern Cursor D_800ADFDC;
extern s32 gLastCheckpoint;
extern CarList *gCarList;
extern u8 *gRecords;

/* Updates one car's race standing. Before the race starts (flag at
 * gRecords+0x1E clear) it only records the car's split at a new checkpoint.
 * Otherwise it updates the lap counter from the checkpoint change, counts how
 * many other cars are ahead on track position (lap, then track segment, then
 * the projection onto the segment direction), sets the gap to the car in
 * front, and on a checkpoint change stores the split time. */
/* Updates one car's race standing: checkpoint/lap counting, track position among rivals, gap to the car ahead, and split times at checkpoint changes. */ /* Updates one car's race standing: checkpoint/lap counting, track position among rivals, gap to the car ahead, and split times at checkpoint changes. */ /* Updates one car's race standing: checkpoint/lap counting, track position among rivals, gap to the car ahead, and split times at checkpoint changes. */ void updateCarRaceStanding(Car *car)
{
  s32 vecA[4];
  s32 vecB[4];
  s32 vecC[4];
  LapInfo *lap;
  u32 prevCheckpoint;
  u32 cp;
  s32 rank;
  u32 sum;
  Track *trk;
  Split *e;
  Car *other;
  s32 laps;
  s32 *new_var;
  u8 found;
  s32 i;
  s32 *tp;
  lap = car->lap;
  sum = 0;
  prevCheckpoint = lap->checkpoint;
  rank = D_800ADFDC.position;
  cp = prevCheckpoint;
  if ((*((u16 *) (gRecords + 0x1E))) == 0)
  {
    if (((*car->p48) < 4) && (!(car->flags & 0x100)))
    {
      trk = car->ref->track;
      lap->checkpoint = trk->checkpoint;
      if (prevCheckpoint != trk->checkpoint)
      {
        e = trk->splits;
        if (!(car->flags & 0x20))
        {
          rank = *car->p48;
          sum = car->race->total;
          e[rank].a = sum;
          e[rank].b = car->lap->laps;
          car->race->gap = e[4].a - e[rank].a;
        }
      }
    }
    return;
  }
  trk = car->ref->track;
  if ((cp == 0) && (trk->checkpoint == gLastCheckpoint))
  {
    lap->count--;
  }
  else
    if ((cp == gLastCheckpoint) && (trk->checkpoint == 0))
  {
    car->lap->count++;
  }
  else
    if (cp < ((u32) trk->checkpoint))
  {
    car->lap->count++;
  }
  else
    if (((u32) trk->checkpoint) < cp)
  {
    car->lap->count--;
  }
  car->lap->checkpoint = trk->checkpoint;
  other = gCarList->first;
  laps = car->lap->count;
  for (; other != NULL; other = other->next)
  {
    if (other != car)
    {
      Track *otrk = other->ref->track;
      s32 olaps = other->lap->count;
      if (!(other->flags & 0x100))
      {
        if (olaps < laps)
        {
          rank--;
        }
        else
          if (laps == olaps)
        {
          u32 seg = car->progress->seg;
          u32 oseg = other->progress->seg;
          if ((oseg < seg) && (trk == otrk))
          {
            rank--;
          }
          else
            if (seg == oseg)
          {
#define seg_idx i
            u16 n;
            vecA[0] = car->body->x - trk->x;
            vecA[2] = car->body->z - trk->z;
            vecB[0] = other->body->x - trk->x;
            vecB[2] = other->body->z - trk->z;
            n = trk->n;
            seg = (seg * n) + (n >> 1);
            seg_idx = seg;
            vecC[0] = trk->verts[(seg_idx + n) * 3] - trk->verts[seg_idx * 3];
            vecC[2] = trk->verts[((seg_idx + n) * 3) + 2] - trk->verts[(seg_idx * 3) + 2];
            vecA[0] = vecB[0] - vecA[0];
            vecA[2] = vecB[2] - vecA[2];
            if (((vecC[0] * vecA[0]) + (vecC[2] * vecA[2])) <= 0)
            {
              rank--;
            }
          }
        }
      }
    }
  }

  car->race->position = rank;
  if (rank == 1)
  {
    car->race->gap = 0;
  }
  else
  {
    Car *o;
    found = 0;
    o = gCarList->first;
    while ((!found) && (o != NULL))
    {
      if (o->race->position == (car->race->position - 1))
      {
        found = 1;
      }
      else
      {
        o = o->next;
      }
    }

    if (found)
    {
      RaceInfo *r = car->race;
      s32 g = r->gap;
      s32 og = o->race->gap;
      if (g < og)
      {
        r->gap = og;
        o->race->gap = g;
      }
    }
  }
  if (prevCheckpoint != trk->checkpoint)
  {
    e = trk->splits;
    rank--;
    if (!(car->flags & 0x20))
    {
      tp = car->race->times;
      for (i = 1; i < car->lap->laps; i++)
      {
        sum += tp[i];
      }

      sum += car->race->total;
      e[rank].a = sum;
      e[rank].b = car->lap->laps;
      if (rank != 0)
      {
        if ((e[0].b == e[rank].b) && (e[0].a != 0))
        {
          if (e[0].a < sum)
          {
            car->race->gap = sum - e[0].a;
          }
        }
        else
          if (e[rank - 1].b > e[rank].b)
        {
          car->race->gap = (e[rank - 1].b - e[rank].b) + 3600000;
        }
      }
    }
  }
}
