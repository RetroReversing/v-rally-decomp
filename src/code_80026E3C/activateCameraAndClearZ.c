#include "common.h"

extern void *gSceneSlot2;
extern void *gCamera;
s32 obj_get_owner();
s32 view_gfx_setup();
s32 gfx_clear_zbuffer_rect();
void *findObjectById();
s32 drawScreenHighlight();

/* Makes object 0 the active camera, sets up its view in the display list at +0x178, then
 * clears the z-buffer rectangle of that list. The rectangle size comes from obj_get_owner. */
/* Makes object 0 the active camera, sets up its view in its display list at +0x178, then clears the z-buffer rectangle of that list. */ void activateCameraAndClearZ(void)
{
  void *camera;
  void *gfxList;
  s32 zRectWidth;

  camera = findObjectById(0);
  gfxList = *(void **) ((char *) camera + 0x178);
  gCamera = camera;
  view_gfx_setup(gfxList);
  zRectWidth = obj_get_owner(gSceneSlot2);
  gfxList = *(void **) ((char *) gCamera + 0x178);
  gfx_clear_zbuffer_rect(gfxList, zRectWidth, (char *) gfxList + 8);
  drawScreenHighlight();
}
