#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Obj { u8 pad[0x118]; Vec3 pos; u8 pad2[0x178 - 0x124]; void *p178; } Obj;
typedef struct Mgr { u8 pad[0xE]; u16 mode; } Mgr;
typedef struct Race {
  u8 pad[4];
  u16 type;
  u8 pad6[6];
  s32 ids[3];
  Vec3 pos[2];
  s32 x30;
  void (*fn)(s32, s32, u8);
} Race;
extern Mgr *gRecords;
extern u8 gStreamLastValue;
extern u8 gDarkMode;
extern Obj *gCamera;
extern Race *gEntList;
s32 view_get_ctx_id(void *);
void drawObjMarkerIfVisible(s32, Obj *);
Obj *findObjectById(s32);

/* Per-frame camera update, once per view for gRecords->mode views (mode 2 is skipped). Points gCamera at
 * each view's camera object. For race entities of type 3 or 4 it also runs the entity callback and
 * copies the camera position into the entity's pos array. */
/* Per-frame camera update, once per view for gRecords->mode views (mode 2 is skipped); points gCamera at each view's camera object and, for race entities of type 3 or 4, runs the entity callback and copies the camera position into the entity's pos array. */ void updateRaceViewCameras(void)
{
  u16 mode;
  u8 viewNum;
  u8 viewCount;
  s32 camKey;
  s32 entIdx;
  s32 ctxId;
  Obj *camObj;

  mode = gRecords->mode;
  if (mode == 2)
    return;
  viewCount = mode;
  for (viewNum = 1; viewNum <= viewCount; viewNum++)
  {
    if (gStreamLastValue != 0)
      continue;
    switch (gEntList->type)
    {
      case 0:
        if (gDarkMode == 0)
        {
          camKey = (viewNum - 1) * 2;
          camObj = findObjectById(camKey + 3);
          gCamera = camObj;
          ctxId = view_get_ctx_id(camObj->p178);
          drawObjMarkerIfVisible(ctxId, findObjectById(camKey + 2));
        }
        break;
      case 3:
      case 4:
        entIdx = viewNum - 1;
        camObj = findObjectById(entIdx * 2 + 2);
        gCamera = camObj;
        ctxId = view_get_ctx_id(camObj->p178);
        gEntList->fn(*(s32 *)((u8 *)gEntList - -(viewNum * 4) + 0xC), ctxId, viewNum - 1);
        gEntList->pos[entIdx].x = gCamera->pos.x;
        gEntList->pos[entIdx].y = gCamera->pos.y;
        gEntList->pos[entIdx].z = gCamera->pos.z;
        break;
    }
  }
}
