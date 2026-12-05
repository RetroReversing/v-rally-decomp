#include "common.h"

static __inline__ s32 __repair_inline(s32 a) { return a; }
typedef struct { s32 x, y, z, w; } V4;
typedef struct { s16 x, y, z; } P3;
typedef struct {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x4C - 0x30];
    s32 base;
    u8 pad50[4];
    P3 *pts;
    u8 pad58[0x8A - 0x58];
    u16 n;
} Track;
extern void vec3_square(V4 *, V4 *);

/* Works out how far a car has moved along the track segment it is on, as a
   percentage (0-100ish) between the points either side of it. Writes the result
   to the car's progress field at +0x17C of the object pointed to by car+0x60. */
/* Works out how far a car has moved along its track segment as a percentage between the points either side, and stores it in the car's progress field. */ void updateCarTrackProgress(u8 *car)
{
    V4 pos;
    V4 dir;
    V4 rel;
    Track *track;
    u8 *posSrc;
    s32 segIdx;
    s32 nextSeg;
    s32 prevSeg;
    s32 dotProd;
    s32 lenSq;

    track = **(Track ***)(car + 0x8C);
    posSrc = *(u8 **)(car + 0x58);
    segIdx = __repair_inline(**(s32 **)(car + 0x60));
    segIdx = segIdx * track->n + track->base;
    pos.x = *(s32 *)(posSrc + 0xC);
    pos.z = *(s32 *)(*(u8 **)(car + 0x58) + 0x14);
    pos.x -= track->x;
    pos.z -= track->z;
    prevSeg = segIdx - 2;
    nextSeg = segIdx + 2;
    dir.x = track->pts[nextSeg].x - track->pts[prevSeg].x;
    dir.z = track->pts[nextSeg].z - track->pts[prevSeg].z;
    rel.x = pos.x - track->pts[prevSeg].x;
    rel.z = pos.z - track->pts[prevSeg].z;
    dotProd = dir.x * rel.x + dir.z * rel.z;
    vec3_square(&dir, &dir);
    lenSq = dir.x + dir.z;
    dotProd = dotProd * 100 / lenSq;
    *(s32 *)(*(u8 **)(car + 0x60) + 0x17C) = dotProd;
}
