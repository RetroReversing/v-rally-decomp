#include "common.h"

extern char stream_state[];

/* Searches the four 14-byte name entries for the initials at query[6..8]. Each letter is
 * a 5-bit value stored as 'A' + n. Returns the matching entry index, or 5 when nothing
 * matches or the search flag query[0xC] is clear. */
/* Searches the four 14-byte record entries in stream_state for the three initials in query[6..8] and returns the matching entry index, or 5 if none match. */ s32 findRecordByInitials(u8 *query) {
    s8 letters[3];
    u8 entryIndex;
    s32 letter0;
    s32 letter1;
    s32 letter2;
    s32 entryOffset;

    if (query[0xC] != 0) {
        for (entryIndex = 0; entryIndex < 4; entryIndex++) {
            entryOffset = entryIndex * 14;
            letter0 = ((*(u16 *)(stream_state + 0x6E26 + entryOffset) >> 10) & 0x1F) + 0x41;
            letters[0] = letter0;
            letter1 = ((*(u16 *)(stream_state + 0x6E26 + entryOffset) >> 5) & 0x1F) + 0x41;
            letters[1] = letter1;
            letter2 = (stream_state[0x6E27 + entryOffset] & 0x1F) + 0x41;
            letters[2] = letter2;
            if (letter0 == query[6] && letter1 == query[7] && letter2 == query[8]) {
                return entryIndex;
            }
        }
    }
    return 5;
}
