#include "common.h"

extern char gGameState[];
void runEntryList(char *a, int b, int c);

/* Runs the entry list at a fixed base offset with the given parameters. */
/* Runs the entry list at obj with the given parameter, using the game state's fixed entry-list base. */ void gameRunEntryList(int list, int param)
{
    runEntryList(gGameState + 0x6BD0, list, param);
}
