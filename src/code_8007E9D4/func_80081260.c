#include "common.h"

extern char gGameState[];
extern char gOrderState[];
extern char stream_state[];
void *poolAlloc(s32, s32);
void memset(void *, s32, s32);

/* Resets the game block and sets up the root record: stores initA and initB in the state,
 * allocates the buffers (heapId selects the heap), writes a table of three records, and
 * names the root object "ROOT". Returns the state block, which is also saved at
 * gGameState+0x6BC0. */
char *gameStateInitRoot(s32 initA, s32 initB, s32 heapId)
{
  char *game;
  char *state;
  char *sharedBuf;
  char *rootObj;
  unsigned char four;
  char *rootPtr;
  char *ret;
  struct Rec
  {
    s8 x;
    s8 y;
    s8 a;
    s8 b;
    s8 z;
  } *recs;
  state = gOrderState + 0x8A30;
  memset(state, 0, 0xC14C);
  *((s32 *) (gOrderState + 0x8AB0)) = initA;
  *((s32 *) (stream_state + 0x30A2)) = initB;
  *((s32 *) (gOrderState + 0x8ABC)) = 0;
  game = gOrderState;
  *((s32 *) (game + 0x8AC0)) = 0;
  *((void **) (game + 0x8AC4)) = poolAlloc(heapId, 0x1B8A0);
  *((void **) (game + 0x8AC8)) = poolAlloc(heapId, 0x1ADB0);
  sharedBuf = poolAlloc(6, 0x2000);
  *((void **) (stream_state + 0x308A)) = sharedBuf;
  recs = (struct Rec *) (stream_state + 0x30AA);
  recs[0].x = 0x50;
  recs[0].y = 0x4B;
  recs[0].a = 3;
  four = 4;
  recs[0].b = four;
  recs[0].z = 0;
  recs[2].x = 0x50;
  recs[1].x = 0x50;
  recs[2].y = 0x4B;
  recs[1].y = 0x4B;
  recs[1].a = 1;
  recs[1].b = 2;
  recs[1].z = 0;
  recs[2].a = 5;
  recs[2].b = 6;
  recs[2].z = 0;
  *((s32 *) (stream_state + 0x30A6)) = 0;
  *((void **) (stream_state + 0x308E)) = sharedBuf;
  rootObj = poolAlloc(heapId, 0x468);
  *((char **) (game + 0x8AB4)) = rootObj;
  *((s32 *) (rootObj + 0x10)) = 0;
  *((s32 *) ((*((char * volatile *) (game + 0x8AB4))) + 0x14)) = 0;
  (*((char * volatile *) (game + 0x8AB4)))[0] = 'R';
  (*((char * volatile *) (game + 0x8AB4)))[1] = 'O';
  (*((char * volatile *) (game + 0x8AB4)))[2] = 'O';
  (*((char * volatile *) (game + 0x8AB4)))[3] = 'T';
  (*((char * volatile *) (game + 0x8AB4)))[4] = 0;
  *((s32 *) ((*((char * volatile *) (game + 0x8AB4))) + 0x7C)) = 0;
  *((s32 *) ((*((char * volatile *) (game + 0x8AB4))) + 0x80)) = 0;
  rootPtr = *((char * volatile *) (game + 0x8AB4));
  ret = state;
  *((char **) (gGameState + 0x6BC0)) = ret;
  *((char **) (game + 0x8AB8)) = rootPtr;
  return ret;
}
