#include "common.h"

extern s32 D_8009D4E8;
extern s32 gRebaseWordBase;
static inline char *inline_fn(void *arg0)
{
  return ((char *) arg0) + 0x14;
}

/* Relocates an object's pointer fields: +0x18 and +0x20 and +0x14 get
 * gRebaseWordBase added, and +0x10 gets D_8009D4E8 added. Relocation is
 * applied unconditionally here. */
void RebaseObjectPointers(void *obj)
{
  char *new_var;
  int new_var2;
  *((s32 *) (((char *) obj) + (new_var2 = 0x18))) += gRebaseWordBase;
  new_var = ((char *) obj) + 0x10;
  if (1)
  {
    *((s32 *) new_var) += D_8009D4E8;
    *((s32 *) inline_fn(obj)) += gRebaseWordBase;
    if (0)
    {
    }
    *((s32 *) (((char *) obj) + 0x20)) += gRebaseWordBase;
  }
}
