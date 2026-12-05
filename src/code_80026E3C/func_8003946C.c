#include "common.h"

typedef void (*SpriteHook)(void *);
#define H(p,o) (*(s16 *)((u8*)(p)+(o)))
#define U(p,o) (*(u16 *)((u8*)(p)+(o)))
#define W(p,o) (*(s32 *)((u8*)(p)+(o)))
#define B(p,o) (*((u8*)(p)+(o)))
#define A(p,o) (*(u8 **)((u8*)(p)+(o)))
typedef struct { u8 pad0[6]; u16 w; } Img;
typedef struct { u8 pad0[4]; Img **imgs; } Spr;
typedef struct {
  u8 pad0[0xc];
  s16 xc;
  s16 xe;
  u8 pad10[0x7a - 0x10];
  s16 x7a;
  u8 pad7c[0x9c - 0x7c];
  s16 x9c;
  s16 x9e;
  s32 flags;
  Spr *spr;
  u8 *owner;
} Obj;
extern u8 *gRecords;
extern u8 *gCamera;
extern u8 *findObjectById(s32);
void *spriteCreate(void *, s16, s16, s32, SpriteHook, s32);
extern Spr *getTexturePack(void *, s32);
extern void updateStreamRate(void *);

/* Creates the race-list sprite objects, unless the race stage (gRecords+0x1E) is 7.
   With one player it adds one sprite for the current record row. With two players it adds
   one sprite per active row, using camera indices 1, 3, 5, ... */
void createRaceListSprites(void *parent, u8 *sprData, s32 sprId)
{
  u8 *records = gRecords;
  u8 *camObj;
  u8 *camInfo;
  u8 *cam1;
  Spr *spr;
  Obj *obj;
  s32 x;
  s32 y;
  s32 z;
  s32 ySum;
  s32 xOffset;
  s32 camId;
  u32 rowIndex;
  char *rowPtr;
  char *activeRow;
  if (U(records, 0x1e) != 7)
  {
    if (U(records, 0xe) == 1)
    {
      rowPtr = (char *) records;
      rowPtr += B(records, 0x32) * 40;
      if (rowPtr[0x48] & 2)
      {
        cam1 = findObjectById(1);
        x = H(A(cam1, 0x178), 0xc);
        y = H(A(cam1, 0x178), 0xe);
        gCamera = cam1;
        obj = ((Obj *)spriteCreate(parent, 0, 0, (u16)((u16) sprId), updateStreamRate, 1));
        obj->x9c = x - 63;
        obj->x9e = y - 42;
        spr = getTexturePack(sprData + 0x4c, 0);
        obj->spr = spr;
        obj->xc = -(spr->imgs[0]->w >> 1);
        obj->xe = -3;
        obj->flags |= 0x20;
        obj->owner = gCamera;
      }
    }
    else
    {
      rowIndex = 1;
      if (U(records, 0xe) == 2)
      {
        camId = 1;
        do
        {
          activeRow = (char *) gRecords;
          activeRow += B(((u8 *) gRecords) + rowIndex, 0x31) * 40;
          if (activeRow[0x48] & 2)
          {
            camObj = findObjectById(camId);
            camInfo = A(camObj, 0x178);
            xOffset = 0;
            gCamera = camObj;
            x = H(camInfo, 0xc);
            z = H(camInfo, 8);
            ySum = H(camInfo, 0xa) + H(camInfo, 0xe);
            if (!(U(gRecords, 0x12) & 1))
            {
              x -= 16;
              xOffset = (-(W(camObj, 0xc) == 1)) & 20;
            }
            obj = ((Obj *)spriteCreate(parent, 0, 0, (u16)((u16) sprId), updateStreamRate, 1));
            obj->spr = getTexturePack(sprData + 0x4c, 0);
            obj->x9c = (u16)(z + x) - 35 + xOffset;
            obj->x9e = ySum - 32;
            obj->xc = -(obj->spr->imgs[0]->w >> 1);
            obj->xe = -2;
            obj->flags |= 0x20;
            obj->owner = gCamera;
            obj->x7a = 1;
          }
          rowIndex++;
          camId += 2;
        }
        while (U(records, 0xe) >= rowIndex);
      }
    }
  }
}
