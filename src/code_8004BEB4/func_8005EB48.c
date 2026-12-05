#include "common.h"

#define C (*(C02 *)(stream_state+2))
#define O (C.o)
#define I(n) (*(s32 *)(stream_state+(n)))
#define F(n) (*(f32 *)(stream_state+(n)))
#define NO_VALUE 100
typedef struct 
{
  u8 p[0x12];
  u16 x12;
  u8 q[2];
  u16 x16;
  u8 r[0x14];
  u16 x2c;
  u8 t[0x22];
  u16 x50;
} Obj;
typedef struct 
{
  u8 p[0x32a6];
  u16 a;
  s32 b;
  u8 q[0x44];
  Obj *o;
  u8 r[0x38];
  f32 f;
  f32 g;
  u8 t[4];
  f32 h;
} C02;
extern u8 stream_state[];
extern u8 gOrderState[];
extern u8 *gSelectState;
extern u8 gSummaryPctA;
extern u8 gSummaryPctB;
extern u8 gSummaryPctC;
void stream_free_all_blocks();
void hudLoadVolumePacks();
void slotSetSelected(s32, s32);
void selectDrawSlot(s32, s16, s32);
void selectAddLine(s32, s32, s32, s32);void *listAdvance(u32, void *);
void setRecordStatus(s32, s32, s32, s32);

/* Per-frame HUD refresh: pushes the current state into the HUD slots, then sums two pairs of
 * bytes from the status table. If any summed value is NO_VALUE or the object has flag 0x1000,
 * it jumps to fail and only sets the default state. */
void hudRefreshFrame(void)
{
  s32 pctA;
  s32 pctB;
  int zeroVal;
  s32 pctC;
  s32 count;
  u8 *tailPtr;
  stream_free_all_blocks();
  hudLoadVolumePacks();
  slotSetSelected(10, O->x16);
  slotSetSelected(16, C.a & 1);
  slotSetSelected(11, O->x12 & 1);
  selectDrawSlot(12, (s16) (F(0x3332) * 8.0f), 0);
  selectDrawSlot(13, (s16) (F(0x333a) * 8.0f), 0);
  selectDrawSlot(14, (s16) (F(0x332e) * 8.0f), 0);
  count = C.b;
  if (count)
  {
    slotSetSelected(15, count - 1);
  }
  else
  {
    slotSetSelected(15, 0);
  }
  zeroVal = 0;
  slotSetSelected(17, O->x50 != zeroVal);
  if (!gSelectState[0x245])
  {
    selectAddLine(21, 22, 1, zeroVal);
  }
  gSelectState[0x245] = 1;
  pctA = gOrderState[0x2544] + gOrderState[0x2545];
  pctB = gOrderState[0x2546] + gOrderState[0x2547];
  pctC = gOrderState[0x2548];
  gSummaryPctA = pctA;
  gSummaryPctB = pctC;
  gSummaryPctC = pctB;
  if (((u8) pctA) == NO_VALUE)
  {
    goto fail;
  }
  if (pctC == NO_VALUE)
  {
    goto fail;
  }
  if (((u8) pctB) == NO_VALUE)
  {
    goto fail;
  }
  if (O->x2c & 0x1000)
  {
    goto fail;
  }
  {
    setRecordStatus(I(0x325a), 18, zeroVal, zeroVal);
    tailPtr = listAdvance(8, (void *)(*((void **) (gSelectState + 12))));
    tailPtr[15] = 80;
    tailPtr[16] = 80;
    tailPtr[17] = 80;
    return;
  }
  fail:
  setRecordStatus(I(0x325a), 18, 1, 1);

}
