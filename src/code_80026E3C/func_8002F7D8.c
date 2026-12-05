#include "common.h"

s32 view_get_ctx_id();
s32 objDrawSpriteEntries();
s32 drawTrackObjectRuns();
void *findObjectById();
extern u16 D_800B0558;
extern u32 D_800AFA8C;
extern u8 D_800B6818;
extern void *gCarList;
extern void *gRecords;
extern void *D_800C6ED0;
extern void *gCamera;

/* Per-frame pass over the car list: for each active camera slot, finds the car that
 * camera follows (or walks the whole list for the other cases) and runs the two per-car
 * draw calls on it. Does nothing once the record's state byte at 0xE is 2. */
void carListDrawCameraCars(void)
{
  char *carLink;
  u8 camCount;
  s32 camIdx;
  s32 drawFlag;
  s32 ctxId;
  s32 camCtx;
  void *car;
  void *model;
  void *camObj;
  char *rec;
  s32 limit;
  s32 prev;
  s32 tmp;
  if ((*((u16 *) (((char *) gRecords) + 0xE))) == 2)
  {
    return;
  }
  limit = 0x14;
  if (D_800B0558 != 0)
  {
    do
    {
      limit = 0xA;
    }
    while (0);
  }
  tmp = D_800AFA8C;
  D_800AFA8C = 0;
  tmp = limit < ((u32) tmp);
  D_800B0558 = tmp;
  camCount = *((u8 *) (((char *) gRecords) + 0xF));
  camIdx = 1;
  if (camCount == 0)
  {
    return;
  }
  drawFlag = tmp & 0xFF;
  do
  {
    camObj = findObjectById((camIdx & 0xFF) << 1);
    camCtx = *((s32 *) (((char *) camObj) + 0x178));
    gCamera = camObj;
    ctxId = view_get_ctx_id(camCtx);
    rec = gRecords;
    if ((((*((u16 *) (rec + 0x1E))) == 0) && ((*((u16 *) (rec + 0x1A))) != 0)) || (((*((u16 *) (rec + 0x1E))) == 5) && (D_800B6818 == 0)))
    {
      car = *((void **) gCarList);
      tmp = *((s32 *) (((char *) gCamera) + 0x24));
      #ifdef PORT
      camObj = *((void **) (((char *) gCamera) + 0x24));
#else
      camObj = (void *) tmp;
#endif
      while (car != camObj)
      {
        car = *((void **) (((char *) car) + 4));
      }

      model = *(*((void ***) (((char *) car) + 0x38)));
      objDrawSpriteEntries(car, *((s32 *) (((char *) model) + 0x10)), *((u16 *) (((char *) model) + 0x16)), ctxId, model, drawFlag);
      drawTrackObjectRuns(car, *((s32 *) (((char *) model) + 0)), *((u16 *) (((char *) model) + 0x14)), *(*((s32 **) (((char *) D_800C6ED0) + 4))), ctxId);
    }
    else
    {
      car = *((void **) gCarList);
      while (car != NULL)
      {
        carLink = ((char *) car) + 0x38;
        model = *(*((void ***) carLink));
        objDrawSpriteEntries(car, *((s32 *) (((char *) model) + 0x10)), *((u16 *) (((char *) model) + 0x16)), ctxId, model, drawFlag);
        drawTrackObjectRuns(car, *((s32 *) (((char *) model) + 0)), *((u16 *) (((char *) model) + 0x14)), *(*((s32 **) (((char *) D_800C6ED0) + 4))), ctxId);
        car = *((void **) (((char *) car) + 4));
      }

    }
    camIdx += 1;
  }
  while (((u8) camIdx) <= camCount);
}
