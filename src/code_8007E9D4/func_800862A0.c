#include "common.h"

extern s8 *gControllerInputContext;

/* Resets the stick calibration of controller slot `slot` in gControllerInputContext (entries are 0x14 bytes
 * apart, calibration at +0x5C..+0x65): the X and Y ranges are +/-0x3D and +/-0x3F, and the
 * dead zone is +/-7 around 0. */
/* Resets the stick calibration (X/Y ranges and dead zone) of one controller slot. */ void resetStickCalibration(s32 slot)
{
  s32 entryOffset;
  s8 *ctx;

  ctx = gControllerInputContext;
  entryOffset = slot * 0x14;
  *(ctx + entryOffset + 0x5C) = 0x3D;
  *(gControllerInputContext + entryOffset + 0x5E) = -7;
  *(gControllerInputContext + entryOffset + 0x5F) = 0;
  *(gControllerInputContext + entryOffset + 0x60) = 7;
  *(gControllerInputContext + entryOffset + 0x5D) = -0x3D;
  *(gControllerInputContext + entryOffset + 0x61) = 0x3F;
  *(gControllerInputContext + entryOffset + 0x63) = -7;
  *(gControllerInputContext + entryOffset + 0x64) = 0;
  *(gControllerInputContext + entryOffset + 0x65) = 7;
  *(gControllerInputContext + entryOffset + 0x62) = -0x3F;
}
