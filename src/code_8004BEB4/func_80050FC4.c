#include "common.h"

extern u8 gOrderState[];
extern u8 stream_state[];
extern u8 D_800A4FE4[];
extern u8 *gCarEntryTable;
extern u8 *gRecords;
s32 flag_test_bit0(void *);
void initRaceSession(void);
void resolvePath(void *);
void *streamLoadEntryFlush(s32, s32);
void *poolAlloc(s32, u32);
void heapFreeBlock(void *);
typedef struct 
{
  u32 w[61];
} Block4;
typedef struct 
{
  u32 *p0;
  u32 *p4;
  u16 flags;
  u16 mode;
  u16 zero;
  u16 pade;
  u32 size0;
  u32 size4;
  u8 rest[44];
} Entry4;
static inline static void copy4(void *destination, void *source, u32 bytes)
{
  u32 *d = destination;
  u32 *s = (u32 *) (((u8 *) source) + bytes);
  u32 n;
#ifdef PORT
  if ((((unsigned long) d) < ((unsigned long) s)) & (((unsigned long) source) < ((unsigned long) d)))
#else
  if ((((u32) d) < ((u32) s)) & (((u32) source) < ((u32) d)))
#endif
  {
    n = bytes >> 2;
    d = (u32 *) (((u8 *) d) + bytes);
    if (n)
      do
    {
      --s;
      --d;
      *d = *s;
      --n;
    }
    while (n);
  }
  else
  {
    n = bytes >> 2;
    s = source;
    if (n)
      do
    {
      u32 v = *(s++);
      *(d++) = v;
      --n;
    }
    while (n);
  }
}

static inline static void copyfinal4(void *source, void *destination, u32 bytes)
{
  u32 *d = destination;
  u32 *s = (u32 *) (((u8 *) source) + bytes);
  u32 n;
#ifdef PORT
  if ((((unsigned long) d) < ((unsigned long) s)) & (((unsigned long) source) < ((unsigned long) d)))
#else
  if ((((u32) d) < ((u32) s)) & (((u32) source) < ((u32) d)))
#endif
  {
    n = bytes >> 2;
    d = (u32 *) (((u8 *) d) + bytes);
    if (n)
      do
    {
      --s;
      --d;
      *d = *s;
      --n;
    }
    while (n);
  }
  else
  {
    n = bytes >> 2;
    s = source;
    if (n)
      do
    {
      u32 v = *(s++);
      *(d++) = v;
      --n;
    }
    while (n);
  }
}

/* Loads the saved race state from file `fileIdx`: copies the 0x118-byte header to the
 * entry table at gCarEntryTable, then the entry bodies (sizes rounded up to 4) into
 * their allocations, then the 0xF4-byte record at gRecords with overlap-safe copies,
 * and finally sets the state flags. */
void loadRaceState(s32 fileIdx)
{
  u8 *hdr;
  u8 *file;
  u8 *cursor;
  Entry4 *ent;
  u8 i;
  u8 entryCount;
  void *state = gOrderState + 0x7320;
  if (!flag_test_bit0(state))
  {
    initRaceSession();
  }
  if (flag_test_bit0(state))
  {
    hdr = gCarEntryTable;
    resolvePath(D_800A4FE4);
    file = streamLoadEntryFlush(1, fileIdx);
    cursor = file;
    __builtin_memcpy(hdr, file, 0x118);
    entryCount = hdr[0x111];
    cursor += 0x118;
    for (i = 0; i < entryCount; i++)
    {
      ent = (Entry4 *) (hdr + (i * 0x44));
      ent->p4 = poolAlloc(1, (ent->size4 + 3) & (~3));
      copy4(ent->p4, cursor, (ent->size4 + 3) & (~3));
      ent->mode = 4;
      ent->zero = 0;
      ent->flags = (ent->flags & 0xfbff) | 0x200;
      cursor += (ent->size4 + 3) & (~3);
    }

    for (i = 0; i < entryCount; i++)
    {
      ent = (Entry4 *) (hdr + (i * 0x44));
      ent->p0 = poolAlloc(1, (ent->size0 + 3) & (~3));
      copy4(ent->p0, cursor, (ent->size0 + 3) & (~3));
      cursor += (ent->size0 + 3) & (~3);
    }

    *((Block4 *) (stream_state + 0x7f66)) = *((Block4 *) gRecords);
    {
#ifdef PORT
      unsigned long dest = (unsigned long) gRecords;
      unsigned long end = ((unsigned long) cursor) + 0xf4;
#else
      u32 dest = (u32) gRecords;
      u32 end = ((u32) cursor) + 0xf4;
#endif
      u32 *src, *dst;
      s32 n;
#ifdef PORT
      if ((dest < end) & (((unsigned long) cursor) < dest))
#else
      if ((dest < end) & (((u32) cursor) < dest))
#endif
      {
        src = (u32 *) end;
        dst = (u32 *) (dest + 0xf4);
        n = 61;
        do
        {
          u32 v = *(--src);
          *(--dst) = v;
          --n;
        }
        while (n);
      }
      else
      {
        src = (u32 *) cursor;
        dst = (u32 *) dest;
        n = 61;
        do
        {
          u32 v = *(src++);
          *(dst++) = v;
          --n;
        }
        while (n);
      }
    }
    *((u16 *) (gRecords + 0x2c)) = (*((u16 *) (stream_state + 0x7f92))) | 0x10;
    hdr[0x114] = 0;
    heapFreeBlock(file);
    *((u16 *) (gRecords + 0xe)) = 1;
    if (stream_state[0x38f1])
    {
      *((u16 *) (gRecords + 0x12)) |= 1;
    }
    else
    {
      *((u16 *) (gRecords + 0x12)) &= 0xfffe;
    }
  }
}
