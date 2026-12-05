#include "common.h"

typedef struct Car40 { u8 pad0[0x10]; u16 flags; u8 pad12[2]; u16 cls; u8 pad16[0x2C4 - 0x16]; } Car40;
typedef struct Pl40 { u8 name[4]; u8 pad[6]; u16 car; u8 pad2[0x28 - 0xC]; } Pl40;
typedef struct Race40 {
  u8 pad0[0xE]; u16 nplayers; u8 pad10[0xE]; u16 flag; u8 pad20[0x12];
  u8 slot[4]; u8 pad36[4]; u16 car[4]; u8 pad42[2]; Pl40 pl[4];
} Race40;
typedef struct Db40 { u8 pad[0x78]; Car40 *cars; } Db40;
extern Race40 *gRecords;
extern u16 gTexPackCount;
extern Db40 D_800D05E0;
extern char D_800A4C20[];
extern char D_800A4C28[];
u64 osGetTime(void);
void record_slot_init(s32, s32);
u32 rand_next15(void);
void rand_seed(u32);
void format_to_buffer(s32 *, char *, char *, s32);

/* Chooses the car for each player in the race. Players without a name get a
 * default one. When the race uses class rules, each remaining car slot is
 * filled by a random car of the required class that no earlier slot has
 * taken and that is not flagged in the car database. The chosen car
 * indices are then copied back into the player records. */
void raceAssignCars(void)
{
  s32 classes[4];
  s32 nameBuf[2];
  u32 numCars;
  u32 nplayers;
  u16 i;
  u32 k;
  u32 slot;
  u16 *carIds;
  Db40 *carDb;
  Car40 *cars;
  s32 *clsNext;
  s32 *clsCur;
  s32 picked;
  u32 car;
  s32 unique;

  numCars = gTexPackCount;
  nplayers = gRecords->nplayers;
  carIds = gRecords->car;
  carDb = &D_800D05E0;
  rand_seed(osGetTime());
  if (numCars == 0)
    return;
  for (i = 0; i < nplayers; i++)
  {
    carIds[i] = gRecords->pl[gRecords->slot[i]].car;
    if (gRecords->pl[gRecords->slot[i]].name[0] == 0)
    {
      format_to_buffer(nameBuf, D_800A4C20, D_800A4C28, i + 1);
      *(s32 *) gRecords->pl[gRecords->slot[i]].name = nameBuf[0];
    }
  }
  if (gRecords->flag == 0)
    return;
  cars = carDb->cars;
  for (i = 0; i < nplayers; i++)
    classes[i] = cars[gRecords->pl[gRecords->slot[i]].car].cls;
  i = nplayers;
  if (i < 4)
  {
    clsNext = classes;
    do
    {
      switch (gRecords->nplayers)
      {
        case 1:
          if (classes[0] == 2)
            classes[0] = 0;
          picked = 0;
          clsCur = clsNext;
          slot = i;
          do
          {
            car = rand_next15() % numCars;
            unique = 1;
            if (cars[car].cls == *clsCur)
            {
              u32 lim = slot;
              for (k = 0; k < lim; k++)
                unique &= -(carIds[k] != car);
              if (unique && !(cars[car].flags & 8))
              {
                carIds[slot] = car;
                picked = 1;
                record_slot_init(gRecords->slot[slot], car & 0xFF);
              }
            }
          }
          while (!picked);
          break;
        case 2:
          if (classes[0] == 2)
            classes[0] = 0;
          if (classes[1] == 2)
            classes[1] = 0;
          picked = 0;
          slot = i;
          do
          {
            car = rand_next15() % numCars;
            unique = 1;
            if (cars[car].cls == *clsNext)
            {
              u32 lim = slot;
              for (k = 0; k < lim; k++)
                unique &= -(carIds[k] != car);
              if (unique && !(cars[car].flags & 8))
              {
                picked = 1;
                carIds[slot] = car;
                record_slot_init(gRecords->slot[slot], car & 0xFF);
                clsNext++;
              }
            }
          }
          while (!picked);
          break;
        case 3:
          break;
      }
      i++;
    }
    while (i < 4);
  }
  for (i = 0; i < 4; i++)
    gRecords->pl[gRecords->slot[i]].car = gRecords->car[i];
}
