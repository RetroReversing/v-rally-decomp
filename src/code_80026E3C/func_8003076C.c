#include "common.h"

typedef struct { u8 pad00[6]; u16 x, y, z; } VRFuncTriple;
typedef struct { u8 pad00[0x1C]; VRFuncTriple *items; } VRFuncSub;

/* Copies the x, y, z words of item `index` (12-byte records) from obj's item list into out,
 * if index is below the item count at +0x88. */
void copyFuncItemPos(void *obj, s32 index, void *out)
{
    s32 offset;

    if (index < (s32) *(u16 *)((u8 *)obj + 0x88)) {
        offset = index * 0xC;
        *(u16 *)out = (u16) *(u16 *)((offset + (s32)((VRFuncSub *)*(void **)((u8 *)obj + 0x78))->items) + 6);
        *(u16 *)((u8 *)out + 2) = (u16) *(u16 *)((offset + (s32)((VRFuncSub *)*(void **)((u8 *)obj + 0x78))->items) + 8);
        *(u16 *)((u8 *)out + 4) = (u16) *(u16 *)((offset + (s32)((VRFuncSub *)*(void **)((u8 *)obj + 0x78))->items) + 0xA);
    }
}
