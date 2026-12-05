#include "common.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

/* Track data: the grid of points (points), the grid origin and the grid's row width (rowWidth). */
typedef struct Track {
    u8 pad0[0x24];
    s32 originX;
    s32 originY;
    s32 originZ;
    u8 pad30[0x4C - 0x30];
    s32 baseIndex;
    u8 pad50[0x54 - 0x50];
    Vec3s *points;
    u8 pad58[0x88 - 0x58];
    u16 unk88;
    u16 rowWidth;
} Track;

void angle_atan2_thunk(s32, s32);

#ifdef PORT
#define VEC_AT(p, o) ((Vec3s *)((u8 *)(p) + (o)))
#else
#define VEC_AT(p, o) ((Vec3s *)((o) + (int)(p)))
#endif

/* Writes the world position of the track grid point at (row, col) to outPos, then steps
 * to the next row and passes the x/z offset between the two points to angle_atan2_thunk. */
void trackGridPointHeading(s32 *outPos, Track *track, s32 colIdx, s32 rowIdx) {
    s32 gridIdx;
    s32 byteOff;
    s32 colVal;
    s32 originXVal;
    Vec3s *base;
    Vec3s *nextPoint;

    gridIdx = (s16)rowIdx;
    gridIdx *= track->rowWidth; colVal = (s16)colIdx;
    gridIdx += track->baseIndex; gridIdx += colVal;
    originXVal = track->originX;
    base = track->points;
    byteOff = gridIdx * 6;
    outPos[0] = VEC_AT(base, byteOff)->x + originXVal;
    outPos[1] = VEC_AT(track->points, byteOff)->y + track->originY;
    outPos[2] = VEC_AT(track->points, byteOff)->z + track->originZ;
    gridIdx += track->rowWidth;
    nextPoint = VEC_AT(track->points, gridIdx * 6);
    angle_atan2_thunk(nextPoint->x - VEC_AT(track->points, byteOff)->x, nextPoint->z - VEC_AT(track->points, byteOff)->z);
}
