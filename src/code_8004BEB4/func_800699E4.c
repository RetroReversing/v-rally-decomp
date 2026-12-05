#include "common.h"

extern char gGameState[];
void runEntryCommands(char *state, int value);

/* Clears the byte-sized field at gGameState+0x6BD0 by calling runEntryCommands with 0. */
/* Resets the game-state entry at +0x6BD0 by running its entry commands with value 0. */ void resetGameStateEntry(void)
{
    runEntryCommands(gGameState + 0x6BD0, 0);
}
