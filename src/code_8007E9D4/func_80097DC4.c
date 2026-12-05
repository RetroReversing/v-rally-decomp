#include "common.h"

s32 memcpy();
s32 memCopyBackward();
/* Copies a block for memmove semantics: forward memcpy when src is at or above dst, otherwise the backward copy routine. Returns dst. */ u32 mem_move(u32 dst, u32 src)
{
  if (src >= dst)
  {
    memcpy();
  }
  else
    if (dst || src)
  {
    memCopyBackward(dst);
  }
  else
  {
    memCopyBackward(dst);
  }
  return dst;
}
