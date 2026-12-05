#include "common.h"

void addPosBiasWords(int a, int b);

/* Applies position bias to one entry and returns it. */
int applyPosBiasToEntry(int entry)
{
    addPosBiasWords(entry, 1);
    return entry;
}
