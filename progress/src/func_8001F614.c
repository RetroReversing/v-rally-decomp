/* Resets the 16-bit state word gTrackFlags to 0xC000 (bits 15 and 14 set). */ extern unsigned short gTrackFlags; void func_8001F614(void) { gTrackFlags = 0xC000; }
