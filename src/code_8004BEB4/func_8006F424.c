#include "common.h"

extern char stream_state[];

/* Resets the stream channel block at stream_state+0x6E64: sets bit 8 of its 16-bit status
   word and keeps only bits 8, 10, 11 and 12. Clears the byte at +0x6E6D, copies the byte at
   +0x6E67 into the half-word at +0x6E66, zeroes the four half-words from +0xA, and zeroes the
   six bytes from +3. */
/* Resets the stream channel block at stream_state+0x6E64: updates its status flags, clears the mode bytes and zeroes its counters. */ void streamResetChannel(void)
{
    u8 idx;
    char *channel;

    channel = stream_state + 0x6E64;
    *((u16 *) channel) = (u16) ((*((u16 *) channel) | 0x100) & 0x1D00);
    *((s8 *) (stream_state + 0x6E6D)) = 0;
    *((s16 *) (stream_state + 0x6E66)) = *((u8 *) (stream_state + 0x6E67));
    idx = 0;
    do {
        *((s16 *) (channel + 0xA + idx * 2)) = 0;
        idx++;
    } while (idx < 4);
    idx = 0;
    do {
        (channel + idx)[3] = 0;
        idx++;
    } while (idx < 6);
}
