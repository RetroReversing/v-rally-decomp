#include "common.h"

s32 updateCameraView();
void *list_find_node(void **, u8 *);
s32 list_nth_node();
void *findObjectById();
f32 sqrtf(f32);
extern char strDirectKey[];
extern char gOrderState[];
extern char *gRecords;
extern char *gCamera;
typedef struct Cb { char pad[0x10]; char *arg; void (*fn)(char *); } Cb;
#define FIELD_F(p, o) (*(f32 *)((char *)(p) + (o)))
#define FIELD_S32(p, o) (*(s32 *)((char *)(p) + (o)))
#define FIELD_PTR(p, o) (*(char **)((char *)(p) + (o)))

/* For each camera pair in the record table, look up the camera and its partner
 * object, run the camera's callback, and store the camera-to-target distance in
 * the camera's slot 0x194 (zero while the camera is flagged). Camera 1 also
 * refreshes the distance from every other object to its target. */
/* For each camera pair in the record table, look up the camera and its partner object, run the camera's callback, and store the camera-to-target distance in the camera's slot 0x194 (zero while the camera is flagged). Camera 1 also refreshes the distance from every other object to its target. */ void updateCameraDistances(void)
{
  u8 numRecords;
  u8 recIdx;
  char *partnerCam;
  Cb *camCb;
  char *objNode;
  char *otherObj;
  char *camTarget;
  char *cam;
  f32 dx, dy, dz;
  f32 x2, y2, z2;

  numRecords = gRecords[0xF];
  for (recIdx = 1; recIdx <= numRecords; recIdx++)
  {
    gCamera = findObjectById(((recIdx - 1) * 2) | 1);
    partnerCam = findObjectById((recIdx - 1) * 2 + 2);
    camCb = list_find_node((void **)(gCamera + 0x28), (u8 *)(strDirectKey));
    if (camCb == NULL)
      continue;
    camCb->fn(camCb->arg);
    updateCameraView(partnerCam);
    list_nth_node(camCb->arg, FIELD_S32(camCb->arg, 8));
    camTarget = gCamera + 0x38;
    x2 = (FIELD_F(gCamera, 0x124) - FIELD_F(camTarget, 0xE0)) * (FIELD_F(gCamera, 0x124) - FIELD_F(camTarget, 0xE0));
    y2 = (FIELD_F(gCamera, 0x128) - FIELD_F(camTarget, 0xE4)) * (FIELD_F(gCamera, 0x128) - FIELD_F(camTarget, 0xE4));
    z2 = (FIELD_F(gCamera, 0x12C) - FIELD_F(camTarget, 0xE8)) * (FIELD_F(gCamera, 0x12C) - FIELD_F(camTarget, 0xE8));
    if (FIELD_S32(gCamera, 0x20) & 0x880000)
      FIELD_S32(partnerCam, 0x194) = 0;
    else
      FIELD_S32(partnerCam, 0x194) = sqrtf(x2 + y2 + z2);
    cam = gCamera;
    FIELD_S32(cam, 0x194) = FIELD_S32(partnerCam, 0x194);
    objNode = FIELD_PTR(cam, 0x24);
    FIELD_S32(FIELD_PTR(objNode, 0x68), 0x1C) = FIELD_S32(partnerCam, 0x194);
    if (recIdx == 1)
    {
      for (objNode = *(char **)FIELD_PTR(gOrderState, 0x73F0); objNode != NULL; objNode = FIELD_PTR(objNode, 4))
      {
        if (objNode != FIELD_PTR(cam, 0x24))
        {
          otherObj = FIELD_PTR(objNode, 0x5C);
          dx = (f32)FIELD_S32(otherObj, 0x54) - FIELD_F(camTarget, 0xE0);
          x2 = dx * dx;
          dy = (f32)FIELD_S32(otherObj, 0x58) - FIELD_F(camTarget, 0xE4);
          y2 = dy * dy;
          z2 = ((f32)FIELD_S32(otherObj, 0x5C) - FIELD_F(camTarget, 0xE8)) * ((f32)FIELD_S32(otherObj, 0x5C) - FIELD_F(camTarget, 0xE8));
          FIELD_S32(FIELD_PTR(objNode, 0x68), 0x1C) = sqrtf(x2 + y2 + z2);
        }
      }
    }
  }
}
