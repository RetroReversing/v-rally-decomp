#include "common_local_source_671.h"

#ifdef PORT
typedef unsigned long uintptr_t;
#define ADDR_T uintptr_t
#else
#define ADDR_T u32
#endif

typedef struct 
{
  s16 x;
  s16 y;
  s16 z;
} RRInterpPoint;

/* Interpolates a point along the racing route between route entries. Entries are 6 bytes
 * each, starting at obj->routePoints. pointIdx selects the current entry, and frac (0..50)
 * is the fraction between the previous and current entry. Writes the x, y, z result to out. */
void raceInterpRoutePoint(void *o, s32 pointIdx, s16 frac, void *out)
{
  u8 *obj = (u8 *) o;
  s16 delta[3];
  s32 scaled;
  s32 prev;
  s32 next;
  u16 *pa;
  u8 *base;
  s32 idxProduct;
  idxProduct = pointIdx * (*((u16 *) (obj + 0x8A)));
  prev = idxProduct + (*((s32 *) (obj + 0x4C)));
  {
    next = prev - 2;
    pointIdx = prev + 2;
    if (frac < 50)
    {
      s16 d0;
      s32 a;
      s32 b;
      u16 *pb;
      int one;
      base = *((u8 **) (obj + 0x54));
      a = prev * 6;
      b = next * 6;
      pa = (u16 *) (((ADDR_T) a) + ((ADDR_T) base));
      pb = (u16 *) (((ADDR_T) b) + ((ADDR_T) base));
      d0 = (*pa) - (*pb);
      delta[0] = d0;
      one = 1;
      delta[1] = ((u16) ((RRInterpPoint *) (((ADDR_T) a) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->y) - ((u16) ((RRInterpPoint *) (((ADDR_T) b) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->y);
      delta[2] = ((u16) ((RRInterpPoint *) (((ADDR_T) a) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->z) - ((u16) ((RRInterpPoint *) (((ADDR_T) b) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->z);
      delta[0] = (delta[0] * ((s32) frac)) / 50;
      delta[1] = (delta[1] * ((s32) frac)) / 50;
      delta[2] = (delta[2] * ((s32) frac)) / 50;
      *((s16 *) (((u8 *) out) + 0)) = ((u16) ((RRInterpPoint *) (((ADDR_T) b) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->x) + delta[0];
      *((s16 *) (((u8 *) out) + 2)) = ((u16) ((RRInterpPoint *) (((ADDR_T) b) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->y) + delta[one];
      *((s16 *) (((u8 *) out) + 4)) = ((u16) ((RRInterpPoint *) (((ADDR_T) b) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->z) + delta[2];
    }
    else
    {
      s16 d0;
      s32 a;
      s32 b;
      u16 *pb;
      int one;
      base = *((u8 **) (obj + 0x54));
      a = pointIdx * 6;
      b = prev * 6;
      pa = (u16 *) (((ADDR_T) a) + ((ADDR_T) base));
      pb = (u16 *) (((ADDR_T) b) + ((ADDR_T) base));
      d0 = *pa - *pb;
      scaled = ((s32) frac) - 50;
      delta[0] = d0;
      one = 1;
      delta[1] = ((u16) ((RRInterpPoint *) (((ADDR_T) a) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->y) - ((u16) ((RRInterpPoint *) (((ADDR_T) b) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->y);
      delta[2] = ((u16) ((RRInterpPoint *) (((ADDR_T) a) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->z) - ((u16) ((RRInterpPoint *) (((ADDR_T) b) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->z);
      delta[0] = (delta[0] * scaled) / 50;
      delta[1] = (delta[1] * scaled) / 50;
      delta[2] = (delta[2] * scaled) / 50;
      *((s16 *) (((u8 *) out) + 0)) = ((u16) ((RRInterpPoint *) (((ADDR_T) b) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->x) + delta[0];
      *((s16 *) (((u8 *) out) + 2)) = ((u16) ((RRInterpPoint *) (((ADDR_T) b) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->y) + delta[one];
      *((s16 *) (((u8 *) out) + 4)) = ((u16) ((RRInterpPoint *) (((ADDR_T) b) + ((ADDR_T) (*((u8 **) (obj + 0x54))))))->z) + delta[2];
    }
  }
}
