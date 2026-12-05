#include "common.h"

/* Sets the screen position of entry 'index' in the 16-byte entry table at obj+0x70.
 * x and y are stored as their low 16 bits shifted left by 6 at entry offsets +8 and +0xA. */
void setEntryPosition(void *obj, s32 index, s32 x, s32 y) {
    unsigned int mask;
    s32 offset;

    mask = 0xFFFF;
    offset = (index & mask) * 0x10;
#ifdef PORT
    *((s16 *)(((char *)(offset + (*((char **)(((char *)obj) + 0x70))))) + 8)) = (s16)((x & mask) << 6);
    *((s16 *)(((char *)(offset + (*((char **)(((char *)obj) + 0x70))))) + 0xA)) = (s16)((y & mask) << 6);
#else
    *((s16 *)(((char *)(offset + (*((s32 *)(((char *)obj) + 0x70))))) + 8)) = (s16)((x & mask) << 6);
    *((s16 *)(((char *)(offset + (*((s32 *)(((char *)obj) + 0x70))))) + 0xA)) = (s16)((y & mask) << 6);
#endif
}
