#include "common.h"

extern char stream_state[];
/* Tests whether the quad with corners c0..c3 (x,y pairs) overlaps the clip rectangle stored at +0x178 of the current scene object. Returns 1 if it does, 0 if not. */
/* Returns 1 if the quad with corners c0..c3 (x,y pairs) overlaps the clip rectangle at +0x178 of the current scene object, else 0. */ s32 quadOverlapsClipRect(s16 *corner0, s16 *corner1, s16 *corner2, s16 *corner3) {
 s16 *clip = *(s16 **)(*(char **)(stream_state + 0x7CD6) + 0x178);
 s32 left=clip[4], top=clip[5], right=left+clip[6], bottom=top+clip[7];
 if ((left<corner0[0] || left<corner1[0] || left<corner2[0] || left<corner3[0]) && (corner0[0]<right || corner1[0]<right || corner2[0]<right || corner3[0]<right) && (top<corner0[1] || top<corner1[1] || top<corner2[1] || top<corner3[1])) { goto inside; }
 return 0;
 inside: {
 if (corner0[1]>=bottom && corner1[1]>=bottom && corner2[1]>=bottom && corner3[1]>=bottom) return 0;
 return 1;
 }
 return 0;
}
