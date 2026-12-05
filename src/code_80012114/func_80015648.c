#include "common.h"

/* r180b */
extern f32 gVtxScale[];
void applyPosBiasToEntry();
/* Registers a vertex block (arg0: count at +4, 0x34-byte vertices from +0) in the slot of
 * object arg1 (slot index at +0x22), then scales each vertex's six fixed-point values by
 * the gVtxScale factors. */
/* Registers a vertex block in the object's slot, then scales each vertex's six fixed-point values by gVtxScale. */ void registerVtxBlock(void *vtxBlock, void *object)
{
char __repair_stack_padding[8];
  char *vtx;
  s32 vtxIndex;
  f32 *scaleTable;
  char *objSlot;
  s32 vtxCount;
  int new_var;
  applyPosBiasToEntry();
  objSlot = ((char *) object) + (((*((u16 *) (((char *) object) + 0x22))) * 0x38) + 0x3C);
  *((void **) (objSlot + 0x18)) = vtxBlock;
  vtx = *((char **) vtxBlock);
  vtxIndex = 0;
  new_var = 0;
  vtxCount = *((u16 *) (((char *) vtxBlock) + 4));
  if (vtxCount <= 0)
  {
  }
  else
  {
    scaleTable = gVtxScale;
loop_top:
    *((s32 *) (vtx + 0xC)) = (s32) (((f32) (*((s32 *) (vtx + 0xC)))) * scaleTable[0]);
    *((s32 *) (vtx + 0x10)) = (s32) (((f32) (*((s32 *) (vtx + 0x10)))) * scaleTable[1]);
    *((s32 *) (vtx + 0x14)) = (s32) (((f32) (*((s32 *) (vtx + 0x14)))) * scaleTable[2]);
    *((s32 *) (vtx + 0x18)) = (s32) (((f32) (*((s32 *) (vtx + 0x18)))) * scaleTable[0]);
    *((s32 *) (vtx + 0x1C)) = (s32) (((f32) (*((s32 *) (vtx + 0x1C)))) * scaleTable[1]);
    *((s32 *) (vtx + 0x20)) = (s32) (((f32) (*((s32 *) (vtx + 0x20)))) * scaleTable[2]);
    vtxCount = *((u16 *) (((char *) vtxBlock) + 4));
    vtxIndex += 1;
    if (vtxIndex >= vtxCount) {
      vtx += 0x34;
      goto loop_done;
    }
    vtx += 0x34;
    goto loop_top;
loop_done:;
  }
}
