#include "common.h"

extern s8 resultsScreenActive;

/* Sets the scene flag resultsScreenActive to 1 (called from the scene setup at runResultsScreen). */
/* Sets the results-screen active flag (resultsScreenActive) to 1 during scene setup. */ void setResultsScreenActive(void) {
    resultsScreenActive = 1;
}
