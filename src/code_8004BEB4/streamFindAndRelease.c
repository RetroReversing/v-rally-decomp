#include "common.h"

extern u8 stream_state[];

/* Searches the 0x800-entry pointer table at stream_state+0x3902 for an entry
 * whose key at +4 equals key. When found, drops that entry's byte at +2 by one
 * and returns it. */
/* Looks up a stream table entry by key (scanning up to 0x800 slots), drops its use count at +2 when found, and returns that count. */ u8 streamFindAndRelease(s32 key) {
    u8 *entry;
    u8 matched;
    u16 slot;

    matched = 0;
    slot = 0;
    do {
        entry = *(u8 **) (stream_state + 0x3902 + slot * 4);
        if (entry != NULL) {
            if (*(s32 *) (entry + 4) == key) {
                matched = 1;
            }
        }
        slot += 1;
    } while ((matched == 0) && (slot < 0x800));
    if (matched != 0) {
        entry[2] = entry[2] - 1;
    }
    return entry[2];
}
