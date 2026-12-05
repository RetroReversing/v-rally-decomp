#include "common.h"

extern s32 gSceneSlot0;
extern s32 gSelectState;
extern char D_800A4C18[];
extern void *gRecords;
extern void *gCamera;
s32 view_set_rect();
s32 view_gfx_setup();
void *list_find_node(void **, u8 *);
s32 drawViewportDivider();
void *findObjectById();

/* Makes the object named by the current record's id (+0xE, doubled and | 1) the camera. Sets up
 * the view from the object's 0x178 field and the scene slot. If the record's state (+0x1E) is not
 * 7, calls the object's 0x14 callback with its 0x10 argument. */
void cameraSetupFromRecord(void)
{
  void *camObj;
  void *handler;
  char *recPtr;
  camObj = findObjectById(((*((u16 *) (((char *) gRecords) + 0xE))) * 2) | 1);
  { s32 viewArg = *((s32 *) (((char *) camObj) + 0x178));
  gCamera = camObj;
  view_gfx_setup(viewArg);
  }
  view_set_rect(*((s32 *) (((char *) camObj) + 0x178)), gSceneSlot0);
  if (gSelectState == 0)
  {
    drawViewportDivider(0);
  }
  if ((*((u16 *) (recPtr = ((char *) gRecords) + 0x1E))) != 7)
  {
    gCamera = camObj;
    handler = list_find_node((void **)(((char *) camObj) + 0x28), (u8 *)(D_800A4C18));
    if (handler != NULL)
    {
      (*((s32 (**)(s32)) (((char *) handler) + 0x14)))(*((s32 *) (((char *) handler) + 0x10)));
    }
  }
}
