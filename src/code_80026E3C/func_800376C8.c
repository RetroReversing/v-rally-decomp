#include "common.h"

typedef struct 
{
  u8 pad[0x178];
  struct 
  {
    u8 pad[12];
    s16 w;
    s16 h;
  } *view;
} Obj;
typedef struct Node
{
  u8 pad[12];
  void *p;
} Node;
typedef struct 
{
  u8 pad[6];
  u16 x;
  u16 y;
} Cam;
typedef struct Link
{
  u8 pad[4];
  struct Link *next;
} Link;
extern void *gSceneSlot2;
extern u8 *gEntList;
extern Node **gHudSpritePool;
extern u8 *gCamera;
extern void guMtxIdentF(void *);
extern void objBuildWorldMatrix(s32, void *, void *);
extern f32 mat4TransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
extern void *obj_get_owner(void *);
extern void draw_sprite_obj(void *, s16, s16, void *, s32, s32, s32, s32, s32, s32);
extern void hudUpdateTrackMarker(void *, void *);
extern void place_elem_on_line(void *, void *, void *);

/* Draws the marker for obj when it is on screen and in front of the camera:
 * projects obj's position to screen coordinates, checks the z-buffer, and if
 * the spot is visible emits the marker's sprite and its line-strip. */
void drawObjMarkerIfVisible(s32 unused0, Obj *obj)
{
    f32 mtx[4][4];
    f32 ndcX;
    f32 ndcY;
    f32 ndcZ;
    f32 eyeX = *((f32 *) (gEntList + 0x38));
    f32 eyeY = *((f32 *) (gEntList + 0x3c));
    f32 eyeZ = *((f32 *) (gEntList + 0x40));
    u8 *nextPtr;
    u16 *depthBuf;
    Node *markerList;
    Node *markerTail;
    f32 viewW;
    u8 count;
    Link *lineLink;
    u16 screenX;
    u16 screenY;
    u16 flippedY;
    u16 zIndex;
    f32 depth;

    guMtxIdentF(mtx);
    objBuildWorldMatrix(0, ((u8 *) obj) + 0x38, mtx);
    depth = mat4TransformPoint(((u8 *) obj) + 0xb8, eyeX, eyeY, eyeZ, &ndcX, &ndcY, &ndcZ);
    if (((((ndcX < 1.0f) && (ndcX > (-1.0f))) && (ndcY < 1.0f)) && (ndcY > (-1.0f))) && (((f64) depth) <= 0.0))
    {
        markerList = *gHudSpritePool;
        depthBuf = obj_get_owner(gSceneSlot2);
        viewW = (f32) obj->view->w;
        screenX = (u32) (((ndcX + 1.0f) * ((f32) obj->view->w)) * 0.5f);
        screenY = (u32) ((ndcY + 1.0f) * (((f32) obj->view->h) * 0.5f));
        flippedY = 160 - screenY;
        zIndex = screenX + (((u16) flippedY) * obj->view->w);
        if ((depthBuf[zIndex] > 0xfffa) & (((u16) flippedY) < 160))
        {
            Node *markerShape = *((Node **) (((u8 *) markerList) + 12));
            Cam *cam = *((Cam **) (((u8 *) markerShape) + 0x1c));
            draw_sprite_obj(*((void **) (gCamera + 0x178)), (s16) (screenX - cam->x), (s16) (flippedY - cam->y), ((u8 *) markerShape) + 16, 8, 100, ((u8 *) markerList)[0x16], ((u8 *) markerList)[0x17], ((u8 *) markerList)[0x18], 255);
            nextPtr = ((u8 *) markerList) + 4;
            markerTail = *((Node **) nextPtr);
            *((s16 *) (((u8 *) markerList) + 16)) = screenX;
            *((s16 *) (((u8 *) markerList) + 18)) = flippedY;
            hudUpdateTrackMarker(markerList, markerTail);
            lineLink = *((Link **) (((u8 *) markerTail) + 4));
            count = 4;
            do
            {
                place_elem_on_line(markerList, markerTail, lineLink);
                lineLink = lineLink->next;
            }
            while ((count--) & 255);
            place_elem_on_line(markerList, markerTail, lineLink);
        }
    }
}
