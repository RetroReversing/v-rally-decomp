#include "common.h"

/* Runs the handler of each entry listed at obj+0xA0 (s32 indices, ended by -1).
 * Each index selects a 0x1C-byte record in the handler table at obj+0xD0, and
 * that record's handler is called with obj. */
void objRunHandlerList(void *obj)
{
    int endMarker;
    s32 index;
    char *objBytes;
    void *cursor;

    index = *((s32 *) (((char *) obj) + 0xA0));
    if (index != (-1))
    {
        endMarker = -1;
        cursor = obj;
        do
        {
            objBytes = (char *) obj;
            cursor += 4;
            (*((s32 (**)(void *)) (((char *) ((index * 0x1C) + (*((s32 *) (objBytes + ((unsigned long) 0xD0)))))) + 0x18)))(obj);
            index = *((s32 *) (((char *) cursor) + 0xA0));
        }
        while (index != endMarker);
    }
}
