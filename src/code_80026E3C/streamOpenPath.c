#include "common.h"

s32 resolvePath(u8 *path);
void streamLoadRecord(s32 value, s32 extra);
extern u8 gStreamPath[];

/* Resolves the stream path, then loads the record for the given id. */
void streamOpenPath(s32 recordId, s32 extra)
{
    resolvePath(gStreamPath);
    streamLoadRecord(recordId, extra);
}
