#include "common.h"

/* Reads one byte from cursor into the state at state+0xAC, clears the halfword at state+0xAA, and returns cursor advanced past the byte. */ unsigned char *readByteIntoState(char *state, unsigned char *cursor) { unsigned char value = *cursor; *(short *)(state + 0xAA) = 0; *(short *)(state + 0xAC) = value; return cursor + 1; }
