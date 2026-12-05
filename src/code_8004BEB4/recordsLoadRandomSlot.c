#include "common.h"

s32 pickRandomUnusedSlot();
s32 loadRaceState();
extern s32 gSavedGameFiles[];
extern char stream_state[];
extern void *gRecords;
extern char gRecordsBackup[];

typedef struct
{
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Chunk;

/* Sets the in-use flag (0x10) on the records, picks a random slot and loads
 * its saved game from gSavedGameFiles. If the flag is clear after that, it
 * copies the 0xF4-byte record block to gRecordsBackup instead. Ends by setting
 * the record state fields to 7 and 1. */
/* Marks the records in use and loads a random saved slot; if that fails, backs up the record block to gRecordsBackup. Then sets the record state fields. */ void recordsLoadRandomSlot(void)
{
    char *srcRec;
    char *dstRec;
    s32 slot;
    char *srcEnd;

    *(u16 *)((char *)gRecords + 0x2C) |= 0x10;
    slot = pickRandomUnusedSlot() & 0xFF;
    if (*(u16 *)((char *)gRecords + 0x2C) & 0x10)
    {
        loadRaceState(gSavedGameFiles[slot]);
    }
    else
    {
        dstRec = gRecordsBackup;
        srcRec = gRecords;
        srcEnd = srcRec + 0xF0;
        do
        {
            *(Chunk *)dstRec = *(Chunk *)srcRec;
            srcRec += 0x10;
            dstRec += 0x10;
        } while (srcRec != srcEnd);
        *(s32 *)dstRec = *(s32 *)srcRec;
    }
    *(s16 *)((char *)gRecords + 0x1E) = 7;
    *(s16 *)((char *)gRecords + 0xE) = 1;
}
