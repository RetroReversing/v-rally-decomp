#include "common.h"

void addPosBiasWords(void *words, s32 count);

/* Applies position bias to a single 2-word header record at `record` and returns it. */
/* Applies position bias to one 2-word text header record and returns it for chaining. */ void *textRecordBias(void *record) {
    addPosBiasWords(record, 1);
    return record;
}
