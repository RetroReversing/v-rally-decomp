#include "common.h"

typedef struct {u8 pad[0x54]; s32 *state; s32 *stateB; s16 *cfg; u32 pad60; s32 *fx;} CarObj;
extern u8 gOrderState[];
extern s32 gCarResetCount;
u16 angle_atan2_thunk(s16, s16);
s32 carHeadingError(CarObj *);
void mat3x3FromEuler(s16 *, void *);

/* Resets a car's state words, seeds its three-angle array from cfg (the heading error is
 * added to the second angle), and copies cfg fields into the state table scaled by <<2 and <<4. */
void carResetState(CarObj *car)
{
  s16 angles[3];
  s32 *p;
  u32 i;
  s32 off;
  {s32 *words = car->stateB; words[23] = 0; words[24] = 0; words[25] = 0;}
  {s32 *words = car->stateB; words[28] = 0; words[29] = 0; words[30] = 0;}
  {s32 *words = car->stateB; words[8] = 0; words[9] = 0; words[10] = 0;}
  {s32 *words = car->stateB; words[13] = 0; words[14] = 0; words[15] = 0;}
  {s32 *words = car->stateB; words[38] = 0; words[39] = 0; words[40] = 0;}
  {s32 *words = car->stateB; words[33] = 0; words[34] = 0; words[35] = 0;}
  angles[0] = 0;
  gCarResetCount++;
  angles[1] = angle_atan2_thunk(car->cfg[0x44/2], car->cfg[0x50/2]);
  angles[2] = 0;
  angles[1] += carHeadingError(car);
  mat3x3FromEuler(angles, (u8 *)car->cfg + 0x40);
  car->stateB[48] = car->cfg[32] << 2;
  car->stateB[49] = car->cfg[35] << 2;
  car->stateB[50] = car->cfg[38] << 2;
  car->stateB[53] = car->cfg[33] << 2;
  car->stateB[54] = car->cfg[36] << 2;
  car->stateB[55] = car->cfg[39] << 2;
  car->stateB[3] = ((s32 *)car->cfg)[21] << 0;
  car->stateB[4] = ((s32 *)car->cfg)[22] << 0;
  car->stateB[5] = ((s32 *)car->cfg)[23] << 0;
  car->stateB[58] = ((s32 *)car->cfg)[21] << 4;
  car->stateB[59] = ((s32 *)car->cfg)[22] << 4;
  car->stateB[60] = ((s32 *)car->cfg)[23] << 4;
  p = car->stateB; p[4] += 10; p = car->stateB; p[59] = p[4] << 4;
  car->stateB[8] = 0; car->stateB[9] = 0; car->stateB[10] = 0;
  i = 0;
  do {
    off = i * 4;
#ifdef PORT
    *(s32 *)((u8 *)car->state + off) = 0; *(s32 *)((u8 *)car->state + off + 16) = 0; *(s32 *)((u8 *)car->fx + off + 0x1cc) = 0; i++; *(s32 *)((u8 *)car->fx + off + 0x1dc) = 0;
#else
    *(s32 *)(off + (int)car->state) = 0; *(s32 *)(off + (int)car->state + 16) = 0; *(s32 *)(off + (int)car->fx + 0x1cc) = 0; i++; *(s32 *)(off + (int)car->fx + 0x1dc) = 0;
#endif
  } while (i < 4);
}
