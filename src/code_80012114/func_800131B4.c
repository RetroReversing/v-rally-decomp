#include "common.h"

/* Stores two 32-bit words into obj[0] and obj[1]. */
/* Writes a two-word display-list (or HUD record) entry. */ void hudWriteWordPair(s32 *words, s32 w0, s32 w1) {
    words[0] = w0;
    words[1] = w1;
}
