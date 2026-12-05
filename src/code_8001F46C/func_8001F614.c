#include "common.h"

/* Resets the track state word to its default value, with bits 15 and 14 set. */ /* Resets the 16-bit state word gTrackFlags to 0xC000 (bits 15 and 14 set). */ extern unsigned short gTrackFlags; void resetTrackFlags(void) { gTrackFlags = 0xC000; }
