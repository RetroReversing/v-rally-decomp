#include "common.h"

extern char stream_state[];

/* Copies field +0x44 of entries 1..10 (0x4C bytes apart, starting at base + 0x4C) into the 16-bit table at stream_state + 0x10370. */
/* Copies the +0x44 field of entries 1..10 (0x4C bytes apart) into the 16-bit table at stream_state + 0x10370. */ void streamCopyEntryTable(char *entries)
{
    char *dst;
    s32 field44;
    s32 idx;
    char *src;

    idx = 1;
    dst = stream_state + 0x10370;
    src = entries + 0x4C;
    do {
        field44 = *((s32 *) (src + 0x44));
        src += 0x4C;
        idx += 1;
        *(s16 *)dst = (s16) field44;
        dst += 2;
    } while (idx < 0xB);
}
