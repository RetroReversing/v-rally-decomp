#include "common.h"

extern f32 gCamTiltOffset;
extern f32 gCamPanOffset;

/* Nudges the camera offsets from the C-button bits in buttons: C-up and
 * C-down change the tilt by 2, C-left and C-right change the pan by 1. */
/* Nudges the camera tilt and pan offsets from the C-button bits in buttons: C-up and C-down change the tilt by 2, C-left and C-right change the pan by 1. */ void updateCameraFromCButtons(s32 buttons)
{
  f32 *offsetPtr;

  if (buttons & 0x800)
  {
    offsetPtr = &gCamTiltOffset;
    *offsetPtr = *offsetPtr + 2.0f;
  }
  if (buttons & 0x400)
  {
    offsetPtr = &gCamTiltOffset;
    *offsetPtr = *offsetPtr - 2.0f;
  }
  if (buttons & 0x200)
  {
    offsetPtr = &gCamPanOffset;
    *offsetPtr = *offsetPtr + 1.0f;
  }
  if (buttons & 0x100)
  {
    offsetPtr = &gCamPanOffset;
    *offsetPtr = *offsetPtr - 1.0f;
  }
}
