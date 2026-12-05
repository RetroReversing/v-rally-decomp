#include "common.h"

extern s8 resultsScreenActive;

/* Clears resultsScreenActive, the counterpart of setResultsScreenActive. */
void clearResultsScreenActive(void) {
    resultsScreenActive = 0;
}
