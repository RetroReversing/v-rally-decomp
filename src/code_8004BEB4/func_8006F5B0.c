#include "common.h"

s32 glyph_record_reset(s32);

/* Calls glyph_record_reset for indices 0 to 3. */
/* Resets glyph records 0 through 3. */ void glyphResetAllRecords(void) {
    u32 index;

    index = 0;
    do {
        glyph_record_reset(index & 0xFF);
        index += 1;
    } while (index < 4U);
}
