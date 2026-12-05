#include "common.h"

void gameStateInitRoot(void);
void stream_build_entry_table(int a);

/* Resets the stream state and rebuilds the entry table from the given argument. */
/* Resets the game state root, then rebuilds the stream entry table from entryTable. */ void resetAndBuildEntryTable(int unusedArg0, int unusedArg1, int entryTable)
{
    gameStateInitRoot();
    stream_build_entry_table(entryTable);
}
