#include "common.h"

/* Upper-cases the ASCII letters of the NUL-terminated string in place. */
/* Upper-cases the ASCII letters of the NUL-terminated string in place. */ void upcaseStringInPlace(unsigned char *text) {
    unsigned int ch;

    while ((ch = *text) != 0) {
        if (ch - 0x61 < 0x1A) {
            *text = ch - 0x20;
        }
        text++;
    }
}
