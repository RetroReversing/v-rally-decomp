#include "common.h"

/* Writes a 16-byte entry at index in the table pointed to by obj+0x70: two shorts at +0 and +2, and the low half of packed at +4. */
void setTableEntry(char *obj, unsigned short index, short xPos, short yPos, s32 packed)
{
    int offset = index << 4;
#ifdef PORT
    *(short *)(offset + *(char **)(obj + 0x70)) = xPos;
    *(short *)(offset + *(char **)(obj + 0x70) + 2) = yPos;
    *(short *)(offset + *(char **)(obj + 0x70) + 4) = ((u16 *)&packed)[1];
#else
    *(short *)(offset + *(int *)(obj + 0x70)) = xPos;
    *(short *)(offset + *(int *)(obj + 0x70) + 2) = yPos;
    offset += *(int *)(obj + 0x70);
    *(short *)(offset + 4) = ((u16 *)&packed)[1];
#endif
}
