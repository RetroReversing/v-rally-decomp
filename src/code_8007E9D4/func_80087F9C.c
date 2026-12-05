#include "common.h"

/* Reads one byte from cursor into rec's byte at 0xCB, clears the byte at 0xCA, and returns the next cursor position. */ /* Reads one byte from src into obj[0xCB] and clears obj[0xCA]; returns the advanced source pointer. */ unsigned char *readStreamByteToObj(char *rec, unsigned char *cursor) { unsigned char value = *cursor; rec[0xCA] = 0; rec[0xCB] = value; return cursor + 1; }
