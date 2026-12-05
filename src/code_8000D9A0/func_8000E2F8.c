#include "common.h"

/* Fills the 0x48-byte block at arg0 with its default parameter words: rates 0x200/0x333/0x666 and levels 0x800300/0x400/0x5F0239 (fixed point). */
/* Fills the 0x48-byte block at params with its default parameter words: rates 0x200/0x333/0x666 and levels 0x800300/0x400/0x5F0239 (fixed point). */ void envSetDefaultParams(void *params)
{
  s32 var_a0;
  s32 var_a1;
  s32 var_v1;
  void *var_v0;
  if (var_v0)
  {
    var_v0 = params;
    var_a0 = 0x800000;
    var_a0 = 0x800300;
    var_a1 = 0x5F0000;
    var_a1 = 0x5F0239;
    var_v1 = 0x200;
    *((s32 *) (((char *) var_v0) + 8)) = 0x200;
    var_v1 = 0x333;
    *((s32 *) (((char *) var_v0) + 0x1C)) = 0x800300;
    var_a0 = 0x400;
    *((s32 *) (((char *) var_v0) + 0x20)) = 0x333;
    var_v1 = 0x666;
    *((s32 *) (((char *) var_v0) + 0x28)) = 0x400;
    *((s32 *) (((char *) var_v0) + 0x2C)) = 0x666;
    *((s32 *) (((char *) var_v0) + 0x30)) = 0x5F0239;
    *((s32 *) (((char *) var_v0) + 0x3C)) = 0x400;
    *((s32 *) (((char *) var_v0) + 0x40)) = 0x666;
    *((s32 *) (((char *) var_v0) + 0x44)) = 0x5F0239;
  }
  else
  {
    var_v0 = params;
    var_a0 = 0x800000;
    var_a0 = 0x800300;
    var_a1 = 0x5F0000;
    var_a1 = 0x5F0239;
    var_v1 = 0x200;
    *((s32 *) (((char *) var_v0) + 8)) = 0x200;
    var_v1 = 0x333;
    *((s32 *) (((char *) var_v0) + 0x1C)) = 0x800300;
    var_a0 = 0x400;
    *((s32 *) (((char *) var_v0) + 0x20)) = 0x333;
    var_v1 = 0x666;
    *((s32 *) (((char *) var_v0) + 0x28)) = 0x400;
    *((s32 *) (((char *) var_v0) + 0x2C)) = 0x666;
    *((s32 *) (((char *) var_v0) + 0x30)) = 0x5F0239;
    *((s32 *) (((char *) var_v0) + 0x3C)) = 0x400;
    *((s32 *) (((char *) var_v0) + 0x40)) = 0x666;
    *((s32 *) (((char *) var_v0) + 0x44)) = 0x5F0239;
  }
}
