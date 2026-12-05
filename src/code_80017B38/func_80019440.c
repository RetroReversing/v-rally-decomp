#include "common.h"

extern f32 gVtxScale[];
void dispatchVertexRecords(void *, void *, s32, void *, s32);
void emit_model_verts(s32, void *);

/* Emits one object's vertices into the output buffer when the object is active and has a
 * model with entries: runs the entry handlers, then writes each vertex as three s16
 * coordinates scaled by gVtxScale, and advances the running vertex count *vert_index. */
/* Emits one active object's vertices into the output buffer, scaling each coordinate by gVtxScale, and advances the running vertex count. */ void objEmitModelVerts(u8 *obj, void *ctx, s16 *out_verts, s32 *vertCount, s32 mode)
{
  void *entries;
  s32 vtxIdx;
  s16 *dstVert;
  if ((*((s16 *) (obj + 0x8))) != (-1))
  {
    if ((*((u16 *) ((*((u8 **) (obj + 0x18))) + 0x10))) != 0)
    {
      entries = *((void **) ((*((u8 **) (obj + 0x18))) + 0x14));
      dispatchVertexRecords(ctx, entries, *vertCount, *((void **) (obj + 0x14)), *((u16 *) (obj + 0x1C)));
      emit_model_verts(mode, obj);
      for (vtxIdx = 0; vtxIdx < (*((s16 *) (obj + 0xA))); vtxIdx++)
      {
        dstVert = out_verts + (((*vertCount) + vtxIdx) * 3);
        dstVert[0] = (s16) (((f32) (*((s16 *) ((*((u8 **) ((*((u8 **) (obj + 0x18))) + 0xC))) + (vtxIdx * 4))))) * gVtxScale[0]);
        dstVert[2] = (s16) (((f32) (*((s16 *) (((*((u8 **) ((*((u8 **) (obj + 0x18))) + 0xC))) + (vtxIdx * 4)) + 2)))) * gVtxScale[2]);
        dstVert[1] = (s16) (((f32) (*((s16 *) ((*((u8 **) (obj + 0x10))) + (vtxIdx * 2))))) * gVtxScale[1]);
      }

      *vertCount += *((s16 *) (obj + 0xA));
    }
  }
}
