#include "common.h"

extern char stream_state[];
extern u8 *g_rec_val;
void *objApplyFrameOffset(void *);
void *poolAlloc(s32, s32);
void memset(void *, s32, s32);
s32 objCreate(s32, s32, s32, s32, s32);
void poolObjSetupRegions(s32);
void objBlendState(void *, void *);
void gfxBuildRecordList(void *, s32);
typedef struct 
{
  u8 b[8];
} Chunk8;
typedef struct 
{
  u8 b[12];
} Chunk12;
typedef struct 
{
  u32 w[4];
} Chunk16;
typedef struct 
{
  u32 w[3];
} ChunkTail;
typedef struct 
{
  u32 w[5];
} Chunk20;
typedef struct 
{
  u32 w[16];
} Chunk64;
/* Adds a new entry to the table at tbl (count at 0x20, entries of 0x38 bytes): copies the
 * template header, builds the per-part list of 0x94-byte nodes with a pool object for each
 * part, and links the five parts together. Returns the new entry. */
void *partTableAddEntry(void *owner, u8 *tbl, u8 *initData)
{
  char *activeSlot;
  u8 *ownerObj = objApplyFrameOffset(owner);
  u8 *entry;
  u8 *part;
  u8 *node;
  s32 partCount;
  s32 i;
  s32 partObj;
  s32 soundMode;
  *((u16 *) (tbl + 0x22)) = *((u16 *) (tbl + 0x20));
  activeSlot = stream_state + 0x5dce;
  entry = tbl + (((*((u16 *) (tbl + 0x20))) * 0x38) + 0x3c);
  *((Chunk8 *) entry) = *((Chunk8 *) initData);
  {
    u8 *dst = poolAlloc(1, 0x7c);
    u8 *src = g_rec_val;
    u8 *end = src + 0x70;
    *((void **) (entry + 8)) = dst;
    do
    {
      *((Chunk16 *) dst) = *((Chunk16 *) src);
      src += 16;
      dst += 16;
    }
    while (src != end);
    *((ChunkTail *) dst) = *((ChunkTail *) src);
  }
  partCount = *((u16 *) ((*((u8 **) (entry + 8))) + 0x28));
  *((void **) ((*((u8 **) (entry + 8))) + 0x24)) = poolAlloc(1, partCount * 20);
  for (i = 0; i < partCount; i++)
  {
    ((Chunk20 *) (*((void **) ((*((u8 **) (entry + 8))) + 0x24))))[i] = ((Chunk20 *) (*((void **) (g_rec_val + 0x24))))[i];
  }

  *((u8 **) activeSlot) = entry;
  *((Chunk12 *) (entry + 0x20)) = *((Chunk12 *) (g_rec_val + 4));
  *((u16 *) (entry + 0x2c)) = 1;
  entry[0x2f] = 0;
  ++(*((u16 *) (tbl + 0x20)));
  *((void **) (entry + 0x10)) = poolAlloc(1, (*((u16 *) (ownerObj + 4))) * 4);
  *((u32 *) (entry + 0xc)) = *((u16 *) (ownerObj + 4));
  for (i = 0; ((u32) i) < (*((u32 *) (entry + 0xc))); i++)
  {
    partObj = 0;
    part = (*((u8 **) ownerObj)) + (i * 0x6c);
    node = poolAlloc(1, 0x94);
    memset(node, 0, 0x94);
    *((u32 *) node) = 0;
    *((Chunk64 *) (node + 8)) = *((Chunk64 *) (part + 0xc));
    *((Chunk64 *) (node + 0x48)) = *((Chunk64 *) (part + 0xc));
    (*((u8 ***) (entry + 0x10)))[i] = node;
    *((u8 **) ((*((u8 ***) (entry + 0x10)))[i] + 0x8c)) = part;
    soundMode = (u8) stream_state[0x7678];
    if (i == 0)
    {
      switch (soundMode)
      {
        case 0:
          partObj = objCreate(1, 0x960, 0x230, 1, 6);
          break;

        case 1:
          partObj = objCreate(1, 0x708, 0x140, 1, 6);
          break;

        case 2:
          partObj = objCreate(1, 0x708, 0x140, 1, 6);
          break;

        case 3:
          partObj = objCreate(1, 0x12c, 0x80, 1, 6);
          break;

      }

    }
    else
    {
      switch (soundMode)
      {
        case 0:
          partObj = objCreate(1, 0x80, 0x40, 1, 6);
          break;

        case 1:
          partObj = objCreate(1, 0x80, 0x40, 1, 6);
          break;

        case 2:
          partObj = objCreate(1, 0x80, 0x40, 1, 6);
          break;

        case 3:
          partObj = objCreate(1, 0x80, 0x40, 1, 6);
          break;

      }

    }
    *((s32 *) ((*((u8 ***) (entry + 0x10)))[i] + 0x90)) = partObj;
    gfxBuildRecordList(part, partObj);
    poolObjSetupRegions(partObj);
  }

  objBlendState((*((void ***) (entry + 0x10)))[1], (*((void ***) (entry + 0x10)))[0]);
  objBlendState((*((void ***) (entry + 0x10)))[2], (*((void ***) (entry + 0x10)))[0]);
  objBlendState((*((void ***) (entry + 0x10)))[3], (*((void ***) (entry + 0x10)))[0]);
  objBlendState((*((void ***) (entry + 0x10)))[4], (*((void ***) (entry + 0x10)))[0]);
  *((u32 *) ((*((u8 ***) (entry + 0x10)))[0] + 4)) = 0;
  *((u32 *) ((*((u8 ***) (entry + 0x10)))[0] + 0x88)) = 0;
  *((void **) ((*((u8 ***) (entry + 0x10)))[1] + 4)) = (*((void ***) (entry + 0x10)))[0];
  *((void **) ((*((u8 ***) (entry + 0x10)))[2] + 4)) = (*((void ***) (entry + 0x10)))[0];
  *((void **) ((*((u8 ***) (entry + 0x10)))[3] + 4)) = (*((void ***) (entry + 0x10)))[0];
  *((void **) ((*((u8 ***) (entry + 0x10)))[4] + 4)) = (*((void ***) (entry + 0x10)))[0];
  return entry;
}
