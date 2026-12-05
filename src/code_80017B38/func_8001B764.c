#include "common.h"

/* Lower-cases the ASCII letters of the NUL-terminated string in place. */
void strToLower(unsigned char *str) {
    unsigned int ch;

    while ((ch = *str) != 0) {
        if (ch - 0x41 < 0x1A) {
            *str = ch + 0x20;
        }
        str++;
    }
}
