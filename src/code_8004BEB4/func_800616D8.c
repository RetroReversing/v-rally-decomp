#include "common.h"

void *poolAlloc();
extern void *gSelectBuffer;
extern f64 D_800A5550;

/* Allocates a 12-byte select record from the pool and fills it from the order
 * record: +0 s16 from +0x90, +2 s16 from +0xDC, +4 f32 from +0x128 scaled by
 * D_800A5550, +8 s8 from +0x174. The record becomes gSelectBuffer. */
/* Allocates a 12-byte select record from the pool and fills it from the order record; the new record becomes gSelectBuffer. */ void makeSelectRecord(void *orderRec)
{
  void *record;
  s32 enabled;
  f64 scaleFactor;
  record = poolAlloc(1, 0xC);
  scaleFactor = D_800A5550;
  *((s16 *) (((char *) record) + 0)) = (s16) (*((s32 *) (((char *) orderRec) + 0x90)));
  *((s16 *) (((char *) record) + 2)) = (s16) (*((s32 *) (((char *) orderRec) + 0xDC)));
  *((f32 *) (((char *) record) + 4)) = (f32) (((f64) (*((s32 *) (((char *) orderRec) + 0x128)))) * scaleFactor);
  enabled = *((s32 *) (((char *) orderRec) + 0x174));
  gSelectBuffer = record;
  *((s8 *) (((char *) record) + 8)) = (s8) enabled;
}
